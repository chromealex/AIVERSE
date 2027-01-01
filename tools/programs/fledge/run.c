/* The C around the programs of nemi_tools_fdg.fdg. */
#include "tools/programs/fledge/generated/nemi_tools_fdg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void say(void* to, fl_str text) {
    fwrite(text.ptr, 1, (size_t)text.len, to);
    if (to == stdout) fflush(to); /* a host may wait for this line */
}

typedef struct {
    char* text;
    size_t room;
} Line;

/* With the end of the line; an empty text when there is no more. It stays until the next one. */
static fl_str line(void* to) {
    Line* l = to;
    size_t size = 0;
    for (int c; (c = getchar()) != EOF;) {
        if (size == l->room) {
            size_t room = l->room ? l->room * 2 : 65536;
            char* text = realloc(l->text, room);
            if (!text) abort();
            l->text = text, l->room = room;
        }
        l->text[size++] = (char)c;
        if (c == '\n') break;
    }
    return (fl_str){size ? l->text : "", (int64_t)size};
}

int nemi_run_tool(const char* name, int argc, char** argv) {
    int count = argc > 1 ? argc - 1 : 0;
    Line input = {NULL, 0};
    fl_str* args = calloc((size_t)count + 1, sizeof *args);
    if (!args) return 1;
    for (int i = 0; i < count; ++i) args[i] = (fl_str){argv[i + 1], (int64_t)strlen(argv[i + 1])};
    int result = nemi_tool((fl_str){name, (int64_t)strlen(name)}, (fl_arr_str){args, count}, (fl_fn_void__str){line, &input},
                           (fl_fn_str__void){say, stdout}, (fl_fn_str__void){say, stderr});
    free(args);
    free(input.text);
    return fflush(stdout) ? 1 : result;
}
