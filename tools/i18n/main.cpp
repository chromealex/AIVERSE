// nemi_i18n: string tables of the engine and of games. What it can do: engine/fledge/i18n_tool.fdg.
#include "engine/i18n/ProjectLocalization.h"

#include <cstdio>
#include <exception>

int main(int argc, char** argv) {
#ifdef NEMI_SOURCE_DIR
    const std::filesystem::path assets = std::filesystem::path(NEMI_SOURCE_DIR) / "engine/assets";
#else
    const std::filesystem::path assets = "engine/assets";
#endif
    try {
        const auto run = nemi::i18n::runTool({argv + 1, argv + argc}, assets);
        std::fputs(run.out.c_str(), stdout);
        std::fputs(run.notes.c_str(), stderr);
        return run.code;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "nemi_i18n: %s\n", e.what());
        return 1;
    }
}
