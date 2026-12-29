// Windows: a function that runs when a thread ends, before its libraries give up what they keep for it. A `thread_local` of C++ goes after
// that, too late for the memory of Fledge code in a DLL. Only for .cpp files.
#pragma once
#ifdef _WIN32
extern "C" {
__declspec(dllimport) unsigned long __stdcall FlsAlloc(void(__stdcall* callback)(void*));
__declspec(dllimport) int __stdcall FlsSetValue(unsigned long index, void* data);
}

namespace nemi::fledge::detail {

// A function and not a lambda: MinGW for 32 bits does not turn a lambda into a __stdcall function.
template <class End> void __stdcall threadEnds(void* mine) {
    if (mine) End::run();
}

// End::run() is called at the end of every thread that has called this: once is enough, more often costs nothing.
template <class End> inline void atThreadEnd() {
    static thread_local bool told = false;
    if (told) return;
    told = true;
    static const unsigned long place = FlsAlloc(&threadEnds<End>);
    FlsSetValue(place, &told);
}

} // namespace nemi::fledge::detail
#endif
