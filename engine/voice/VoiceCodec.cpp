#include "VoiceCodec.h"

#include "VoiceFormat.h"
#include "engine/fledge/generated/nemi_fdg.h"

#include <opus.h>

namespace nemi::voice {
namespace {
int64_t opus(void*, uint8_t what, int64_t codec, void* from, int32_t size, void* to, int32_t room) {
    auto* writer = reinterpret_cast<OpusEncoder*>(codec);
    auto* reader = reinterpret_cast<OpusDecoder*>(codec);
    int error = 0;
    switch (what) {
    case VoiceCodecAsk_NEW_WRITER:
        writer = opus_encoder_create(kVoiceSampleRate, 1, OPUS_APPLICATION_VOIP, &error);
        if (writer) opus_encoder_ctl(writer, OPUS_SET_SIGNAL(OPUS_SIGNAL_VOICE));
        return reinterpret_cast<int64_t>(writer);
    case VoiceCodecAsk_NEW_READER: return reinterpret_cast<int64_t>(opus_decoder_create(kVoiceSampleRate, 1, &error));
    case VoiceCodecAsk_FREE_WRITER: opus_encoder_destroy(writer); return 0;
    case VoiceCodecAsk_FREE_READER: opus_decoder_destroy(reader); return 0;
    case VoiceCodecAsk_SET: {
        const auto* set = static_cast<const int32_t*>(from);
        opus_encoder_ctl(writer, OPUS_SET_BITRATE(set[0]));
        opus_encoder_ctl(writer, OPUS_SET_COMPLEXITY(set[1]));
        opus_encoder_ctl(writer, OPUS_SET_INBAND_FEC(set[2]));
        opus_encoder_ctl(writer, OPUS_SET_PACKET_LOSS_PERC(set[3]));
        opus_encoder_ctl(writer, OPUS_SET_DTX(set[4]));
        return 0;
    }
    case VoiceCodecAsk_WRITE: return opus_encode_float(writer, static_cast<const float*>(from), size, static_cast<unsigned char*>(to), room);
    case VoiceCodecAsk_READ:
        return opus_decode_float(reader, size ? static_cast<const unsigned char*>(from) : nullptr, size, static_cast<float*>(to), kVoiceFrameSamples, room);
    case VoiceCodecAsk_FORGET: opus_decoder_ctl(reader, OPUS_RESET_STATE); return 0;
    default: return 0;
    }
}
} // namespace

Codec* opusCodec() { return opus; }

} // namespace nemi::voice
