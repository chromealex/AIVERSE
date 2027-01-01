// FBX files of versions 3 to 7.7, as text and as bytes, whole and damaged: the recorded sum is that of the models that
// the former C++ reader made of the same files, apart from what docs/fledge/render.md names.
#include "fbx_files.h"

using namespace nemi::render;
using namespace modeldigest;

static bool beside(const std::string& name, std::string& out) {
    if (name.find("none") != std::string::npos) return false;
    out = name.find("bad") != std::string::npos ? "bad" : picture();
    return true;
}

int main() {
    moving = &loose; // places come from sines
    Counts counts;
    for (int i = 0; i < 4000; ++i) {
        fbxfiles::wrong = i % 4 == 1 ? 2 : 0;
        std::string file = i % 3 ? fbxfiles::modern() : fbxfiles::former();
        if (i % 5 == 1) spoil(file);
        load(loadFbx, below(4) ? "g/a.fbx" : "a.fbx", file, beside, counts);
    }
    std::printf("model_fbx: %d read, %d refused, %08x %08x\n", counts.read, counts.refused, hash, loose);
    return hash == 0x33b776c9u ? 0 : 1;
}
