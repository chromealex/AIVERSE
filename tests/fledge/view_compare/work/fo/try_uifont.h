/* try_uifont.h: the C interface of the Fledge library try_uifont, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless try_uifont_keep() keeps it until try_uifont_thread_end(). */
#ifndef FLEDGE_TRY_UIFONT_H
#define FLEDGE_TRY_UIFONT_H
#include <stdint.h>
#include <stddef.h>
#ifndef __cplusplus
#include <stdbool.h>
#endif
#ifdef __cplusplus
extern "C" {
#endif

#ifndef FL_STATIC_ASSERT
#ifdef __cplusplus
#define FL_STATIC_ASSERT(x) static_assert(x, #x)
#else
#define FL_STATIC_ASSERT(x) _Static_assert(x, #x)
#endif
#endif

#ifndef FL_ALIGNOF
#ifdef __cplusplus
#define FL_ALIGNOF(T) alignof(T)
#else
#define FL_ALIGNOF(T) _Alignof(T)
#endif
#endif
#ifndef FL_TYPE_fl_str
#define FL_TYPE_fl_str
/* a text: len bytes at ptr, then a zero byte. Given to Fledge, len -1 means up to the zero byte. */
typedef struct { const char *ptr; int64_t len; } fl_str;
static inline fl_str fl_cstr(const char *s) { fl_str r; r.ptr = s; r.len = -1; return r; }
#endif
FL_STATIC_ASSERT(FL_ALIGNOF(fl_str) == FL_ALIGNOF(int64_t));
typedef uint8_t Pen;
enum { Pen_Move = 0, Pen_Line = 1, Pen_Curve = 2, Pen_Cubic = 3 };
typedef struct Index { int32_t first; int32_t count; int32_t size; } Index; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Index) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Index) == 4);
FL_STATIC_ASSERT(offsetof(Index, first) == 0);
FL_STATIC_ASSERT(offsetof(Index, count) == 4);
FL_STATIC_ASSERT(offsetof(Index, size) == 8);
typedef struct Cff { int32_t start; Index glyphs; Index global; Index local; Index fonts; int32_t choice; } Cff; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Cff) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Cff) == 4);
FL_STATIC_ASSERT(offsetof(Cff, start) == 0);
FL_STATIC_ASSERT(offsetof(Cff, glyphs) == 4);
FL_STATIC_ASSERT(offsetof(Cff, global) == 16);
FL_STATIC_ASSERT(offsetof(Cff, local) == 28);
FL_STATIC_ASSERT(offsetof(Cff, fonts) == 40);
FL_STATIC_ASSERT(offsetof(Cff, choice) == 52);
typedef struct Tables { int32_t start; int32_t map; int32_t glyf; int32_t loca; int32_t metrics; int32_t hhea; int32_t head; int32_t kern; int32_t gpos; int32_t count; Cff cff; bool wide; } Tables; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Tables) == 100);
FL_STATIC_ASSERT(FL_ALIGNOF(Tables) == 4);
FL_STATIC_ASSERT(offsetof(Tables, start) == 0);
FL_STATIC_ASSERT(offsetof(Tables, map) == 4);
FL_STATIC_ASSERT(offsetof(Tables, glyf) == 8);
FL_STATIC_ASSERT(offsetof(Tables, loca) == 12);
FL_STATIC_ASSERT(offsetof(Tables, metrics) == 16);
FL_STATIC_ASSERT(offsetof(Tables, hhea) == 20);
FL_STATIC_ASSERT(offsetof(Tables, head) == 24);
FL_STATIC_ASSERT(offsetof(Tables, kern) == 28);
FL_STATIC_ASSERT(offsetof(Tables, gpos) == 32);
FL_STATIC_ASSERT(offsetof(Tables, count) == 36);
FL_STATIC_ASSERT(offsetof(Tables, cff) == 40);
FL_STATIC_ASSERT(offsetof(Tables, wide) == 96);
typedef struct Space { int32_t advance; int32_t bearing; } Space; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Space) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Space) == 4);
FL_STATIC_ASSERT(offsetof(Space, advance) == 0);
FL_STATIC_ASSERT(offsetof(Space, bearing) == 4);
typedef struct Lines { int32_t ascent; int32_t descent; int32_t gap; } Lines; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Lines) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Lines) == 4);
FL_STATIC_ASSERT(offsetof(Lines, ascent) == 0);
FL_STATIC_ASSERT(offsetof(Lines, descent) == 4);
FL_STATIC_ASSERT(offsetof(Lines, gap) == 8);
typedef struct Box { int32_t left; int32_t bottom; int32_t right; int32_t top; } Box; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Box) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Box) == 4);
FL_STATIC_ASSERT(offsetof(Box, left) == 0);
FL_STATIC_ASSERT(offsetof(Box, bottom) == 4);
FL_STATIC_ASSERT(offsetof(Box, right) == 8);
FL_STATIC_ASSERT(offsetof(Box, top) == 12);
typedef struct Step { int32_t x; int32_t y; int32_t ax; int32_t ay; int32_t bx; int32_t by; Pen pen; } Step; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Step) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Step) == 4);
FL_STATIC_ASSERT(offsetof(Step, x) == 0);
FL_STATIC_ASSERT(offsetof(Step, y) == 4);
FL_STATIC_ASSERT(offsetof(Step, ax) == 8);
FL_STATIC_ASSERT(offsetof(Step, ay) == 12);
FL_STATIC_ASSERT(offsetof(Step, bx) == 16);
FL_STATIC_ASSERT(offsetof(Step, by) == 20);
FL_STATIC_ASSERT(offsetof(Step, pen) == 24);
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Step
#define FL_TYPE_fl_arr_Step
typedef struct { Step *ptr; int64_t len; } fl_arr_Step;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Step) == FL_ALIGNOF(int64_t));
#endif

