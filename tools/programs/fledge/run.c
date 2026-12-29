/* The C around the programs of nemi_tools_fdg.fdg. */
#include "tools/programs/fledge/generated/nemi_tools_fdg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void say(void* to, fl_str text) { fwrite(text.ptr, 1, (size_t)text.len, to); }

int nemi_run_tool(const char* name, int argc, char** argv) {
    int count = argc > 1 ? argc - 1 : 0;
    fl_str* args = calloc((size_t)count + 1, sizeof *args);
    if (!args) return 1;
    for (int i = 0; i < count; ++i) args[i] = (fl_str){argv[i + 1], (int64_t)strlen(argv[i + 1])};
    int result = nemi_tool((fl_str){name, (int64_t)strlen(name)}, (fl_arr_str){args, count}, (fl_fn_str__void){say, stdout}, (fl_fn_str__void){say, stderr});
    free(args);
    return fflush(stdout) ? 1 : result;
}
