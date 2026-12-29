// miniaudio for sound_device.fdg: what its header alone knows, the sizes of its structs and which settings a system has. Files are decoded here, songs
// piece by piece; devices play and record. C, since the library that it belongs to is C (docs/fledge/media.md, "Thin layer").
#include "engine/audio/MiniaudioConfig.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
typedef SRWLOCK sound_lock;
#define LOCK_NEW(l) InitializeSRWLock(l)
#define LOCK_TAKE(l) AcquireSRWLockExclusive(l)
#define LOCK_TRY(l) (TryAcquireSRWLockExclusive(l) != 0)
#define LOCK_GIVE(l) ReleaseSRWLockExclusive(l)
#define LOCK_END(l) (void)(l)
#else
#include <pthread.h>
typedef pthread_mutex_t sound_lock;
#define LOCK_NEW(l) pthread_mutex_init(l, NULL)
#define LOCK_TAKE(l) pthread_mutex_lock(l)
#define LOCK_TRY(l) (pthread_mutex_trylock(l) == 0)
#define LOCK_GIVE(l) pthread_mutex_unlock(l)
#define LOCK_END(l) pthread_mutex_destroy(l)
#endif

static bool begin(const uint8_t* bytes, int64_t size, ma_format format, int channels, int rate, ma_decoder* to) {
    ma_decoder_config c = ma_decoder_config_init(format, (ma_uint32)channels, (ma_uint32)rate);
    return ma_decoder_init_memory(bytes, (size_t)size, &c, to) == MA_SUCCESS;
}

// ---- a whole file. The result has to go to nemi_sound_take; `told` gets samples, channels, rate and what is wrong: 1 the file, 2 its channels, 3 it
// is empty, 4 no memory.
void* nemi_sound_decode(const uint8_t* bytes, int64_t size, int channels, int rate, int64_t* told) {
    ma_decoder dec;
    told[0] = 0;
    told[3] = 1;
    if (!begin(bytes, size, ma_format_s16, channels, rate, &dec)) return NULL;
    if (dec.outputChannels > 2) { // the decoder makes two of them
        ma_decoder_uninit(&dec);
        told[3] = 2;
        if (!begin(bytes, size, ma_format_s16, 2, rate, &dec)) return NULL;
    }
    const size_t wide = dec.outputChannels;
    told[1] = (int64_t)wide;
    told[2] = dec.outputSampleRate;
    ma_uint64 total = 0;
    if (ma_decoder_get_length_in_pcm_frames(&dec, &total) != MA_SUCCESS || total >= (1ull << 31)) total = 0;
    size_t room = (size_t)total + 4096, frames = 0;
    int16_t* out = malloc(room * wide * sizeof(int16_t));
    while (out) {
        if (room - frames < 4096) {
            int16_t* more = realloc(out, room * 2 * wide * sizeof(int16_t));
            if (!more) free(out);
            out = more;
            room *= 2;
            if (!out) break;
        }
        ma_uint64 got = 0;
        const ma_result r = ma_decoder_read_pcm_frames(&dec, out + frames * wide, 4096, &got);
        frames += (size_t)got;
        if (r != MA_SUCCESS || got < 4096) break;
    }
    ma_decoder_uninit(&dec);
    told[0] = (int64_t)(frames * wide);
    told[3] = !out ? 4 : frames ? 0 : 3;
    if (told[3] == 3) {
        free(out);
        out = NULL;
    }
    return out;
}
void nemi_sound_take(void* from, int16_t* to, int64_t samples) {
    memcpy(to, from, (size_t)samples * sizeof(int16_t));
    free(from);
}

// ---- a song: frames of two floats. The bytes stay where they are until it is closed.
#define SONG(s) ((ma_decoder*)(intptr_t)(s))
int64_t nemi_sound_song(const uint8_t* bytes, int64_t size, int rate) {
    ma_decoder* dec = size > 0 ? malloc(sizeof *dec) : NULL;
    if (dec && !begin(bytes, size, ma_format_f32, 2, rate, dec)) {
        free(dec);
        dec = NULL;
    }
    return (int64_t)(intptr_t)dec;
}
int nemi_sound_song_read(int64_t song, void* to, int frames) {
    ma_uint64 got = 0;
    if (frames > 0) ma_decoder_read_pcm_frames(SONG(song), to, (ma_uint64)frames, &got);
    return (int)got;
}
bool nemi_sound_song_seek(int64_t song, int64_t frame) { return ma_decoder_seek_to_pcm_frame(SONG(song), (ma_uint64)(frame > 0 ? frame : 0)) == MA_SUCCESS; }
void nemi_sound_song_close(int64_t song) {
    ma_decoder_uninit(SONG(song));
    free(SONG(song));
}

// ---- a device with its two locks. A function of Fledge begins with the address of its code and gets itself first.
typedef struct {
    ma_context context;
    ma_device device;
    sound_lock locks[2];
    void* fill; // fn(ptr, int): the samples and how many frames
    bool has_context, has_device;
} sound_device;

static void on_samples(ma_device* d, void* out, const void* in, ma_uint32 frames) {
    void* fill = ((sound_device*)d->pUserData)->fill;
    void* at = out ? out : (void*)in;
    if (at) ((void (*)(void*, void*, int32_t)) * (void**)fill)(fill, at, (int32_t)frames);
}