/* the library: try_uifont_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_TRY_UIFONT_ABI_VERSION 1u
uint32_t try_uifont_abi_version(void); /* compare before calling the library */
void try_uifont_init(void);
void try_uifont_keep(void); /* what calls on this thread made so far stays until try_uifont_thread_end */
void try_uifont_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *try_uifont_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t try_uifont_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void try_uifont_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *try_uifont_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *try_uifont_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t try_uifont_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call try_uifont_keep() to keep it until try_uifont_thread_end() */
fl_str try_uifont_run(fl_arr_str files, fl_arr_str names, fl_arr_str texts, fl_arr_f64 c);
bool nemi_fdg_rtl_language(fl_str tag);
bool nemi_fdg_rtl_char(int32_t c);
bool nemi_fdg_text_has_rtl(fl_arr_u8 bytes);
int32_t nemi_fdg_text_first_strong(fl_arr_int text);
/* the result lives until the call after next on this thread: copy it, or call try_uifont_keep() to keep it until try_uifont_thread_end() */
fl_arr_int nemi_fdg_text_decode(fl_arr_u8 bytes);
/* the result lives until the call after next on this thread: copy it, or call try_uifont_keep() to keep it until try_uifont_thread_end() */
fl_arr_u8 nemi_fdg_text_encode(fl_arr_int text);
/* the result lives until the call after next on this thread: copy it, or call try_uifont_keep() to keep it until try_uifont_thread_end() */
fl_arr_int nemi_fdg_text_shape(fl_arr_int text);
/* the result lives until the call after next on this thread: copy it, or call try_uifont_keep() to keep it until try_uifont_thread_end() */
fl_arr_int nemi_fdg_text_order(fl_arr_int text, int32_t direction);
/* the result lives until the call after next on this thread: copy it, or call try_uifont_keep() to keep it until try_uifont_thread_end() */
fl_arr_u8 nemi_fdg_text_drawn(fl_arr_u8 bytes, int32_t direction);
int32_t nemi_fdg_font_open(fl_arr_u8 data, int32_t index, Tables *out); /* 0 and *out: done; 1: an error of `fail`, see try_uifont_error(); 101: a runtime error */
int32_t nemi_fdg_font_glyph(fl_arr_u8 data, Tables tables, int32_t code);
Space nemi_fdg_font_space(fl_arr_u8 data, Tables tables, int32_t glyph);
int32_t nemi_fdg_font_kern(fl_arr_u8 data, Tables tables, int32_t a, int32_t b);
int32_t nemi_fdg_font_em(fl_arr_u8 data, Tables tables);
Lines nemi_fdg_font_lines(fl_arr_u8 data, Tables tables, bool old);
/* the result lives until the call after next on this thread: copy it, or call try_uifont_keep() to keep it until try_uifont_thread_end() */
fl_str nemi_fdg_font_name(fl_arr_u8 data, Tables tables, int32_t which);
int32_t nemi_fdg_font_box(fl_arr_u8 data, Tables tables, int32_t glyph, Box *out); /* 0 and *out: a value; 1: none; 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call try_uifont_keep() to keep it until try_uifont_thread_end() */
fl_arr_Step nemi_fdg_font_outline(fl_arr_u8 data, Tables tables, int32_t glyph);
/* the result lives until the call after next on this thread: copy it, or call try_uifont_keep() to keep it until try_uifont_thread_end() */
fl_arr_u8 nemi_fdg_font_draw(fl_arr_u8 data, Tables tables, int32_t glyph, float scale, fl_arr_int place);

#ifdef __cplusplus
}
#endif
#endif
