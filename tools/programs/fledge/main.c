/* A program of nemi_tools_fdg.fdg; NEMI_TOOL is its name there. NEMI_TOOL_PARTS is what `--parts` before its arguments gives it. */
#ifdef __cplusplus /* in a project of C++ alone */
extern "C"
#endif
int nemi_run_tool(const char* name, int argc, char** argv);
#ifdef NEMI_TOOL_PARTS
#include <stdlib.h>
int main(int argc, char** argv) {
    char** all = (char**)calloc((size_t)argc + 3, sizeof *all);
    if (!all) return 1;
    all[0] = argv[0], all[1] = (char*)"--parts", all[2] = (char*)NEMI_TOOL_PARTS;
    for (int i = 1; i < argc; ++i) all[i + 2] = argv[i];
    int result = nemi_run_tool(NEMI_TOOL, argc + 2, all);
    free(all);
    return result;
}
#else
int main(int argc, char** argv) { return nemi_run_tool(NEMI_TOOL, argc, argv); }
#endif