void* nemi_sound_new(void) {
    sound_device* s = calloc(1, sizeof *s);
    if (s) {
        LOCK_NEW(&s->locks[0]);
        LOCK_NEW(&s->locks[1]);
    }
    return s;
}
void nemi_sound_lock(void* s, int i) { LOCK_TAKE(&((sound_device*)s)->locks[i]); }
bool nemi_sound_try_lock(void* s, int i) { return LOCK_TRY(&((sound_device*)s)->locks[i]); }
void nemi_sound_unlock(void* s, int i) { LOCK_GIVE(&((sound_device*)s)->locks[i]); }

void nemi_sound_close(void* at) {
    sound_device* s = at;
    if (s->has_device) ma_device_uninit(&s->device); // waits for the thread
    if (s->has_context) ma_context_uninit(&s->context);
    s->has_device = s->has_context = false;
}
void nemi_sound_free(void* at) {
    sound_device* s = at;
    nemi_sound_close(s);
    LOCK_END(&s->locks[0]);
    LOCK_END(&s->locks[1]);
    free(s);
}

static bool begin_context(sound_device* s, bool none, bool records) {
    ma_context_config c = ma_context_config_init();
    if (records) { // iOS: other apps go on, and the voice comes out of the loudspeaker
        c.coreaudio.sessionCategory = ma_ios_session_category_play_and_record;
        c.coreaudio.sessionCategoryOptions = ma_ios_session_category_option_mix_with_others | ma_ios_session_category_option_default_to_speaker |
                                             ma_ios_session_category_option_allow_bluetooth;
    } else { // iOS: the silent switch counts, and the player's own music goes on
        c.coreaudio.sessionCategory = ma_ios_session_category_ambient;
        c.coreaudio.sessionCategoryOptions = ma_ios_session_category_option_mix_with_others;
    }
    const ma_backend nothing[] = {ma_backend_null};
    s->has_context = ma_context_init(none ? nothing : NULL, none ? 1 : 0, &c, &s->context) == MA_SUCCESS;
    return s->has_context;
}

// The rate of the device; 0: there is none, -1: the system has no sound at all.
int nemi_sound_open(void* at, int rate, int period, bool none, void* fill) {
    sound_device* s = at;
    nemi_sound_close(s);
    s->fill = fill;
    if (!begin_context(s, none, false)) return -1;
    ma_device_config c = ma_device_config_init(ma_device_type_playback);
    c.playback.format = ma_format_f32;
    c.playback.channels = 2;
    c.sampleRate = (ma_uint32)rate;
#ifdef __EMSCRIPTEN__
    // The page fills the samples on its main thread. The usual 33 ms (2048 frames, 43 ms at 48 kHz) are too short for the frames of a phone and for
    // the start of a map: the sound breaks or repeats. 60 ms become 4096 frames (85 ms at 48 kHz) and bear them, for that much delay.
    if (period == 0) period = 60;
#endif
    c.periodSizeInMilliseconds = (ma_uint32)period;
    c.dataCallback = on_samples;
    c.pUserData = s;
    c.noClip = MA_TRUE; // the mixer limits
    s->has_device = ma_device_init(&s->context, &c, &s->device) == MA_SUCCESS;
    return s->has_device ? (int)s->device.sampleRate : 0;
}

static bool find_microphone(sound_device* s, const char* name, ma_device_id* id) {
    ma_device_info* all = NULL;
    ma_uint32 count = 0;
    if (!name[0] || ma_context_get_devices(&s->context, NULL, NULL, &all, &count) != MA_SUCCESS) return false;
    for (ma_uint32 i = 0; i < count; ++i)
        if (strcmp(all[i].name, name) == 0) {
            *id = all[i].id;
            return true;
        }
    return false;
}

// One channel; `name` may be "" for the usual microphone. As nemi_sound_open.
int nemi_sound_listen(void* at, int rate, int period, bool none, const char* name, void* fill) {
    sound_device* s = at;
    nemi_sound_close(s);
    s->fill = fill;
    if (!begin_context(s, none, true)) return -1;
    ma_device_config c = ma_device_config_init(ma_device_type_capture);
    c.capture.format = ma_format_f32;
    c.capture.channels = 1;
    c.sampleRate = (ma_uint32)rate;
    c.periodSizeInMilliseconds = (ma_uint32)period;
    // Android takes away echo and noise for talks. Browsers do so by themselves; the others give the plain sound, for voice_dsp.fdg.
    c.aaudio.inputPreset = ma_aaudio_input_preset_voice_communication;
    c.opensl.recordingPreset = ma_opensl_recording_preset_voice_communication;
    c.dataCallback = on_samples;
    c.pUserData = s;
    ma_device_id id;
    if (find_microphone(s, name, &id)) c.capture.pDeviceID = &id;
    s->has_device = ma_device_init(&s->context, &c, &s->device) == MA_SUCCESS;
    return s->has_device ? (int)s->device.sampleRate : 0;
}
bool nemi_sound_start(void* at) { return ma_device_start(&((sound_device*)at)->device) == MA_SUCCESS; }
void nemi_sound_stop(void* at) { ma_device_stop(&((sound_device*)at)->device); }

// The name of microphone `i` as text with a zero at its end; "" after the last one.
void nemi_sound_microphone(int i, char* to, int room) {
    ma_context context;
    to[0] = 0;
    if (ma_context_init(NULL, 0, NULL, &context) != MA_SUCCESS) return;
    ma_device_info* all = NULL;
    ma_uint32 count = 0;
    if (ma_context_get_devices(&context, NULL, NULL, &all, &count) == MA_SUCCESS && (ma_uint32)i < count) {
        strncpy(to, all[i].name, (size_t)room - 1);
        to[room - 1] = 0;
    }
    ma_context_uninit(&context);
}
