// The voice of Windows (engine/platform/speech/SystemSpeechWin.cpp) with a played SAPI: what it is told to say, and how.
#include "engine/platform/SystemSpeech.h"

#define CINTERFACE
#define COBJMACROS
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <objbase.h>
#include <sapi.h>

#include <cstdio>
#include <iterator>
#include <string>

namespace {

std::wstring g_said;
int g_made;
HRESULT g_answer = S_OK;

struct Played {
    const void* methods;
};

HRESULT STDMETHODCALLTYPE speak(ISpVoice*, LPCWSTR text, DWORD how, ULONG* number) {
    g_said += std::to_wstring(how) + L":" + (text ? text : L"-") + (number ? L"?" : L"") + L"\n";
    return g_answer;
}

const GUID kVoice = {0x96749377, 0x3391, 0x11D2, {0x9E, 0xE3, 0x00, 0xC0, 0x4F, 0x79, 0x73, 0x96}};       // SpVoice
const GUID kMethods = {0x6C44DF74, 0x72B9, 0x4992, {0xA1, 0xEC, 0xEF, 0x99, 0x6E, 0x04, 0x22, 0xD4}};     // ISpVoice

ULONG STDMETHODCALLTYPE count(IClassFactory*) { return 1; }
HRESULT STDMETHODCALLTYPE ask(IClassFactory* self, REFIID, void** out) {
    *out = self;
    return S_OK;
}
HRESULT STDMETHODCALLTYPE make(IClassFactory*, IUnknown*, REFIID id, void** out) {
    static ISpVoiceVtbl methods{};
    static Played voice{&methods};
    methods.Speak = speak;
    methods.Release = reinterpret_cast<decltype(methods.Release)>(count);
    methods.AddRef = reinterpret_cast<decltype(methods.AddRef)>(count);
    if (!IsEqualGUID(id, kMethods)) return E_NOINTERFACE;
    ++g_made;
    *out = &voice;
    return S_OK;
}
HRESULT STDMETHODCALLTYPE lock(IClassFactory*, BOOL) { return S_OK; }

} // namespace

int main() {
    using namespace nemi::platform;
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    static IClassFactoryVtbl table{ask, count, count, make, lock};
    static Played factory{&table};
    DWORD number = 0;
    if (FAILED(CoRegisterClassObject(kVoice, reinterpret_cast<IUnknown*>(&factory), CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &number))) {
        std::puts("COM takes no class of this program");
        return 1;
    }
    bool ok = systemSpeechAvailable() && systemSpeechAvailable() && g_made == 1;
    ok &= systemSpeak("Hello <b>, \xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82 \xf0\x9f\x8e\xae", "ru", false);
    ok &= !systemSpeak("", "en", true);
    ok &= systemSpeak("now", "", true);
    systemSpeechStop();
    g_answer = E_FAIL;
    ok &= !systemSpeak("no", "", false);
    ok &= g_said == L"17:Hello <b>, \x041f\x0440\x0438\x0432\x0435\x0442 \xd83c\xdfae\n19:now\n3:-\n17:no\n";
    BOOL on = FALSE;
    SystemParametersInfoW(SPI_GETSCREENREADER, 0, &on, 0);
    ok &= systemScreenReaderActive() == (on != FALSE);
    std::puts(ok ? "ok" : "the voice of Windows is told something else");
    return ok ? 0 : 1;
}
