#include "nemi_fdg_start.h"
// Made by tools/fledge/generate.py from engine/fledge. Do not edit.
// 32-bit ARM and x86, where only Clang has integers of this size.
#ifndef __SIZEOF_INT128__
#define __int128 _BitInt(128)
#endif
// Android has no ucontext functions. Only coroutines on 32 bits call them, and code of the engine starts none.
#if defined(__ANDROID__) && !defined(__LP64__)
#define getcontext(c) abort()
#define makecontext(...) abort()
#define swapcontext(a, b) abort()
#endif
typedef struct S_glyphs_Font S_glyphs_Font;
typedef struct S_glyphs_Tables S_glyphs_Tables;
typedef struct S_glyphs_Lines S_glyphs_Lines;
typedef struct S_glyphs_Picture S_glyphs_Picture;
typedef struct S_outline_Step S_outline_Step;
typedef struct S_outline_Point S_outline_Point;
typedef struct S_outline_Box S_outline_Box;
typedef struct S_gpu_Gpu S_gpu_Gpu;
typedef struct S_gpu_draw_TextureDesc S_gpu_draw_TextureDesc;
typedef struct S_gpu_draw_ShaderDesc S_gpu_draw_ShaderDesc;
typedef struct S_gpu_draw_Attribute S_gpu_draw_Attribute;
typedef struct S_gpu_draw_PipelineDesc S_gpu_draw_PipelineDesc;
typedef struct S_flat_draw__Run S_flat_draw__Run;
typedef struct S_flat_draw_FlatDraw S_flat_draw_FlatDraw;
typedef struct S_flat_draw__White S_flat_draw__White;
typedef struct S_flat_draw__Way S_flat_draw__Way;
typedef struct S_flat_draw_TextSize S_flat_draw_TextSize;
typedef struct S_flat_draw__Line S_flat_draw__Line;
typedef struct S_flat_draw_Panel S_flat_draw_Panel;
typedef struct S_flat_window__Window S_flat_window__Window;
typedef struct S_flat_window_FlatWindows S_flat_window_FlatWindows;
typedef struct S_cff_Index S_cff_Index;
typedef struct S_cff__Part S_cff__Part;
typedef struct S_cff_Cff S_cff_Cff;
typedef struct S_cff__Pen S_cff__Pen;
typedef struct S_raster__Edge S_raster__Edge;
typedef struct S_raster__Active S_raster__Active;
typedef struct S_ui_font_FontFile S_ui_font_FontFile;
typedef struct S_ui_font__Later S_ui_font__Later;
typedef struct S_ui_font_Fonts S_ui_font_Fonts;
typedef struct S_ui_font_UiGlyph S_ui_font_UiGlyph;
typedef struct S_ui_font_Sheet S_ui_font_Sheet;
typedef struct S_ui_font_FontFace S_ui_font_FontFace;
typedef struct { int32_t tag; } tn_enum;
struct S_cff_Index { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cff_Index) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_cff_Index, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cff_Index, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cff_Index, f2) == 8, "layout");
_Static_assert(sizeof(struct S_cff_Index) == 12, "layout");
#endif
struct S_cff_Cff { int32_t f0; S_cff_Index f1; S_cff_Index f2; S_cff_Index f3; S_cff_Index f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cff_Cff) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_cff_Cff, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cff_Cff, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cff_Cff, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cff_Cff, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_cff_Cff, f4) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_cff_Cff, f5) == 52, "layout");
_Static_assert(sizeof(struct S_cff_Cff) == 56, "layout");
#endif
struct S_glyphs_Tables { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f10; S_cff_Cff f11; uint8_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_glyphs_Tables) + 7) / 8 == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f10) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f11) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Tables, f9) == 96, "layout");
_Static_assert(sizeof(struct S_glyphs_Tables) == 100, "layout");
#endif
struct S_glyphs_Lines { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_glyphs_Lines) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Lines, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Lines, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Lines, f2) == 8, "layout");
_Static_assert(sizeof(struct S_glyphs_Lines) == 12, "layout");
#endif
struct S_outline_Step { int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_outline_Step) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Step, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Step, f2) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Step, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Step, f4) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Step, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Step, f6) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Step, f0) == 24, "layout");
_Static_assert(sizeof(struct S_outline_Step) == 28, "layout");
#endif
struct S_outline_Point { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_outline_Point) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Point, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Point, f1) == 4, "layout");
_Static_assert(sizeof(struct S_outline_Point) == 8, "layout");
#endif
struct S_outline_Box { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_outline_Box) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Box, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Box, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Box, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_outline_Box, f3) == 12, "layout");
_Static_assert(sizeof(struct S_outline_Box) == 16, "layout");
#endif
struct S_gpu_draw_Attribute { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_Attribute) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f2) == 8, "layout");
_Static_assert(sizeof(struct S_gpu_draw_Attribute) == 12, "layout");
#endif
struct S_flat_draw__Run { int32_t f0; int32_t f1; int32_t f2; int32_t f3; float f4; float f5; float f6; float f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flat_draw__Run) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Run, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Run, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Run, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Run, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Run, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Run, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Run, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Run, f7) == 28, "layout");
_Static_assert(sizeof(struct S_flat_draw__Run) == 32, "layout");
#endif
struct S_flat_draw__White { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flat_draw__White) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__White, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__White, f1) == 4, "layout");
_Static_assert(sizeof(struct S_flat_draw__White) == 8, "layout");
#endif
struct S_flat_draw__Way { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flat_draw__Way) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Way, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Way, f1) == 4, "layout");
_Static_assert(sizeof(struct S_flat_draw__Way) == 8, "layout");
#endif
struct S_flat_draw_TextSize { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flat_draw_TextSize) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_TextSize, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_TextSize, f1) == 4, "layout");
_Static_assert(sizeof(struct S_flat_draw_TextSize) == 8, "layout");
#endif
struct S_flat_draw__Line { int32_t f0; int32_t f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flat_draw__Line) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Line, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Line, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw__Line, f2) == 8, "layout");
_Static_assert(sizeof(struct S_flat_draw__Line) == 12, "layout");
#endif
struct S_flat_draw_Panel { float f0; float f1; float f2; int32_t f3; int32_t f4; float f5; float f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flat_draw_Panel) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_Panel, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_Panel, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_Panel, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_Panel, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_Panel, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_Panel, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_Panel, f6) == 24, "layout");
_Static_assert(sizeof(struct S_flat_draw_Panel) == 28, "layout");
#endif
struct S_flat_window__Window { int64_t f0; float f1; float f2; float f3; float f4; float f5; float f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; int32_t f12; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flat_window__Window) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f6) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f8) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f9) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f10) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f11) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window__Window, f12) == 52, "layout");
_Static_assert(sizeof(struct S_flat_window__Window) == 56, "layout");
#endif
struct S_cff__Part { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cff__Part) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_cff__Part, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cff__Part, f1) == 4, "layout");
_Static_assert(sizeof(struct S_cff__Part) == 8, "layout");
#endif
struct S_raster__Edge { float f0; float f1; float f2; float f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_raster__Edge) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Edge, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Edge, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Edge, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Edge, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Edge, f4) == 16, "layout");
_Static_assert(sizeof(struct S_raster__Edge) == 20, "layout");
#endif
struct S_raster__Active { float f0; float f1; float f2; float f3; float f4; float f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_raster__Active) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Active, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Active, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Active, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Active, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Active, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_raster__Active, f5) == 20, "layout");
_Static_assert(sizeof(struct S_raster__Active) == 24, "layout");
#endif
struct S_ui_font_UiGlyph { float f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_font_UiGlyph) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_UiGlyph, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_UiGlyph, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_UiGlyph, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_UiGlyph, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_UiGlyph, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_UiGlyph, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_UiGlyph, f6) == 24, "layout");
_Static_assert(sizeof(struct S_ui_font_UiGlyph) == 28, "layout");
#endif
typedef struct { int32_t tag; S_outline_Box v0_0; } E_373d748e;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_373d748e) == 20, "layout");
_Static_assert(__builtin_offsetof(E_373d748e, v0_0) == 4, "layout");
#endif
struct S_glyphs_Font { tn_arr * f0; S_glyphs_Tables f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_glyphs_Font) + 7) / 8 == 14, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Font, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Font, f1) == 8, "layout");
struct S_glyphs_Picture { tn_arr * f4; int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
_Static_assert((sizeof(struct S_glyphs_Picture) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Picture, f4) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Picture, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Picture, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Picture, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_glyphs_Picture, f3) == 20, "layout");
#else
struct S_glyphs_Picture { int32_t f0; int32_t f1; int32_t f2; int32_t f3; tn_arr * f4; };
#endif
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
struct S_gpu_draw_TextureDesc { tn_arr * f9; tn_str * f10; int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; };
_Static_assert((sizeof(struct S_gpu_draw_TextureDesc) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f9) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f10) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f8) == 48, "layout");
#else
struct S_gpu_draw_TextureDesc { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; tn_arr * f9; tn_str * f10; };
#endif
struct S_gpu_draw_ShaderDesc { tn_str * f0; tn_str * f1; tn_str * f2; tn_str * f3; tn_str * f4; tn_str * f5; int32_t f6; int32_t f7; int32_t f10; uint8_t f8; uint8_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_ShaderDesc) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f7) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f8) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f9) == 61, "layout");
struct S_gpu_draw_PipelineDesc { tn_arr * f1; tn_arr * f17; tn_str * f18; int32_t f0; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; float f14; float f15; int32_t f16; uint8_t f7; uint8_t f8; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f13; };
_Static_assert((sizeof(struct S_gpu_draw_PipelineDesc) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f17) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f18) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f14) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f15) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f16) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f7) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f8) == 61, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f9) == 62, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f10) == 63, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f11) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f12) == 65, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f13) == 66, "layout");
struct S_flat_draw_FlatDraw { S_ui_font_Fonts * f0; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f12; tn_arr * f13; tn_arr * f15; tn_arr * f18; tn_arr * f19; tn_arr * f20; tn_arr * f21; float f1; float f2; float f3; float f4; int32_t f8; int32_t f9; int32_t f10; int32_t f11; int32_t f14; int32_t f16; S_flat_draw_Panel f17; int32_t f22; int32_t f23; int32_t f24; int32_t f25; };
_Static_assert((sizeof(struct S_flat_draw_FlatDraw) + 7) / 8 == 22, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f5) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f6) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f7) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f12) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f13) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f15) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f18) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f19) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f20) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f21) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f1) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f2) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f3) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f4) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f8) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f9) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f10) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f11) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f14) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f16) == 124, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f17) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f22) == 156, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f23) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f24) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_draw_FlatDraw, f25) == 168, "layout");
struct S_flat_window_FlatWindows { S_flat_draw_FlatDraw * f0; tn_arr * f11; int64_t f14; tn_arr * f17; tn_arr * f38; int64_t f42; tn_arr * f43; int64_t f50; int64_t f51; int64_t f52; int64_t f53; int64_t f61; tn_arr * f62; int64_t f64; int64_t f65; int64_t f66; tn_arr * f67; tn_arr * f72; float f1; float f2; float f3; float f4; float f9; float f10; int32_t f12; int32_t f13; float f15; float f16; int32_t f18; int32_t f19; int32_t f20; int32_t f21; float f22; float f23; float f24; float f25; int32_t f26; int32_t f27; float f28; float f29; float f30; float f31; float f32; float f33; float f34; float f35; float f36; int32_t f39; int32_t f40; float f41; int32_t f44; int32_t f45; float f46; float f47; float f48; float f49; float f54; float f55; float f56; float f57; int32_t f63; int32_t f68; int32_t f69; int32_t f70; uint8_t f5; uint8_t f6; uint8_t f7; uint8_t f8; uint8_t f37; uint8_t f58; uint8_t f59; uint8_t f60; uint8_t f71; };
_Static_assert((sizeof(struct S_flat_window_FlatWindows) + 7) / 8 == 43, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f11) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f14) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f17) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f38) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f42) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f43) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f50) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f51) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f52) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f53) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f61) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f62) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f64) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f65) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f66) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f67) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f72) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f1) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f2) == 148, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f3) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f4) == 156, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f9) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f10) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f12) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f13) == 172, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f15) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f16) == 180, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f18) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f19) == 188, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f20) == 192, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f21) == 196, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f22) == 200, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f23) == 204, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f24) == 208, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f25) == 212, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f26) == 216, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f27) == 220, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f28) == 224, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f29) == 228, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f30) == 232, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f31) == 236, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f32) == 240, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f33) == 244, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f34) == 248, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f35) == 252, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f36) == 256, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f39) == 260, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f40) == 264, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f41) == 268, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f44) == 272, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f45) == 276, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f46) == 280, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f47) == 284, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f48) == 288, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f49) == 292, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f54) == 296, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f55) == 300, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f56) == 304, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f57) == 308, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f63) == 312, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f68) == 316, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f69) == 320, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f70) == 324, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f5) == 328, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f6) == 329, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f7) == 330, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f8) == 331, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f37) == 332, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f58) == 333, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f59) == 334, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f60) == 335, "layout");
_Static_assert(__builtin_offsetof(struct S_flat_window_FlatWindows, f71) == 336, "layout");
#else
struct S_gpu_draw_PipelineDesc { int32_t f0; tn_arr * f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; float f14; float f15; int32_t f16; tn_arr * f17; tn_str * f18; uint8_t f7; uint8_t f8; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f13; };
struct S_flat_draw_FlatDraw { S_ui_font_Fonts * f0; float f1; float f2; float f3; float f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; tn_arr * f12; tn_arr * f13; int32_t f14; tn_arr * f15; int32_t f16; S_flat_draw_Panel f17; tn_arr * f18; tn_arr * f19; tn_arr * f20; tn_arr * f21; int32_t f22; int32_t f23; int32_t f24; int32_t f25; };
struct S_flat_window_FlatWindows { int64_t f14; int64_t f42; int64_t f50; int64_t f51; int64_t f52; int64_t f53; int64_t f61; int64_t f64; int64_t f65; int64_t f66; S_flat_draw_FlatDraw * f0; float f1; float f2; float f3; float f4; float f9; float f10; tn_arr * f11; int32_t f12; int32_t f13; float f15; float f16; tn_arr * f17; int32_t f18; int32_t f19; int32_t f20; int32_t f21; float f22; float f23; float f24; float f25; int32_t f26; int32_t f27; float f28; float f29; float f30; float f31; float f32; float f33; float f34; float f35; float f36; tn_arr * f38; int32_t f39; int32_t f40; float f41; tn_arr * f43; int32_t f44; int32_t f45; float f46; float f47; float f48; float f49; float f54; float f55; float f56; float f57; tn_arr * f62; int32_t f63; tn_arr * f67; int32_t f68; int32_t f69; int32_t f70; tn_arr * f72; uint8_t f5; uint8_t f6; uint8_t f7; uint8_t f8; uint8_t f37; uint8_t f58; uint8_t f59; uint8_t f60; uint8_t f71; };
#endif
struct S_cff__Pen { tn_arr * f0; float f1; float f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cff__Pen) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_cff__Pen, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cff__Pen, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cff__Pen, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_cff__Pen, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cff__Pen, f4) == 20, "layout");
struct S_ui_font_FontFile { S_glyphs_Font * f1; tn_str * f3; tn_str * f7; int32_t f0; float f2; int32_t f5; uint8_t f4; uint8_t f6; };
_Static_assert((sizeof(struct S_ui_font_FontFile) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFile, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFile, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFile, f7) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFile, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFile, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFile, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFile, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFile, f6) == 37, "layout");
#else
struct S_ui_font_FontFile { int32_t f0; S_glyphs_Font * f1; float f2; tn_str * f3; int32_t f5; tn_str * f7; uint8_t f4; uint8_t f6; };
#endif
struct S_ui_font__Later { tn_str * f0; void * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_font__Later) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font__Later, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font__Later, f1) == 8, "layout");
#endif
struct S_ui_font_Fonts { tn_arr * f0; tn_arr * f1; tn_arr * f2; void * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_font_Fonts) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Fonts, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Fonts, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Fonts, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Fonts, f3) == 24, "layout");
struct S_ui_font_Sheet { tn_arr * f0; tn_map * f1; tn_arr * f2; tn_arr * f8; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f11; int32_t f12; int32_t f13; uint8_t f9; uint8_t f10; };
_Static_assert((sizeof(struct S_ui_font_Sheet) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f8) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f11) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f12) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f13) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f9) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_Sheet, f10) == 65, "layout");
struct S_ui_font_FontFace { S_ui_font_FontFile * f0; S_ui_font_Sheet * f11; tn_map * f12; tn_arr * f13; int32_t f1; float f2; float f4; float f5; float f6; float f7; float f8; float f9; float f10; uint8_t f3; };
_Static_assert((sizeof(struct S_ui_font_FontFace) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f11) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f12) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f13) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f1) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f2) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f4) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f5) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f7) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f8) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f9) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f10) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_font_FontFace, f3) == 68, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_2;
_Static_assert((sizeof(V_caa9cd69_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_2, f0) == 8, "layout");
typedef struct { int32_t tag; S_glyphs_Font * f0; } V_bf279d0a;
_Static_assert((sizeof(V_bf279d0a) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_bf279d0a, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_81;
_Static_assert((sizeof(V_93a359bc_81) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_81, f0) == 8, "layout");
typedef struct { int32_t tag; S_flat_draw_FlatDraw * f0; } V_521d44f2;
_Static_assert((sizeof(V_521d44f2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_521d44f2, f0) == 8, "layout");
#else
struct S_ui_font_Sheet { tn_arr * f0; tn_map * f1; tn_arr * f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; tn_arr * f8; int32_t f11; int32_t f12; int32_t f13; uint8_t f9; uint8_t f10; };
struct S_ui_font_FontFace { S_ui_font_FontFile * f0; int32_t f1; float f2; float f4; float f5; float f6; float f7; float f8; float f9; float f10; S_ui_font_Sheet * f11; tn_map * f12; tn_arr * f13; uint8_t f3; };
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_2;
typedef struct { int32_t tag; S_glyphs_Font * f0; } V_00699755;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_81;
typedef struct { int32_t tag; S_flat_draw_FlatDraw * f0; } V_44e0c6ae;
#endif
typedef struct { int32_t tag; S_cff_Cff f0; } V_9776ceed;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_9776ceed) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(V_9776ceed, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_286;
_Static_assert((sizeof(V_93a359bc_286) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_286, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_286;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
extern float x_cosf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "cosf") __attribute__((const));
#define x_acosf acosf
#define x_ceilf ceilf
#define x_roundf roundf
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
static void * f_flat_draw_of(void * v0, tn_arr * v1, tn_arr * v2, float v3, float v4);
static inline uint8_t f__is_glyphs(tn_arr * v0, int32_t v1, tn_str * v2);
static inline int32_t f__table_glyphs(tn_arr * v0, int32_t v1, tn_str * v2);
static inline int32_t f_count_in_glyphs(tn_arr * v0);
static tn_enum * f_open_in(tn_arr * v0, int32_t v1);
static inline int32_t f__characters_glyphs(tn_arr * v0, int32_t v1);
static inline int32_t f_find_glyphs(S_glyphs_Font * v0, int32_t v1);
static inline int32_t f__first_glyphs(int32_t v0, void * v1);
static inline int32_t f_advance_glyphs(S_glyphs_Font * v0, int32_t v1);
static inline int32_t f_em_glyphs(S_glyphs_Font * v0);
static inline S_glyphs_Lines f_lines_glyphs(S_glyphs_Font * v0, uint8_t v1);
static tn_str * f_name_glyphs(S_glyphs_Font * v0, int32_t v1);
static inline int32_t f__place_glyphs(S_glyphs_Font * v0, int32_t v1);
static E_373d748e f_box_glyphs(S_glyphs_Font * v0, int32_t v1);
static tn_arr * f_outline_of_glyphs(S_glyphs_Font * v0, int32_t v1);
static tn_arr * f__outline(S_glyphs_Font * v0, int32_t v1, tn_arr * v2, int32_t v3);
static tn_arr * f__simple_glyphs(tn_arr * v0, int32_t v1, int32_t v2);
static tn_arr * f__numbers_glyphs(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4);
static void f__contour(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5);
static tn_arr * f__joined_glyphs(S_glyphs_Font * v0, int32_t v1, tn_arr * v2, int32_t v3);
static inline int32_t f__signed_glyphs(int32_t v0);
static inline float f__part_glyphs(tn_arr * v0, int32_t v1);
static S_glyphs_Picture * f_draw_glyphs(S_glyphs_Font * v0, int32_t v1, float v2);
static tn_arr * f_decode_text_direction(tn_arr * v0);
static tn_arr * f_encode_text_direction(tn_arr * v0);
static inline uint8_t f__in_text_direction(int32_t v0, int32_t v1, int32_t v2);
static inline uint8_t f_is_rtl(int32_t v0);
static inline uint8_t f_has_rtl(tn_arr * v0);
static inline uint8_t f__is_mark_text_direction(int32_t v0);
static inline int32_t f__joins_text_direction(int32_t v0);
static inline int32_t f__alone_text_direction(int32_t v0);
static inline int32_t f__lam_with(int32_t v0);
static tn_arr * f_shape_text_direction(tn_arr * v0);
static inline int32_t f__class_text_direction(int32_t v0);
static inline int32_t f__mirrored_text_direction(int32_t v0);
static inline int32_t f_first_strong(tn_arr * v0);
static inline uint8_t f__is_neutral(int32_t v0);
static void f__turn_text_direction(tn_arr * v0, int32_t v1, int32_t v2);
static tn_arr * f_visual(tn_arr * v0, int32_t v1);
static tn_arr * f_drawn_text_direction(tn_arr * v0, int32_t v1);
static inline float f_cosf_math(float v0);
static inline float f_acosf_math(float v0);
static inline float f_ceilf(float v0);
static inline float f_roundf_math(float v0);
static inline S_outline_Step f_move_outline(int32_t v0, int32_t v1);
static inline S_outline_Step f_line_outline(int32_t v0, int32_t v1);
static inline S_outline_Step f_curve_outline(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static E_373d748e f_box_outline(tn_arr * v0);
static inline S_outline_Box f__with_outline(S_outline_Box v0, int32_t v1, int32_t v2);
static tn_arr * f_flatten_outline(tn_arr * v0, float v1);
static inline S_outline_Point f__point_outline(int32_t v0, int32_t v1);
static inline S_outline_Point f__half_outline(S_outline_Point v0, S_outline_Point v1);
static void f__curve_outline(tn_arr * v0, S_outline_Point v1, S_outline_Point v2, S_outline_Point v3, float v4, int32_t v5);
static inline float f__length_outline(S_outline_Point v0, S_outline_Point v1);
static void f__cubic(tn_arr * v0, S_outline_Point v1, S_outline_Point v2, S_outline_Point v3, S_outline_Point v4, float v5, int32_t v6);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f_sources_gpu(void * v0, int32_t v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, tn_str * v6, tn_str * v7, tn_str * v8);
static inline int64_t f_bits_gpu(float v0);
static inline float f_number_gpu(int64_t v0);
static void * f_nothing_gpu(void);
static void * f_inside_gpu(tn_arr * v0, int64_t v1);
static void f_copy_gpu(void * v0, void * v1, int64_t v2);
static void * f_inside_ints(tn_arr * v0, int64_t v1);
static void * f_inside_floats(tn_arr * v0, int64_t v1);
static tn_arr * f_bytes_at(void * v0, int32_t v1);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1);
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4);
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1);
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1);
static S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2);
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1);
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1);
static void f_update_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, tn_arr * v6, int32_t v7);
static S_gpu_draw_ShaderDesc * f_Shader_desc(tn_str * v0, tn_str * v1, tn_str * v2, tn_str * v3, int32_t v4, int32_t v5);
static inline int64_t f__shader_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_ShaderDesc * v2);
static inline int32_t f_create_shader(S_gpu_Gpu * v0, S_gpu_draw_ShaderDesc * v1);
static void f_destroy_shader(S_gpu_Gpu * v0, int32_t v1);
static S_gpu_draw_PipelineDesc * f_pipeline_desc(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3);
static inline int64_t f__pipeline_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_PipelineDesc * v2);
static inline int32_t f_create_pipeline(S_gpu_Gpu * v0, S_gpu_draw_PipelineDesc * v1);
static void f_destroy_pipeline(S_gpu_Gpu * v0, int32_t v1);
static void f_viewport(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static void f_scissor(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static void f_set_pipeline(S_gpu_Gpu * v0, int32_t v1);
static void f_set_vertices(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_set_indices(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_set_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_set_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2);
static void f_draw_indexed(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static void f__quiet_flat_draw(tn_str * v0);
static tn_enum * f_flat_flat_draw(tn_arr * v0, float v1);
static S_flat_draw_FlatDraw * f__flat_flat_draw(S_ui_font_Fonts * v0, float v1);
static inline S_flat_draw__Run f__no_run(void);
static void f_begin_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3);
static void f_clip_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4);
static void f_unclip(S_flat_draw_FlatDraw * v0);
static inline S_flat_draw__Run f__clip_flat_draw(S_flat_draw_FlatDraw * v0);
static void f_make_room_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1, int32_t v2);
static void f__open_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1, int32_t v2);
static void f__corner_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, float v5);
static void f__triangle_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1, int32_t v2, int32_t v3);
static void f__four_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8, float v9);
static inline S_flat_draw__White f__open_shape(S_flat_draw_FlatDraw * v0);
static inline int64_t f__faint_flat_draw(int64_t v0, float v1);
static void f_path_point(S_flat_draw_FlatDraw * v0, float v1, float v2);
static inline S_flat_draw__Way f__edge_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1);
static inline S_flat_draw__Way f__out_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1);
static void f_fill_flat_draw(S_flat_draw_FlatDraw * v0, int64_t v1);
static void f__stroke_flat_draw(S_flat_draw_FlatDraw * v0, int64_t v1, float v2, float v3);
static inline int32_t f_sides_for(float v0);
static void f__round_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, int32_t v4);
static void f__box_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, float v5);
static inline uint8_t f__is_whole_flat_draw(S_flat_draw_FlatDraw * v0, float v1);
static void f_rect_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, int64_t v5, float v6);
static void f_frame_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, int64_t v5, float v6, float v7);
static void f_disc_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, int64_t v4, int32_t v5);
static void f_circle_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, int64_t v4, int32_t v5, float v6);
static void f_oval(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, int64_t v5, int32_t v6, float v7);
static void f_arc_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, float v5, int64_t v6, int32_t v7, float v8);
static void f_line_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, int64_t v5, float v6);
static void f_polygon(S_flat_draw_FlatDraw * v0, tn_arr * v1, int32_t v2, int64_t v3);
static void f_image_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8, float v9, int64_t v10);
static void f_triangles_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1, void * v2, int32_t v3, float v4, float v5);
static inline int32_t f__face_flat_draw(S_flat_draw_FlatDraw * v0, float v1);
static inline int32_t f__is_known_flat_draw(S_flat_draw_FlatDraw * v0, float v1);
static inline uint8_t f__has_all(S_flat_draw_FlatDraw * v0, int32_t v1, tn_arr * v2);
static void f_prepare_flat_draw(S_flat_draw_FlatDraw * v0, float v1, void * v2, int32_t v3);
static inline S_flat_draw__Line f__next_line(S_ui_font_FontFace * v0, tn_arr * v1, int32_t v2, float v3, float v4);
static inline S_flat_draw_TextSize f_text_size(S_flat_draw_FlatDraw * v0, float v1, float v2, tn_arr * v3);
static void f_letters_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, int64_t v5, tn_arr * v6);
static void f_open_panel(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4);
static void f_add_row(S_flat_draw_FlatDraw * v0, float v1, float v2, int64_t v3, tn_arr * v4);
static void f_close_panel(S_flat_draw_FlatDraw * v0);
static inline uint8_t f_open_flat_draw(S_gpu_Gpu * v0, S_flat_draw_FlatDraw * v1, tn_arr * v2);
static void f_close_flat_draw(S_gpu_Gpu * v0, S_flat_draw_FlatDraw * v1);
static void f__send_sheet(S_gpu_Gpu * v0, S_flat_draw_FlatDraw * v1, int32_t v2);
static void f_paint_flat_draw(S_gpu_Gpu * v0, S_flat_draw_FlatDraw * v1);
static inline int64_t f_call_flat_draw(S_gpu_Gpu * v0, S_flat_draw_FlatDraw * v1, uint8_t v2, int64_t v3, int32_t v4, void * v5, int32_t v6, void * v7, int32_t v8);
static S_flat_window_FlatWindows * f_windows_flat_window(S_flat_draw_FlatDraw * v0, float v1);
static inline S_flat_window__Window f__no_window_flat_window(void);
static inline float f__pad_flat_window(S_flat_window_FlatWindows * v0);
static inline float f__soft_flat_window(S_flat_window_FlatWindows * v0);
static inline int64_t f__ink(S_flat_window_FlatWindows * v0);
static inline float f__across_flat_window(S_flat_window_FlatWindows * v0);
static inline float f__above_flat_window(S_flat_window_FlatWindows * v0);
static inline float f__between_flat_window(S_flat_window_FlatWindows * v0);
static inline float f__high_flat_window(S_flat_window_FlatWindows * v0);
static inline int32_t f__end_of_label(tn_arr * v0);
static tn_arr * f__label_flat_window(tn_arr * v0);
static inline int64_t f__mix_flat_window(int64_t v0, int64_t v1);
static inline int64_t f__id_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1);
static inline int32_t f__is_turned(S_flat_window_FlatWindows * v0, int64_t v1);
static void f__turn_flat_window(S_flat_window_FlatWindows * v0, int64_t v1);
static void f_begin_flat_window(S_flat_window_FlatWindows * v0);
static void f_finish_flat_window(S_flat_window_FlatWindows * v0);
static void f__leave_flat_window(S_flat_window_FlatWindows * v0);
static void f__point_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2, int32_t v3);
static inline int64_t f__wants_flat_window(S_flat_window_FlatWindows * v0);
static inline int32_t f__find_flat_window(S_flat_window_FlatWindows * v0, int64_t v1);
static inline float f__most_high(S_flat_window_FlatWindows * v0, S_flat_window__Window v1, float v2);
static inline uint8_t f_open_window(S_flat_window_FlatWindows * v0, tn_arr * v1, int32_t v2);
static inline uint8_t f_close_window(S_flat_window_FlatWindows * v0);
static void f__letters_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2, int64_t v3, tn_arr * v4);
static inline float f__wide_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1);
static void f__put_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2);
static void f__more_flat_window(S_flat_window_FlatWindows * v0, float v1);
static inline uint8_t f__pointed_flat_window(S_flat_window_FlatWindows * v0);
static void f__note_flat_window(S_flat_window_FlatWindows * v0, int64_t v1, uint8_t v2);
static inline uint8_t f__press_flat_window(S_flat_window_FlatWindows * v0, int64_t v1);
static void f_text_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, int64_t v2, tn_arr * v3);
static inline float f__item_wide(S_flat_window_FlatWindows * v0);
static inline uint8_t f_button_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, int64_t v2, float v3, float v4, int32_t v5);
static inline int64_t f__denser(int64_t v0, int32_t v1);
static inline int64_t f__lighter(int64_t v0);
static void f__field_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2, float v3, float v4);
static void f__beside_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1);
static inline uint8_t f_check_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, uint8_t v2);
static inline int32_t f__split_flat_window(tn_arr * v0);
static inline uint8_t f_slide_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, tn_arr * v2, uint8_t v3);
static void f__value_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, int32_t v2);
static inline uint8_t f_drag_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, tn_arr * v2);
static void f__arrow_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2, uint8_t v3);
static inline uint8_t f_header_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, uint8_t v2, uint8_t v3);
static inline float f__step_flat_window(S_flat_window_FlatWindows * v0);
static inline uint8_t f_choice_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, uint8_t v2, float v3);
static inline uint8_t f_list_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1);
static void f_separator(S_flat_window_FlatWindows * v0);
static void f_image_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, tn_arr * v2);
static inline uint8_t f__drop_marked(S_flat_window_FlatWindows * v0);
static void f__cut_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, int32_t v2);
static inline int32_t f__line_start(S_flat_window_FlatWindows * v0, int32_t v1);
static inline int32_t f__line_end_flat_window(S_flat_window_FlatWindows * v0, int32_t v1);
static inline int32_t f__moved_flat_window(S_flat_window_FlatWindows * v0, int32_t v1);
static inline int32_t f__type_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, uint8_t v2);
static tn_arr * f__part_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, int32_t v2);
static inline int32_t f__nearest_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2);
static inline int32_t f_edit_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, int32_t v2, float v3);
static void f__written_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2);
static void f__make_room_flat_window(S_flat_window_FlatWindows * v0, uint8_t v1, int32_t v2);
static inline int64_t f_call_flat_window(S_flat_window_FlatWindows * v0, uint8_t v1, int64_t v2, int32_t v3, void * v4, int32_t v5, void * v6, int32_t v7);
static inline int64_t f__give_flat_window(void * v0, int32_t v1, tn_arr * v2);
static inline int64_t f__work_flat_window(S_flat_window_FlatWindows * v0, uint8_t v1, int64_t v2, int32_t v3, tn_arr * v4, void * v5, int32_t v6);
static void f__look_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, int64_t v2, tn_arr * v3);
static inline int64_t f__item_flat_window(S_flat_window_FlatWindows * v0, uint8_t v1, int64_t v2, int32_t v3, tn_arr * v4, tn_arr * v5);
static tn_str * f_char(int32_t v0);
static inline int32_t f_byte_cff(tn_arr * v0, int32_t v1);
static inline int32_t f_word_cff(tn_arr * v0, int32_t v1);
static inline int32_t f_short_cff(tn_arr * v0, int32_t v1);
static inline int32_t f_place_cff(tn_arr * v0, int32_t v1);
static inline S_cff_Index f__none_cff(void);
static inline S_cff_Index f__index_cff(tn_arr * v0, int32_t v1);
static inline int32_t f__offset_cff(tn_arr * v0, S_cff_Index v1, int32_t v2);
static inline S_cff__Part f__item_cff(tn_arr * v0, S_cff_Index v1, int32_t v2);
static inline int32_t f__after_cff(tn_arr * v0, int32_t v1);
static tn_arr * f__entry_cff(tn_arr * v0, S_cff__Part v1, int32_t v2);
static inline int32_t f__value_cff(tn_arr * v0, S_cff__Part v1, int32_t v2, int32_t v3);
static inline S_cff_Index f__local_cff(tn_arr * v0, int32_t v1, S_cff__Part v2);
static inline S_cff_Cff f_nothing_cff(void);
static tn_enum * f_open_cff(tn_arr * v0, int32_t v1);
static inline S_cff_Index f__subroutines(tn_arr * v0, S_cff_Cff v1, int32_t v2);
static inline int32_t f_whole_cff(float v0);
static void f__close_cff(S_cff__Pen * v0);
static void f__move_cff(S_cff__Pen * v0, float v1, float v2);
static void f__line_cff(S_cff__Pen * v0, float v1, float v2);
static void f__curve_cff(S_cff__Pen * v0, float v1, float v2, float v3, float v4, float v5, float v6);
static inline int32_t f__curves_cff(S_cff__Pen * v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline int32_t f__lines_cff(S_cff__Pen * v0, tn_arr * v1, int32_t v2, int32_t v3);
static tn_arr * f_outline_of_cff(tn_arr * v0, S_cff_Cff v1, int32_t v2);
static inline uint8_t f__flex(S_cff__Pen * v0, tn_arr * v1, int32_t v2);
static tn_arr * f_fill_raster(tn_arr * v0, float v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static tn_arr * f__edges_raster(tn_arr * v0, float v1);
static inline S_raster__Active f__start_raster(S_raster__Edge v0, int32_t v1, float v2, uint8_t v3);
static void f__piece_raster(tn_arr * v0, int32_t v1, S_raster__Active v2, float v3, float v4, float v5, float v6);
static void f__edge_raster(tn_arr * v0, tn_arr * v1, S_raster__Active v2, float v3);
static void f__slant(tn_arr * v0, tn_arr * v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8, float v9);
static void f__wide_raster(tn_arr * v0, S_raster__Active v1, float v2, float v3);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static void * f__of_gpu_list(void * v0);
static inline int64_t f__get_gpu_list(void * v0, int32_t v1);
static void f__set_gpu_list(void * v0, int32_t v1, int64_t v2);
static void f__fill_floats(int64_t v0, tn_arr * v1, int64_t v2);
static inline uint8_t f__open_gpu_list(void * v0, int64_t v1, int32_t v2);
static void f__write_gpu_list(void * v0, int64_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5);
static inline uint8_t f_set_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_act_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_texture_gpu_list(void * v0, int32_t v1, int32_t v2);
static inline uint8_t f_floats_gpu_list(void * v0, int32_t v1, tn_arr * v2);
static inline int64_t f__uniforms_gpu_list(void * v0, int32_t v1, int64_t v2);
static S_ui_font_Fonts * f_fonts_ui_font(void * v0);
static S_ui_font_Sheet * f__sheet_ui_font(int32_t v0, int32_t v1);
static inline int32_t f__room_ui_font(S_ui_font_Sheet * v0, int32_t v1, int32_t v2);
static void f__placed_ui_font(S_ui_font_Sheet * v0, int32_t v1, int32_t v2);
static inline int32_t f__place_of_ui_font(S_ui_font_Sheet * v0, int32_t v1);
static inline S_ui_font_UiGlyph f__put_ui_font(S_ui_font_Sheet * v0, int32_t v1, S_ui_font_UiGlyph v2);
static inline uint8_t f_add_ui_font(S_ui_font_Fonts * v0, tn_arr * v1, tn_str * v2, uint8_t v3, int32_t v4);
static inline uint8_t f__add_help(S_ui_font_Fonts * v0, tn_arr * v1, tn_str * v2);
static inline uint8_t f_load_later(S_ui_font_Fonts * v0);
static inline int32_t f_high_face(S_ui_font_Fonts * v0, int32_t v1);
static inline int32_t f__new_face(S_ui_font_Fonts * v0, S_ui_font_FontFile * v1, int32_t v2, float v3, uint8_t v4);
static inline int32_t f__find_ui_font(S_ui_font_FontFile * v0, int32_t v1);
static inline S_ui_font_UiGlyph f_glyph_ui_font(S_ui_font_Fonts * v0, S_ui_font_FontFace * v1, int32_t v2);
static inline S_ui_font_UiGlyph f_white_ui_font(S_ui_font_Sheet * v0);
static tn_arr * f__codes_ui_font(tn_arr * v0);
static tn_arr * f_line_of(tn_arr * v0);
static inline S_ui_font_UiGlyph f_there_ui_font(S_ui_font_Sheet * v0, int32_t v1);
static inline uint8_t f_is_there_ui_font(S_ui_font_Sheet * v0, int32_t v1);
static inline float f_clamp_f32_(float v0, float v1, float v2);
static inline int64_t f_flat_draw_of_lambda_view_flat(void * v0, uint8_t v1, uint8_t v2, int64_t v3, int32_t v4, void * v5, int32_t v6, void * v7, int32_t v8);
static inline int64_t f_flat_draw_of_lambda_view_flat_n(void * v0, uint8_t v1, uint8_t v2, int64_t v3, int32_t v4, void * v5, int32_t v6, void * v7, int32_t v8);
static inline uint8_t f_find_lambda_glyphs(void * v0, int32_t v1);
static inline uint8_t f_find_lambda_glyphs_n(void * v0, int32_t v1);
static inline int32_t f__joined_lambda_glyphs(void * v0, int32_t v1, int32_t v2);
static inline int32_t f__joined_lambda_glyphs_n(void * v0, int32_t v1, int32_t v2);
static void f_flat_lambda(void * v0, tn_str * v1);
struct c_mesh_reduce_111 { int32_t * p_186; tn_u8 *o_186; };
static void w_mesh_reduce_110(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_111 *c = c_;
int32_t * p_186 = c->p_186; tn_u8 *o_186 = c->o_186;
int32_t v1;
for (int64_t i_186 = lo; i_186 < hi; i_186++) {
v1 = p_186[i_186];
uint8_t t_187 = f_is_rtl(v1);
uint8_t t_188 = t_187;
if (t_188) {
int32_t t_189 = f__class_text_direction(v1);
t_188 = (t_189 == 1);
}
if (t_188) { *acc = 1; return; }
}
}
struct c_mesh_reduce_112 { int32_t * p_190; int32_t *o_190; uint8_t v7; };
static void w_mesh_reduce_111(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_112 *c = c_;
int32_t * p_190 = c->p_190; int32_t *o_190 = c->o_190;
uint8_t v7 = c->v7;
int32_t v21;
for (int64_t i_190 = lo; i_190 < hi; i_190++) {
v21 = p_190[i_190];
int32_t t_191;
uint8_t t_192 = (v21 == 1);
switch (t_192) {
case INT64_C(1):
{
t_191 = 1;
break;
}
default: {
int32_t t_193;
uint8_t t_194 = (v21 == 0);
if (t_194) {
t_194 = (!v7);
}
uint8_t t_195 = t_194;
switch (t_195) {
case INT64_C(1):
{
t_193 = 0;
break;
}
default: {
t_193 = 2;
break;
}
}
t_191 = t_193;
break;
}
}
o_190[i_190] = t_191;
}
}
struct c_mesh_reduce_1088 { S_raster__Edge * p_103; float *o_103; };
static void w_mesh_reduce_968(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1088 *c = c_;
S_raster__Edge * p_103 = c->p_103; float *o_103 = c->o_103;
S_raster__Edge v12;
for (int64_t i_103 = lo; i_103 < hi; i_103++) {
v12 = p_103[i_103];
float t_104 = v12.f1;
o_103[i_103] = t_104;
}
}
static void * f_flat_draw_of(void * v0, tn_arr * v1, tn_arr * v2, float v3, float v4) {
S_gpu_Gpu * v5;
tn_enum * v6;
S_flat_draw_FlatDraw * v7;
S_flat_window_FlatWindows * v8;
uint8_t v9;
uint8_t v10;
int64_t v11;
int32_t v12;
void * v13;
int32_t v14;
void * v15;
int32_t v16;
uint8_t v17;
uint8_t v18;
int64_t v19;
int32_t v20;
void * v21;
int32_t v22;
void * v23;
int32_t v24;
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
v5 = t_1;
tn_arr * t_2 = tn_arr_copy(v2, 1, 56824430601);
tn_enum * t_3 = f_flat_flat_draw(t_2, v3);
v6 = t_3;
tn_enum * t_4 = v6;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_521d44f2 *)t_4)->f0;
#else
v7 = ((V_44e0c6ae *)t_4)->f0;
#endif
uint8_t t_5 = f_open_flat_draw(v5, v7, v1);
S_flat_window_FlatWindows * t_6 = f_windows_flat_window(v7, v4);
v8 = t_6;
#if __SIZEOF_POINTER__ == 8
void * t_7 = tn_alloc(32);
#else
void * t_7 = tn_alloc(20);
#endif
*(void **)t_7 = (void *)f_flat_draw_of_lambda_view_flat;
*(S_flat_window_FlatWindows * *)((char *)t_7 + 8) = v8;
#if __SIZEOF_POINTER__ == 8
*(S_gpu_Gpu * *)((char *)t_7 + 16) = v5;
*(S_flat_draw_FlatDraw * *)((char *)t_7 + 24) = v7;
#else
*(S_gpu_Gpu * *)((char *)t_7 + 12) = v5;
*(S_flat_draw_FlatDraw * *)((char *)t_7 + 16) = v7;
#endif
return t_7;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static void *const k_8 = (void *)f_flat_draw_of_lambda_view_flat_n;
return ((void *)&k_8);
}
static inline uint8_t f__is_glyphs(tn_arr * v0, int32_t v1, tn_str * v2) {
int32_t v3;
int32_t t_1 = v2->len;
int32_t t_2 = t_1;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->d;
{
for (v3 = 0; v3 < t_2; v3++) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_4), 0)) tn_panic(217, 80195092519, 0, 0);
int32_t t_5 = f_byte_cff(v0, t_4);
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 80195092519, t_6, l_3);
int32_t t_7 = (uint8_t)((char *)d_3)[t_6];
if ((t_5 != t_7)) {
return 0;
}
}

}

return 1;
}
static inline int32_t f__table_glyphs(tn_arr * v0, int32_t v1, tn_str * v2) {
int32_t v3;
int32_t v4;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_1), 0)) tn_panic(217, 80195092525, 0, 0);
int32_t t_2 = f_word_cff(v0, t_1);
int32_t t_3 = t_2;
{
for (v3 = 0; v3 < t_3; v3++) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 12, &t_4), 0)) tn_panic(217, 80195092526, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(16, v3, &t_5), 0)) tn_panic(217, 80195092526, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 80195092526, 0, 0);
v4 = t_6;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v4, 16, &t_7), 0)) tn_panic(217, 80195092527, 0, 0);
int32_t t_8 = v0->len;
if ((t_7 > t_8)) {
return 0;
}
uint8_t t_9 = f__is_glyphs(v0, v4, v2);
if (t_9) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, 8, &t_10), 0)) tn_panic(217, 80195092528, 0, 0);
int32_t t_11 = f_place_cff(v0, t_10);
int32_t t_12 = 0 > t_11 ? 0 : t_11;
return t_12;
}
}

}

return 0;
}
static inline int32_t f_count_in_glyphs(tn_arr * v0) {
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 116,116,99,102,0 } };
uint8_t t_2 = f__is_glyphs(v0, 0, ((tn_str *)&s_1));
if (t_2) {
int32_t t_3 = f_place_cff(v0, 8);
int32_t t_4 = 0 > t_3 ? 0 : t_3;
return t_4;
}
int32_t t_5;
int32_t t_6 = f_place_cff(v0, 0);
uint8_t t_7 = (t_6 == 65536);
if (!t_7) {
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 79,84,84,79,0 } };
uint8_t t_9 = f__is_glyphs(v0, 0, ((tn_str *)&s_8));
t_7 = t_9;
}
uint8_t t_10 = t_7;
if (!t_10) {
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 116,114,117,101,0 } };
uint8_t t_12 = f__is_glyphs(v0, 0, ((tn_str *)&s_11));
t_10 = t_12;
}
uint8_t t_13 = t_10;
switch (t_13) {
case INT64_C(1):
{
t_5 = 1;
break;
}
default: {
t_5 = 0;
break;
}
}
return t_5;
}
static tn_enum * f_open_in(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
S_cff_Cff v11;
tn_str * v12;
S_cff_Cff v13;
S_glyphs_Tables v14;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
int32_t t_2 = f_count_in_glyphs(v0);
t_1 = (v1 >= t_2);
}
if (t_1) {
static const struct { int32_t len; char d[25]; } s_3 = { 24, { 110,111,32,115,117,99,104,32,102,111,110,116,32,105,110,32,116,104,101,32,102,105,108,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_81));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_81));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_81 *)t_4)->f0 = ((tn_str *)&s_3);
#else
((V_ea9277c9_81 *)t_4)->f0 = ((tn_str *)&s_3);
#endif
return t_4;
}
int32_t t_5;
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 116,116,99,102,0 } };
uint8_t t_7 = f__is_glyphs(v0, 0, ((tn_str *)&s_6));
uint8_t t_8 = t_7;
switch (t_8) {
case INT64_C(1):
{
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_9), 0)) tn_panic(217, 80195092556, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(12, t_9, &t_10), 0)) tn_panic(217, 80195092556, 0, 0);
int32_t t_11 = f_place_cff(v0, t_10);
t_5 = t_11;
break;
}
default: {
t_5 = 0;
break;
}
}
v2 = t_5;
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 104,101,97,100,0 } };
int32_t t_13 = f__table_glyphs(v0, v2, ((tn_str *)&s_12));
v3 = t_13;
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 104,104,101,97,0 } };
int32_t t_15 = f__table_glyphs(v0, v2, ((tn_str *)&s_14));
v4 = t_15;
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 104,109,116,120,0 } };
int32_t t_17 = f__table_glyphs(v0, v2, ((tn_str *)&s_16));
v5 = t_17;
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 103,108,121,102,0 } };
int32_t t_19 = f__table_glyphs(v0, v2, ((tn_str *)&s_18));
v6 = t_19;
static const struct { int32_t len; char d[5]; } s_20 = { 4, { 108,111,99,97,0 } };
int32_t t_21 = f__table_glyphs(v0, v2, ((tn_str *)&s_20));
v7 = t_21;
static const struct { int32_t len; char d[5]; } s_22 = { 4, { 99,109,97,112,0 } };
int32_t t_23 = f__table_glyphs(v0, v2, ((tn_str *)&s_22));
int32_t t_24 = f__characters_glyphs(v0, t_23);
v8 = t_24;
uint8_t t_25 = (v3 == 0);
if (!t_25) {
t_25 = (v4 == 0);
}
uint8_t t_26 = t_25;
if (!t_26) {
t_26 = (v5 == 0);
}
uint8_t t_27 = t_26;
if (!t_27) {
t_27 = (v8 == 0);
}
uint8_t t_28 = t_27;
if (!t_28) {
uint8_t t_29 = (v6 > 0);
if (t_29) {
t_29 = (v7 == 0);
}
t_28 = t_29;
}
if (t_28) {
static const struct { int32_t len; char d[23]; } s_30 = { 22, { 116,104,101,32,102,111,110,116,32,108,97,99,107,115,32,97,32,116,97,98,108,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_93a359bc_81));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_ea9277c9_81));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_81 *)t_31)->f0 = ((tn_str *)&s_30);
#else
((V_ea9277c9_81 *)t_31)->f0 = ((tn_str *)&s_30);
#endif
return t_31;
}
static const struct { int32_t len; char d[5]; } s_32 = { 4, { 109,97,120,112,0 } };
int32_t t_33 = f__table_glyphs(v0, v2, ((tn_str *)&s_32));
v9 = t_33;
static const struct { int32_t len; char d[5]; } s_34 = { 4, { 67,70,70,32,0 } };
int32_t t_35 = f__table_glyphs(v0, v2, ((tn_str *)&s_34));
v10 = t_35;
uint8_t t_36 = (v6 == 0);
if (t_36) {
t_36 = (v10 == 0);
}
if (t_36) {
static const struct { int32_t len; char d[25]; } s_37 = { 24, { 116,104,101,32,102,111,110,116,32,104,97,115,32,110,111,32,111,117,116,108,105,110,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_81));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_81));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_81 *)t_38)->f0 = ((tn_str *)&s_37);
#else
((V_ea9277c9_81 *)t_38)->f0 = ((tn_str *)&s_37);
#endif
return t_38;
}
S_cff_Cff t_39 = f_nothing_cff();
v11 = t_39;
if ((v6 == 0)) {
S_cff_Cff t_40;
tn_enum * t_41 = f_open_cff(v0, v10);
tn_enum * t_42 = t_41;
switch (t_42->tag) {
case INT64_C(0):
{
v13 = ((V_9776ceed *)t_42)->f0;
t_40 = v13;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_286 *)t_42)->f0;
tn_enum * t_43 = tn_alloc(sizeof(V_93a359bc_81));
#else
v12 = ((V_ea9277c9_286 *)t_42)->f0;
tn_enum * t_43 = tn_alloc(sizeof(V_ea9277c9_81));
#endif
t_43->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_81 *)t_43)->f0 = v12;
#else
((V_ea9277c9_81 *)t_43)->f0 = v12;
#endif
return t_43;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v11 = t_40;
}
static const struct { int32_t len; char d[5]; } s_44 = { 4, { 107,101,114,110,0 } };
int32_t t_45 = f__table_glyphs(v0, v2, ((tn_str *)&s_44));
static const struct { int32_t len; char d[5]; } s_46 = { 4, { 71,80,79,83,0 } };
int32_t t_47 = f__table_glyphs(v0, v2, ((tn_str *)&s_46));
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(v3, 50, &t_48), 0)) tn_panic(217, 80195092569, 0, 0);
int32_t t_49 = f_word_cff(v0, t_48);
int32_t t_50;
uint8_t t_51 = (v9 > 0);
switch (t_51) {
case INT64_C(1):
{
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_52), 0)) tn_panic(217, 80195092569, 0, 0);
int32_t t_53 = f_word_cff(v0, t_52);
t_50 = t_53;
break;
}
default: {
t_50 = 65535;
break;
}
}
S_glyphs_Tables t_54 = (S_glyphs_Tables){ .f0 = v2, .f1 = v8, .f2 = v6, .f3 = v7, .f4 = v5, .f5 = v4, .f6 = v3, .f7 = t_45, .f8 = t_47, .f9 = (t_49 == 1), .f10 = t_50, .f11 = v11 };
v14 = t_54;
S_glyphs_Font * t_55 = tn_alloc(sizeof(S_glyphs_Font));
t_55->f0 = v0;
t_55->f1 = v14;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_56 = tn_alloc(sizeof(V_bf279d0a));
#else
tn_enum * t_56 = tn_alloc(sizeof(V_00699755));
#endif
t_56->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_bf279d0a *)t_56)->f0 = t_55;
#else
((V_00699755 *)t_56)->f0 = t_55;
#endif
return t_56;
}
static inline int32_t f__characters_glyphs(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
v2 = 0;
if ((v1 == 0)) {
return 0;
}
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_1), 0)) tn_panic(217, 80195092577, 0, 0);
int32_t t_2 = f_word_cff(v0, t_1);
int32_t t_3 = t_2;
{
for (v3 = 0; v3 < t_3; v3++) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_4), 0)) tn_panic(217, 80195092578, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(8, v3, &t_5), 0)) tn_panic(217, 80195092578, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 80195092578, 0, 0);
v4 = t_6;
int32_t t_7 = f_word_cff(v0, v4);
v5 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_8), 0)) tn_panic(217, 80195092580, 0, 0);
int32_t t_9 = f_word_cff(v0, t_8);
v6 = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_10), 0)) tn_panic(217, 80195092581, 0, 0);
int32_t t_11 = f_place_cff(v0, t_10);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, t_11, &t_12), 0)) tn_panic(217, 80195092581, 0, 0);
v7 = t_12;
uint8_t t_13 = (v5 == 0);
if (!t_13) {
uint8_t t_14 = (v5 == 3);
if (t_14) {
uint8_t t_15 = (v6 == 1);
if (!t_15) {
t_15 = (v6 == 10);
}
t_14 = t_15;
}
t_13 = t_14;
}
if (t_13) {
int32_t t_16 = f_word_cff(v0, v7);
v8 = t_16;
uint8_t t_17 = (v8 == 0);
if (!t_17) {
t_17 = (v8 == 4);
}
uint8_t t_18 = t_17;
if (!t_18) {
t_18 = (v8 == 6);
}
uint8_t t_19 = t_18;
if (!t_19) {
t_19 = (v8 == 12);
}
uint8_t t_20 = t_19;
if (!t_20) {
t_20 = (v8 == 13);
}
if (t_20) {
v2 = v7;
}
}
}

}

return v2;
}
static inline int32_t f_find_glyphs(S_glyphs_Font * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int32_t t_2 = v0->f1.f1;
v3 = t_2;
int32_t t_3 = f_word_cff(v2, v3);
v4 = t_3;
if ((v1 < 0)) {
return 0;
}
if ((v4 == 0)) {
int32_t t_4;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_5), 0)) tn_panic(217, 80195092596, 0, 0);
int32_t t_6 = f_word_cff(v2, t_5);
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, 6, &t_7), 0)) tn_panic(217, 80195092596, 0, 0);
uint8_t t_8 = (v1 < t_7);
switch (t_8) {
case INT64_C(1):
{
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v3, 6, &t_9), 0)) tn_panic(217, 80195092596, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v1, &t_10), 0)) tn_panic(217, 80195092596, 0, 0);
int32_t t_11 = f_byte_cff(v2, t_10);
t_4 = t_11;
break;
}
default: {
t_4 = 0;
break;
}
}
return t_4;
}
if ((v4 == 6)) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v3, 6, &t_12), 0)) tn_panic(217, 80195092598, 0, 0);
int32_t t_13 = f_word_cff(v2, t_12);
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(v1, t_13, &t_14), 0)) tn_panic(217, 80195092598, 0, 0);
v5 = t_14;
int32_t t_15;
uint8_t t_16 = (v5 >= 0);
if (t_16) {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, 8, &t_17), 0)) tn_panic(217, 80195092599, 0, 0);
int32_t t_18 = f_word_cff(v2, t_17);
t_16 = (v5 < t_18);
}
uint8_t t_19 = t_16;
switch (t_19) {
case INT64_C(1):
{
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v3, 10, &t_20), 0)) tn_panic(217, 80195092599, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(v5, 2, &t_21), 0)) tn_panic(217, 80195092599, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_20, t_21, &t_22), 0)) tn_panic(217, 80195092599, 0, 0);
int32_t t_23 = f_word_cff(v2, t_22);
t_15 = t_23;
break;
}
default: {
t_15 = 0;
break;
}
}
return t_15;
}
if ((v4 == 4)) {
if ((v1 > 65535)) {
return 0;
}
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v3, 6, &t_24), 0)) tn_panic(217, 80195092603, 0, 0);
int32_t t_25 = f_word_cff(v2, t_24);
v6 = (t_25 / 2);
#if __SIZEOF_POINTER__ == 8
void * t_26 = tn_alloc(24);
#else
void * t_26 = tn_alloc(20);
#endif
*(void **)t_26 = (void *)f_find_lambda_glyphs;
*(tn_arr * *)((char *)t_26 + 8) = v2;
#if __SIZEOF_POINTER__ == 8
*(int32_t *)((char *)t_26 + 16) = v3;
*(int32_t *)((char *)t_26 + 20) = v1;
#else
*(int32_t *)((char *)t_26 + 12) = v3;
*(int32_t *)((char *)t_26 + 16) = v1;
#endif
int32_t t_27 = f__first_glyphs(v6, t_26);
v8 = t_27;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v3, 16, &t_28), 0)) tn_panic(217, 80195092605, 0, 0);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, (v6 * 2), &t_29), 0)) tn_panic(217, 80195092605, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(v8, 2, &t_30), 0)) tn_panic(217, 80195092605, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_29, t_30, &t_31), 0)) tn_panic(217, 80195092605, 0, 0);
int32_t t_32 = f_word_cff(v2, t_31);
v9 = t_32;
uint8_t t_33 = (v8 == v6);
if (!t_33) {
t_33 = (v1 < v9);
}
if (t_33) {
return 0;
}
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v3, 16, &t_34), 0)) tn_panic(217, 80195092607, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_mul_overflow(v6, 6, &t_35), 0)) tn_panic(217, 80195092607, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(t_34, t_35, &t_36), 0)) tn_panic(217, 80195092607, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_mul_overflow(v8, 2, &t_37), 0)) tn_panic(217, 80195092607, 0, 0);
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_36, t_37, &t_38), 0)) tn_panic(217, 80195092607, 0, 0);
v10 = t_38;
int32_t t_39 = f_word_cff(v2, v10);
v11 = t_39;
int32_t t_40;
uint8_t t_41 = (v11 == 0);
switch (t_41) {
case INT64_C(1):
{
t_40 = v1;
break;
}
default: {
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v10, v11, &t_42), 0)) tn_panic(217, 80195092609, 0, 0);
int32_t t_43; if (__builtin_expect(__builtin_sub_overflow(v1, v9, &t_43), 0)) tn_panic(217, 80195092609, 0, 0);
int32_t t_44; if (__builtin_expect(__builtin_mul_overflow(t_43, 2, &t_44), 0)) tn_panic(217, 80195092609, 0, 0);
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(t_42, t_44, &t_45), 0)) tn_panic(217, 80195092609, 0, 0);
int32_t t_46 = f_word_cff(v2, t_45);
t_40 = t_46;
break;
}
}
v12 = t_40;
int32_t t_47;
uint8_t t_48 = (v11 != 0);
if (t_48) {
t_48 = (v12 == 0);
}
uint8_t t_49 = t_48;
switch (t_49) {
case INT64_C(1):
{
t_47 = 0;
break;
}
default: {
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v3, 16, &t_50), 0)) tn_panic(217, 80195092610, 0, 0);
int32_t t_51; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_51), 0)) tn_panic(217, 80195092610, 0, 0);
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(t_50, t_51, &t_52), 0)) tn_panic(217, 80195092610, 0, 0);
int32_t t_53; if (__builtin_expect(__builtin_mul_overflow(v8, 2, &t_53), 0)) tn_panic(217, 80195092610, 0, 0);
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(t_52, t_53, &t_54), 0)) tn_panic(217, 80195092610, 0, 0);
int32_t t_55 = f_word_cff(v2, t_54);
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v12, t_55, &t_56), 0)) tn_panic(217, 80195092610, 0, 0);
t_47 = (t_56 & 65535);
break;
}
}
return t_47;
}
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(v3, 12, &t_57), 0)) tn_panic(217, 80195092612, 0, 0);
int32_t t_58 = f_place_cff(v2, t_57);
int32_t t_59 = 0 > t_58 ? 0 : t_58;
v13 = t_59;
int32_t t_60 = v2->len;
int32_t t_61 = (t_60 / 12);
int32_t t_62 = t_61 < v13 ? t_61 : v13;
#if __SIZEOF_POINTER__ == 8
void * t_63 = tn_alloc(24);
#else
void * t_63 = tn_alloc(20);
#endif
*(void **)t_63 = (void *)f_find_lambda_glyphs_n;
*(tn_arr * *)((char *)t_63 + 8) = v2;
#if __SIZEOF_POINTER__ == 8
*(int32_t *)((char *)t_63 + 16) = v3;
*(int32_t *)((char *)t_63 + 20) = v1;
#else
*(int32_t *)((char *)t_63 + 12) = v3;
*(int32_t *)((char *)t_63 + 16) = v1;
#endif
int32_t t_64 = f__first_glyphs(t_62, t_63);
v15 = t_64;
int32_t t_65; if (__builtin_expect(__builtin_add_overflow(v3, 16, &t_65), 0)) tn_panic(217, 80195092614, 0, 0);
int32_t t_66; if (__builtin_expect(__builtin_mul_overflow(v15, 12, &t_66), 0)) tn_panic(217, 80195092614, 0, 0);
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(t_65, t_66, &t_67), 0)) tn_panic(217, 80195092614, 0, 0);
v16 = t_67;
uint8_t t_68 = (v15 >= v13);
if (!t_68) {
int32_t t_69 = f_place_cff(v2, v16);
t_68 = (v1 < t_69);
}
if (t_68) {
return 0;
}
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v16, 8, &t_70), 0)) tn_panic(217, 80195092616, 0, 0);
int32_t t_71 = f_place_cff(v2, t_70);
int32_t t_72 = 0 > t_71 ? 0 : t_71;
int32_t t_73;
uint8_t t_74 = (v4 == 12);
switch (t_74) {
case INT64_C(1):
{
int32_t t_75 = f_place_cff(v2, v16);
int32_t t_76; if (__builtin_expect(__builtin_sub_overflow(v1, t_75, &t_76), 0)) tn_panic(217, 80195092616, 0, 0);
t_73 = t_76;
break;
}
default: {
t_73 = 0;
break;
}
}
int32_t t_77; if (__builtin_expect(__builtin_add_overflow(t_72, t_73, &t_77), 0)) tn_panic(217, 80195092616, 0, 0);
return t_77;
}
static inline int32_t f__first_glyphs(int32_t v0, void * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
v2 = 0;
v3 = v0;
for (;;) {
if (!(v2 < v3)) break;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_1), 0)) tn_panic(217, 80195092624, 0, 0);
v4 = (t_1 / 2);
uint8_t t_2 = ((uint8_t (*)(void *, int32_t))*(void **)v1)(v1, v4);
if (t_2) {
v3 = v4;
} else {
v2 = (v4 + 1);
}
}


return v2;
}
static inline int32_t f_advance_glyphs(S_glyphs_Font * v0, int32_t v1) {
int32_t v2;
tn_arr * t_1 = v0->f0;
int32_t t_2 = v0->f1.f5;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 34, &t_3), 0)) tn_panic(217, 80195092632, 0, 0);
int32_t t_4 = f_word_cff(t_1, t_3);
v2 = t_4;
tn_arr * t_5 = v0->f0;
int32_t t_6 = v0->f1.f4;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_7), 0)) tn_panic(217, 80195092633, 0, 0);
int32_t t_8 = t_7 < v1 ? t_7 : v1;
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(4, t_8, &t_9), 0)) tn_panic(217, 80195092633, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_6, t_9, &t_10), 0)) tn_panic(217, 80195092633, 0, 0);
int32_t t_11 = f_word_cff(t_5, t_10);
return t_11;
}
static inline int32_t f_em_glyphs(S_glyphs_Font * v0) {
tn_arr * t_1 = v0->f0;
int32_t t_2 = v0->f1.f6;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 18, &t_3), 0)) tn_panic(217, 80195092644, 0, 0);
int32_t t_4 = f_word_cff(t_1, t_3);
int32_t t_5 = 1 > t_4 ? 1 : t_4;
return t_5;
}
static inline S_glyphs_Lines f_lines_glyphs(S_glyphs_Font * v0, uint8_t v1) {
int32_t v2;
int32_t v3;
int32_t t_1;
uint8_t t_2 = v1;
switch (t_2) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
tn_arr * t_3 = v0->f0;
int32_t t_4 = v0->f1.f0;
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 79,83,47,50,0 } };
int32_t t_6 = f__table_glyphs(t_3, t_4, ((tn_str *)&s_5));
t_1 = t_6;
break;
}
}
v2 = t_1;
int32_t t_7;
uint8_t t_8 = (v2 > 0);
switch (t_8) {
case INT64_C(1):
{
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v2, 68, &t_9), 0)) tn_panic(217, 80195092650, 0, 0);
t_7 = t_9;
break;
}
default: {
int32_t t_10 = v0->f1.f5;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 4, &t_11), 0)) tn_panic(217, 80195092650, 0, 0);
t_7 = t_11;
break;
}
}
v3 = t_7;
tn_arr * t_12 = v0->f0;
int32_t t_13 = f_short_cff(t_12, v3);
tn_arr * t_14 = v0->f0;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_15), 0)) tn_panic(217, 80195092651, 0, 0);
int32_t t_16 = f_short_cff(t_14, t_15);
tn_arr * t_17 = v0->f0;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_18), 0)) tn_panic(217, 80195092651, 0, 0);
int32_t t_19 = f_short_cff(t_17, t_18);
return ((S_glyphs_Lines){ .f0 = t_13, .f1 = t_16, .f2 = t_19 });
}
static tn_str * f_name_glyphs(S_glyphs_Font * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_str * v7;
int32_t v8;
int32_t v9;
int32_t v10;
uint8_t v11;
int own7 = 0;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int32_t t_2 = v0->f1.f0;
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 110,97,109,101,0 } };
int32_t t_4 = f__table_glyphs(v2, t_2, ((tn_str *)&s_3));
v3 = t_4;
if ((v3 == 0)) {
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
return ((tn_str *)&s_5);
}
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_6), 0)) tn_panic(217, 80195092659, 0, 0);
int32_t t_7 = f_word_cff(v2, t_6);
int32_t t_8 = t_7;
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v4 = 0; v4 < t_8; v4++) { tn_release(m_9); tn_del_round(dr_10);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 6, &t_11), 0)) tn_panic(217, 80195092660, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(12, v4, &t_12), 0)) tn_panic(217, 80195092660, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_11, t_12, &t_13), 0)) tn_panic(217, 80195092660, 0, 0);
v5 = t_13;
int32_t t_14 = f_word_cff(v2, v5);
uint8_t t_15 = (t_14 != 3);
if (!t_15) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_16), 0)) tn_panic(217, 80195092661, 0, 0);
int32_t t_17 = f_word_cff(v2, t_16);
t_15 = (t_17 != 1);
}
uint8_t t_18 = t_15;
if (!t_18) {
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v5, 4, &t_19), 0)) tn_panic(217, 80195092661, 0, 0);
int32_t t_20 = f_word_cff(v2, t_19);
t_18 = (t_20 != 1033);
}
uint8_t t_21 = t_18;
if (!t_21) {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v5, 6, &t_22), 0)) tn_panic(217, 80195092661, 0, 0);
int32_t t_23 = f_word_cff(v2, t_22);
t_21 = (t_23 != v1);
}
if (t_21) {
continue;
}
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_24), 0)) tn_panic(217, 80195092662, 0, 0);
int32_t t_25 = f_word_cff(v2, t_24);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v3, t_25, &t_26), 0)) tn_panic(217, 80195092662, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v5, 10, &t_27), 0)) tn_panic(217, 80195092662, 0, 0);
int32_t t_28 = f_word_cff(v2, t_27);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_26, t_28, &t_29), 0)) tn_panic(217, 80195092662, 0, 0);
v6 = t_29;
static const struct { int32_t len; char d[1]; } s_30 = { 0, { 0 } };
v7 = ((tn_str *)&s_30);
own7 = 0;
v8 = 0;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v5, 8, &t_31), 0)) tn_panic(217, 80195092665, 0, 0);
int32_t t_32 = f_word_cff(v2, t_31);
int32_t t_33 = (t_32 / 2);
tn_side sv0; tn_side_enter(&sv0);
char *m_34 = tn_mark();
int64_t dr_35 = tn_del_in();
{
for (v9 = 0; v9 < t_33; v9++) { tn_release(m_34); tn_del_round(dr_35);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v6, (v9 * 2), &t_36), 0)) tn_panic(217, 80195092666, 0, 0);
int32_t t_37 = f_word_cff(v2, t_36);
v10 = t_37;
uint8_t t_38 = (v10 >= 55296);
if (t_38) {
t_38 = (v10 < 56320);
}
if (t_38) {
v8 = v10;
} else {
uint8_t t_39 = (v10 >= 56320);
if (t_39) {
t_39 = (v10 < 57344);
}
v11 = t_39;
int32_t t_40;
uint8_t t_41 = v11;
switch (t_41) {
case INT64_C(1):
{
int32_t t_42;
uint8_t t_43 = (v8 > 0);
switch (t_43) {
case INT64_C(1):
{
int32_t t_44; if (__builtin_expect(__builtin_sub_overflow(v8, 55296, &t_44), 0)) tn_panic(217, 80195092669, 0, 0);
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(t_44, 1024, &t_45), 0)) tn_panic(217, 80195092669, 0, 0);
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(65536, t_45, &t_46), 0)) tn_panic(217, 80195092669, 0, 0);
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, v10, &t_47), 0)) tn_panic(217, 80195092669, 0, 0);
int32_t t_48; if (__builtin_expect(__builtin_sub_overflow(t_47, 56320, &t_48), 0)) tn_panic(217, 80195092669, 0, 0);
t_42 = t_48;
break;
}
default: {
t_42 = 65533;
break;
}
}
t_40 = t_42;
break;
}
default: {
t_40 = v10;
break;
}
}
tn_str * t_49 = f_char(t_40);
v7 = tn_append_in(v7, own7, t_49, &sv0); own7 = 1;
v8 = 0;
}
}
tn_release(m_34); tn_del_round(dr_35);
}
tn_side_exit(&sv0); tn_del_out(dr_35);
own7 = 0;
tn_str * t_50 = v7;
tn_del_out(dr_10);
return t_50;
}
tn_release(m_9); tn_del_round(dr_10);
}
 tn_del_out(dr_10);
static const struct { int32_t len; char d[1]; } s_51 = { 0, { 0 } };
return ((tn_str *)&s_51);
}
static inline int32_t f__place_glyphs(S_glyphs_Font * v0, int32_t v1) {
int32_t v2;
int32_t v3;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
int32_t t_2 = v0->f1.f10;
t_1 = (v1 >= t_2);
}
if (t_1) {
return (-1);
}
int32_t t_3;
uint8_t t_4 = v0->f1.f9;
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = v0->f0;
int32_t t_7 = v0->f1.f3;
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_8), 0)) tn_panic(217, 80195092761, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_7, t_8, &t_9), 0)) tn_panic(217, 80195092761, 0, 0);
int32_t t_10 = f_place_cff(t_6, t_9);
t_3 = t_10;
break;
}
default: {
tn_arr * t_11 = v0->f0;
int32_t t_12 = v0->f1.f3;
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_13), 0)) tn_panic(217, 80195092761, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_12, t_13, &t_14), 0)) tn_panic(217, 80195092761, 0, 0);
int32_t t_15 = f_word_cff(t_11, t_14);
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(t_15, 2, &t_16), 0)) tn_panic(217, 80195092761, 0, 0);
t_3 = t_16;
break;
}
}
v2 = t_3;
int32_t t_17;
uint8_t t_18 = v0->f1.f9;
uint8_t t_19 = t_18;
switch (t_19) {
case INT64_C(1):
{
tn_arr * t_20 = v0->f0;
int32_t t_21 = v0->f1.f3;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_22), 0)) tn_panic(217, 80195092762, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_21, t_22, &t_23), 0)) tn_panic(217, 80195092762, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 4, &t_24), 0)) tn_panic(217, 80195092762, 0, 0);
int32_t t_25 = f_place_cff(t_20, t_24);
t_17 = t_25;
break;
}
default: {
tn_arr * t_26 = v0->f0;
int32_t t_27 = v0->f1.f3;
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_28), 0)) tn_panic(217, 80195092762, 0, 0);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_27, t_28, &t_29), 0)) tn_panic(217, 80195092762, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, 2, &t_30), 0)) tn_panic(217, 80195092762, 0, 0);
int32_t t_31 = f_word_cff(t_26, t_30);
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(t_31, 2, &t_32), 0)) tn_panic(217, 80195092762, 0, 0);
t_17 = t_32;
break;
}
}
v3 = t_17;
int32_t t_33;
uint8_t t_34 = (v2 == v3);
if (!t_34) {
t_34 = (v2 < 0);
}
uint8_t t_35 = t_34;
if (!t_35) {
tn_arr * t_36 = v0->f0;
int32_t t_37 = t_36->len;
t_35 = (v2 >= t_37);
}
uint8_t t_38 = t_35;
switch (t_38) {
case INT64_C(1):
{
t_33 = (-1);
break;
}
default: {
int32_t t_39 = v0->f1.f2;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, v2, &t_40), 0)) tn_panic(217, 80195092763, 0, 0);
t_33 = t_40;
break;
}
}
return t_33;
}
static E_373d748e f_box_glyphs(S_glyphs_Font * v0, int32_t v1) {
int32_t v2;
int32_t t_1 = v0->f1.f2;
if ((t_1 == 0)) {
tn_arr * t_2 = v0->f0;
S_cff_Cff t_3 = v0->f1.f11;
tn_arr * t_4 = f_outline_of_cff(t_2, t_3, v1);
E_373d748e t_5 = f_box_outline(t_4);
return t_5;
}
int32_t t_6 = f__place_glyphs(v0, v1);
v2 = t_6;
if ((v2 < 0)) {
return ((E_373d748e){ .tag = 1 });
}
tn_arr * t_7 = v0->f0;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_8), 0)) tn_panic(217, 80195092771, 0, 0);
int32_t t_9 = f_short_cff(t_7, t_8);
tn_arr * t_10 = v0->f0;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v2, 4, &t_11), 0)) tn_panic(217, 80195092771, 0, 0);
int32_t t_12 = f_short_cff(t_10, t_11);
tn_arr * t_13 = v0->f0;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, 6, &t_14), 0)) tn_panic(217, 80195092771, 0, 0);
int32_t t_15 = f_short_cff(t_13, t_14);
tn_arr * t_16 = v0->f0;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v2, 8, &t_17), 0)) tn_panic(217, 80195092771, 0, 0);
int32_t t_18 = f_short_cff(t_16, t_17);
return ((E_373d748e){ .tag = 0, .v0_0 = ((S_outline_Box){ .f0 = t_9, .f1 = t_12, .f2 = t_15, .f3 = t_18 }) });
}
static tn_arr * f_outline_of_glyphs(S_glyphs_Font * v0, int32_t v1) {
int32_t t_1 = v0->f1.f2;
if ((t_1 == 0)) {
tn_arr * t_2 = v0->f0;
S_cff_Cff t_3 = v0->f1.f11;
tn_arr * t_4 = f_outline_of_cff(t_2, t_3, v1);
return t_4;
}
tn_arr * t_5 = tn_del_arr_new(0, 1, 4, 5156, 80195092776);
((int32_t *)t_5->p)[0] = 1000;
tn_arr * t_6 = f__outline(v0, v1, t_5, 0);
return t_6;
}
static tn_arr * f__outline(S_glyphs_Font * v0, int32_t v1, tn_arr * v2, int32_t v3) {
int32_t v4;
int32_t v5;
int32_t t_1 = f__place_glyphs(v0, v1);
v4 = t_1;
if ((v4 < 0)) {
tn_arr * t_2 = tn_arr_new(0, sizeof(S_outline_Step), 80195092781);
return t_2;
}
tn_arr * t_3 = v0->f0;
int32_t t_4 = f_short_cff(t_3, v4);
v5 = t_4;
tn_arr * t_5;
uint8_t t_6 = (v5 < 0);
switch (t_6) {
case INT64_C(1):
{
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v4, 10, &t_7), 0)) tn_panic(217, 80195092783, 0, 0);
tn_arr * t_8 = f__joined_glyphs(v0, t_7, v2, v3);
t_5 = t_8;
break;
}
default: {
tn_arr * t_9 = v0->f0;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, 10, &t_10), 0)) tn_panic(217, 80195092783, 0, 0);
tn_arr * t_11 = f__simple_glyphs(t_9, t_10, v5);
t_5 = t_11;
break;
}
}
return t_5;
}
static tn_arr * f__simple_glyphs(tn_arr * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
tn_arr * v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
int32_t v15;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_outline_Step), 80195092788);
v3 = t_1;
if ((v2 == 0)) {
return v3;
}
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v2, 2, &t_2), 0)) tn_panic(217, 80195092790, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, t_2, &t_3), 0)) tn_panic(217, 80195092790, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 2, &t_4), 0)) tn_panic(217, 80195092790, 0, 0);
int32_t t_5 = f_word_cff(v0, t_4);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 80195092790, 0, 0);
v4 = t_6;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v2, 2, &t_7), 0)) tn_panic(217, 80195092791, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, t_7, &t_8), 0)) tn_panic(217, 80195092791, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 2, &t_9), 0)) tn_panic(217, 80195092791, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v2, 2, &t_10), 0)) tn_panic(217, 80195092791, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, t_10, &t_11), 0)) tn_panic(217, 80195092791, 0, 0);
int32_t t_12 = f_word_cff(v0, t_11);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_9, t_12, &t_13), 0)) tn_panic(217, 80195092791, 0, 0);
v5 = t_13;
tn_arr * t_14 = tn_del_arr_fill(v4, &(int32_t){ 0 }, 4, 5156, 80195092792);
v6 = t_14;
v7 = 0;
int64_t l_15 = v0->len; void *d_15 = (void *)v0->p;
int64_t l_16 = v6->len; void *d_16 = (void *)v6->p;
for (;;) {
uint8_t t_17 = (v7 < v4);
if (t_17) {
int32_t t_18 = v0->len;
t_17 = (v5 < t_18);
}
if (!t_17) break;
int64_t t_19 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_15, 0)) tn_panic(1, 80195092795, t_19, l_15);
int32_t t_20 = ((tn_u8 *)d_15)[t_19];
v8 = t_20;
v5 = (v5 + 1);
int64_t t_21 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_16, 0)) tn_panic(1, 80195092797, t_21, l_16);
((int32_t *)d_16)[t_21] = v8;
v7 = (v7 + 1);
if (((v8 & 8) != 0)) {
int32_t t_22 = f_byte_cff(v0, v5);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v7, t_22, &t_23), 0)) tn_panic(217, 80195092800, 0, 0);
int32_t t_24 = v4 < t_23 ? v4 : t_23;
v9 = t_24;
int32_t t_25 = v9;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v7, t_25, l_16), 1), 1, 1.0)) {
for (v10 = v7; v10 < t_25; v10++) {
int64_t t_26 = (int64_t)v10;
((int32_t *)d_16)[t_26] = v8;
}
} else {
for (v10 = v7; v10 < t_25; v10++) {
int64_t t_27 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_16, 0)) tn_panic(1, 80195092801, t_27, l_16);
((int32_t *)d_16)[t_27] = v8;
}

}

v7 = v9;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_28), 0)) tn_panic(217, 80195092803, 0, 0);
v5 = t_28;
}
}


if ((v7 < v4)) {
return v3;
}
tn_arr * t_29 = f__numbers_glyphs(v0, v5, v6, 2, 16);
v11 = t_29;
int64_t t_30 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v11->len, 0)) tn_panic(1, 80195092808, t_30, v11->len);
int32_t t_31 = ((int32_t *)v11->p)[t_30];
tn_arr * t_32 = f__numbers_glyphs(v0, t_31, v6, 4, 32);
v12 = t_32;
v13 = 0;
int32_t t_33 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m_34 = tn_mark();
int64_t dr_35 = tn_del_in();
{
for (v14 = 0; v14 < t_33; v14++) { tn_release(m_34); tn_del_round(dr_35);
int32_t t_36; if (__builtin_expect(__builtin_mul_overflow(v14, 2, &t_36), 0)) tn_panic(217, 80195092811, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v1, t_36, &t_37), 0)) tn_panic(217, 80195092811, 0, 0);
int32_t t_38 = f_word_cff(v0, t_37);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 80195092811, 0, 0);
int32_t t_40 = v4 < t_39 ? v4 : t_39;
v15 = t_40;
if ((v15 > v13)) {
tn_ks = &sv0; tn_ksd = 0;
f__contour(v3, v6, v11, v12, v13, v15);
}
int32_t t_41 = v15 > v13 ? v15 : v13;
v13 = t_41;
}
tn_release(m_34); tn_del_round(dr_35);
}
tn_side_exit(&sv0); tn_del_out(dr_35);
return v3;
}
static tn_arr * f__numbers_glyphs(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4) {
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t t_1 = v2->len;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 80195092820, 0, 0);
tn_arr * t_3 = tn_del_arr_fill(t_2, &(int32_t){ 0 }, 4, 5156, 80195092820);
v5 = t_3;
v6 = v1;
v7 = 0;
int32_t t_4 = v2->len;
int32_t t_5 = t_4;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
int64_t l_7 = v5->len; void *d_7 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6) && tn_fits(INT64_C(0), 0, t_5, l_7) && tn_counts_in(v6, INT64_C(3), 0, t_5), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_5; v8++) {
int32_t t_8 = ((int32_t *)d_6)[(int64_t)v8];
v9 = t_8;
if (((v9 & v3) != 0)) {
int32_t t_9;
uint8_t t_10 = ((v9 & v4) != 0);
switch (t_10) {
case INT64_C(1):
{
int32_t t_11 = f_byte_cff(v0, v6);
t_9 = t_11;
break;
}
default: {
int32_t t_12 = f_byte_cff(v0, v6);
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(0, t_12, &t_13), 0)) tn_panic(217, 80195092826, 0, 0);
t_9 = t_13;
break;
}
}
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v7, t_9, &t_14), 0)) tn_panic(217, 80195092826, 0, 0);
v7 = t_14;
v6 = (v6 + 1);
} else {
if (((v9 & v4) == 0)) {
int32_t t_15 = f_short_cff(v0, v6);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v7, t_15, &t_16), 0)) tn_panic(217, 80195092829, 0, 0);
v7 = t_16;
v6 = (v6 + 2);
}
}
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v7, 32768, &t_17), 0)) tn_panic(217, 80195092832, 0, 0);
v7 = ((t_17 & 65535) - 32768);
int64_t t_18 = (int64_t)v8;
((int32_t *)d_7)[t_18] = v7;
}
} else {
for (v8 = 0; v8 < t_5; v8++) {
int64_t t_19 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_6, 0)) tn_panic(1, 80195092824, t_19, l_6);
int32_t t_20 = ((int32_t *)d_6)[t_19];
v9 = t_20;
if (((v9 & v3) != 0)) {
int32_t t_21;
uint8_t t_22 = ((v9 & v4) != 0);
switch (t_22) {
case INT64_C(1):
{
int32_t t_23 = f_byte_cff(v0, v6);
t_21 = t_23;
break;
}
default: {
int32_t t_24 = f_byte_cff(v0, v6);
int32_t t_25; if (__builtin_expect(__builtin_sub_overflow(0, t_24, &t_25), 0)) tn_panic(217, 80195092826, 0, 0);
t_21 = t_25;
break;
}
}
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v7, t_21, &t_26), 0)) tn_panic(217, 80195092826, 0, 0);
v7 = t_26;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_27), 0)) tn_panic(217, 80195092827, 0, 0);
v6 = t_27;
} else {
if (((v9 & v4) == 0)) {
int32_t t_28 = f_short_cff(v0, v6);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v7, t_28, &t_29), 0)) tn_panic(217, 80195092829, 0, 0);
v7 = t_29;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_30), 0)) tn_panic(217, 80195092830, 0, 0);
v6 = t_30;
}
}
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v7, 32768, &t_31), 0)) tn_panic(217, 80195092832, 0, 0);
v7 = ((t_31 & 65535) - 32768);
int64_t t_32 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_7, 0)) tn_panic(1, 80195092833, t_32, l_7);
((int32_t *)d_7)[t_32] = v7;
}

}

int32_t t_33 = v2->len;
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v5->len, 0)) tn_panic(1, 80195092835, t_34, v5->len);
((int32_t *)v5->p)[t_34] = v6;
return v5;
}
static void f__contour(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5) {
int32_t v6;
int32_t v7;
int32_t v8;
uint8_t v9;
uint8_t v10;
uint8_t v11;
int32_t v12;
int32_t v13;
uint8_t v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092841, t_1, v2->len);
int32_t t_2 = ((int32_t *)v2->p)[t_1];
v6 = t_2;
int64_t t_3 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 80195092842, t_3, v3->len);
int32_t t_4 = ((int32_t *)v3->p)[t_3];
v7 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_5), 0)) tn_panic(217, 80195092843, 0, 0);
v8 = t_5;
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 80195092844, t_6, v1->len);
int32_t t_7 = ((int32_t *)v1->p)[t_6];
v9 = ((t_7 & 1) == 0);
uint8_t t_8 = v9;
if (t_8) {
t_8 = (v8 < v5);
}
if (t_8) {
int64_t t_9 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 80195092846, t_9, v1->len);
int32_t t_10 = ((int32_t *)v1->p)[t_9];
v10 = ((t_10 & 1) != 0);
int32_t t_11;
uint8_t t_12 = v10;
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092847, t_13, v2->len);
int32_t t_14 = ((int32_t *)v2->p)[t_13];
t_11 = t_14;
break;
}
default: {
int64_t t_15 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092847, t_15, v2->len);
int32_t t_16 = ((int32_t *)v2->p)[t_15];
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v6, t_16, &t_17), 0)) tn_panic(217, 80195092847, 0, 0);
t_11 = (t_17 >> (1 & 31));
break;
}
}
v6 = t_11;
int32_t t_18;
uint8_t t_19 = v10;
switch (t_19) {
case INT64_C(1):
{
int64_t t_20 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v3->len, 0)) tn_panic(1, 80195092848, t_20, v3->len);
int32_t t_21 = ((int32_t *)v3->p)[t_20];
t_18 = t_21;
break;
}
default: {
int64_t t_22 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 80195092848, t_22, v3->len);
int32_t t_23 = ((int32_t *)v3->p)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v7, t_23, &t_24), 0)) tn_panic(217, 80195092848, 0, 0);
t_18 = (t_24 >> (1 & 31));
break;
}
}
v7 = t_18;
if (v10) {
v8 = (v8 + 1);
}
}
S_outline_Step t_25 = f_move_outline(v6, v7);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Step), ks);
((S_outline_Step *)v0->p)[v0->len++] = t_25;
v11 = 0;
v12 = 0;
v13 = 0;
for (;;) {
if (!(v8 < v5)) break;
int64_t t_26 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 80195092856, t_26, v1->len);
int32_t t_27 = ((int32_t *)v1->p)[t_26];
v14 = ((t_27 & 1) != 0);
if (v11) {
S_outline_Step t_28;
uint8_t t_29 = v14;
switch (t_29) {
case INT64_C(1):
{
int64_t t_30 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092857, t_30, v2->len);
int32_t t_31 = ((int32_t *)v2->p)[t_30];
int64_t t_32 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v3->len, 0)) tn_panic(1, 80195092857, t_32, v3->len);
int32_t t_33 = ((int32_t *)v3->p)[t_32];
S_outline_Step t_34 = f_curve_outline(v12, v13, t_31, t_33);
t_28 = t_34;
break;
}
default: {
int64_t t_35 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092857, t_35, v2->len);
int32_t t_36 = ((int32_t *)v2->p)[t_35];
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v12, t_36, &t_37), 0)) tn_panic(217, 80195092857, 0, 0);
int64_t t_38 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v3->len, 0)) tn_panic(1, 80195092857, t_38, v3->len);
int32_t t_39 = ((int32_t *)v3->p)[t_38];
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v13, t_39, &t_40), 0)) tn_panic(217, 80195092857, 0, 0);
S_outline_Step t_41 = f_curve_outline(v12, v13, (t_37 >> (1 & 31)), (t_40 >> (1 & 31)));
t_28 = t_41;
break;
}
}
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Step), ks);
((S_outline_Step *)v0->p)[v0->len++] = t_28;
} else {
if (v14) {
int64_t t_42 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092857, t_42, v2->len);
int32_t t_43 = ((int32_t *)v2->p)[t_42];
int64_t t_44 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v3->len, 0)) tn_panic(1, 80195092857, t_44, v3->len);
int32_t t_45 = ((int32_t *)v3->p)[t_44];
S_outline_Step t_46 = f_line_outline(t_43, t_45);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Step), ks);
((S_outline_Step *)v0->p)[v0->len++] = t_46;
}
}
v11 = (!v14);
int64_t t_47 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092859, t_47, v2->len);
int32_t t_48 = ((int32_t *)v2->p)[t_47];
v12 = t_48;
int64_t t_49 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v3->len, 0)) tn_panic(1, 80195092860, t_49, v3->len);
int32_t t_50 = ((int32_t *)v3->p)[t_49];
v13 = t_50;
v8 = (v8 + 1);
}


if (v9) {
if (v11) {
int64_t t_51 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092864, t_51, v2->len);
int32_t t_52 = ((int32_t *)v2->p)[t_51];
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v12, t_52, &t_53), 0)) tn_panic(217, 80195092864, 0, 0);
int64_t t_54 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v3->len, 0)) tn_panic(1, 80195092864, t_54, v3->len);
int32_t t_55 = ((int32_t *)v3->p)[t_54];
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v13, t_55, &t_56), 0)) tn_panic(217, 80195092864, 0, 0);
S_outline_Step t_57 = f_curve_outline(v12, v13, (t_53 >> (1 & 31)), (t_56 >> (1 & 31)));
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Step), ks);
((S_outline_Step *)v0->p)[v0->len++] = t_57;
}
int64_t t_58 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092865, t_58, v2->len);
int32_t t_59 = ((int32_t *)v2->p)[t_58];
int64_t t_60 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v3->len, 0)) tn_panic(1, 80195092865, t_60, v3->len);
int32_t t_61 = ((int32_t *)v3->p)[t_60];
S_outline_Step t_62 = f_curve_outline(t_59, t_61, v6, v7);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Step), ks);
((S_outline_Step *)v0->p)[v0->len++] = t_62;
} else {
S_outline_Step t_63;
uint8_t t_64 = v11;
switch (t_64) {
case INT64_C(1):
{
S_outline_Step t_65 = f_curve_outline(v12, v13, v6, v7);
t_63 = t_65;
break;
}
default: {
S_outline_Step t_66 = f_line_outline(v6, v7);
t_63 = t_66;
break;
}
}
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Step), ks);
((S_outline_Step *)v0->p)[v0->len++] = t_63;
}
}
static tn_arr * f__joined_glyphs(S_glyphs_Font * v0, int32_t v1, tn_arr * v2, int32_t v3) {
tn_arr * v4;
tn_arr * v5;
int32_t v6;
uint8_t v7;
int32_t v8;
int32_t v9;
uint8_t v10;
int32_t v11;
int32_t v12;
float v13;
float v14;
float v15;
float v16;
uint8_t v17;
float v18;
float v19;
int32_t v20;
int32_t v21;
void * v22;
int32_t v23;
int32_t v24;
void * v25;
S_outline_Step v26;
uint8_t v27;
tn_arr * t_1 = v0->f0;
v4 = t_1;
tn_arr * t_2 = tn_arr_new(0, sizeof(S_outline_Step), 80195092872);
v5 = t_2;
v6 = v1;
v7 = (v3 < 8);
for (;;) {
uint8_t t_3 = v7;
if (t_3) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092875, t_4, v2->len);
int32_t t_5 = ((int32_t *)v2->p)[t_4];
t_3 = (t_5 > 0);
}
if (!t_3) break;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 80195092876, t_6, v2->len);
int32_t t_7 = ((int32_t *)v2->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 80195092876, 0, 0);
((int32_t *)v2->p)[t_6] = t_8;
int32_t t_9 = f_word_cff(v4, v6);
v8 = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_10), 0)) tn_panic(217, 80195092878, 0, 0);
int32_t t_11 = f_word_cff(v4, t_10);
v9 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v6, 4, &t_12), 0)) tn_panic(217, 80195092879, 0, 0);
v6 = t_12;
v10 = ((v8 & 1) != 0);
int32_t t_13;
uint8_t t_14 = v10;
switch (t_14) {
case INT64_C(1):
{
int32_t t_15 = f_short_cff(v4, v6);
t_13 = t_15;
break;
}
default: {
int32_t t_16 = f_byte_cff(v4, v6);
int32_t t_17 = f__signed_glyphs(t_16);
t_13 = t_17;
break;
}
}
v11 = t_13;
int32_t t_18;
uint8_t t_19 = v10;
switch (t_19) {
case INT64_C(1):
{
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_20), 0)) tn_panic(217, 80195092882, 0, 0);
int32_t t_21 = f_short_cff(v4, t_20);
t_18 = t_21;
break;
}
default: {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_22), 0)) tn_panic(217, 80195092882, 0, 0);
int32_t t_23 = f_byte_cff(v4, t_22);
int32_t t_24 = f__signed_glyphs(t_23);
t_18 = t_24;
break;
}
}
v12 = t_18;
int32_t t_25;
uint8_t t_26 = v10;
switch (t_26) {
case INT64_C(1):
{
t_25 = 4;
break;
}
default: {
t_25 = 2;
break;
}
}
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v6, t_25, &t_27), 0)) tn_panic(217, 80195092883, 0, 0);
v6 = t_27;
if (((v8 & 2) == 0)) {
v11 = 0;
v12 = 0;
}
v13 = (1.0f);
v14 = (0.0f);
v15 = (0.0f);
v16 = (1.0f);
if (((v8 & 8) != 0)) {
float t_28 = f__part_glyphs(v4, v6);
v13 = t_28;
v16 = v13;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_29), 0)) tn_panic(217, 80195092895, 0, 0);
v6 = t_29;
} else {
if (((v8 & 64) != 0)) {
float t_30 = f__part_glyphs(v4, v6);
v13 = t_30;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_31), 0)) tn_panic(217, 80195092898, 0, 0);
float t_32 = f__part_glyphs(v4, t_31);
v16 = t_32;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v6, 4, &t_33), 0)) tn_panic(217, 80195092899, 0, 0);
v6 = t_33;
} else {
if (((v8 & 128) != 0)) {
float t_34 = f__part_glyphs(v4, v6);
v13 = t_34;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_35), 0)) tn_panic(217, 80195092902, 0, 0);
float t_36 = f__part_glyphs(v4, t_35);
v14 = t_36;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v6, 4, &t_37), 0)) tn_panic(217, 80195092903, 0, 0);
float t_38 = f__part_glyphs(v4, t_37);
v15 = t_38;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v6, 6, &t_39), 0)) tn_panic(217, 80195092904, 0, 0);
float t_40 = f__part_glyphs(v4, t_39);
v16 = t_40;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v6, 8, &t_41), 0)) tn_panic(217, 80195092905, 0, 0);
v6 = t_41;
}
}
}
v17 = ((v8 & 2048) != 0);
float t_42;
uint8_t t_43 = v17;
switch (t_43) {
case INT64_C(1):
{
float t_44 = sqrtf(((v13 * v13) + (v15 * v15)));
t_42 = (((float)v11) * t_44);
break;
}
default: {
t_42 = ((float)v11);
break;
}
}
v18 = t_42;
float t_45;
uint8_t t_46 = v17;
switch (t_46) {
case INT64_C(1):
{
float t_47 = sqrtf(((v14 * v14) + (v16 * v16)));
t_45 = (((float)v12) * t_47);
break;
}
default: {
t_45 = ((float)v12);
break;
}
}
v19 = t_45;
void * t_48 = tn_alloc(20);
*(void **)t_48 = (void *)f__joined_lambda_glyphs;
*(float *)((char *)t_48 + 8) = v13;
*(float *)((char *)t_48 + 12) = v15;
*(float *)((char *)t_48 + 16) = v18;
v22 = t_48;
void * t_49 = tn_alloc(20);
*(void **)t_49 = (void *)f__joined_lambda_glyphs_n;
*(float *)((char *)t_49 + 8) = v14;
*(float *)((char *)t_49 + 12) = v16;
*(float *)((char *)t_49 + 16) = v19;
v25 = t_49;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_50), 0)) tn_panic(217, 80195092912, 0, 0);
tn_arr * t_51 = f__outline(v0, v9, v2, t_50);
tn_arr * t_52 = t_51;
for (int64_t it_52 = 0; it_52 < t_52->len; it_52++) {
v26 = ((S_outline_Step *)t_52->p)[it_52];
uint8_t t_53 = v26.f0;
v27 = (t_53 == 2);
uint8_t t_54 = v26.f0;
int32_t t_55 = v26.f1;
int32_t t_56 = v26.f2;
int32_t t_57 = ((int32_t (*)(void *, int32_t, int32_t))*(void **)v22)(v22, t_55, t_56);
int32_t t_58 = v26.f1;
int32_t t_59 = v26.f2;
int32_t t_60 = ((int32_t (*)(void *, int32_t, int32_t))*(void **)v25)(v25, t_58, t_59);
int32_t t_61;
uint8_t t_62 = v27;
switch (t_62) {
case INT64_C(1):
{
int32_t t_63 = v26.f3;
int32_t t_64 = v26.f4;
int32_t t_65 = ((int32_t (*)(void *, int32_t, int32_t))*(void **)v22)(v22, t_63, t_64);
t_61 = t_65;
break;
}
default: {
t_61 = 0;
break;
}
}
int32_t t_66;
uint8_t t_67 = v27;
switch (t_67) {
case INT64_C(1):
{
int32_t t_68 = v26.f3;
int32_t t_69 = v26.f4;
int32_t t_70 = ((int32_t (*)(void *, int32_t, int32_t))*(void **)v25)(v25, t_68, t_69);
t_66 = t_70;
break;
}
default: {
t_66 = 0;
break;
}
}
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_outline_Step));
((S_outline_Step *)v5->p)[v5->len++] = ((S_outline_Step){ .f0 = t_54, .f1 = t_57, .f2 = t_60, .f3 = t_61, .f4 = t_66, .f5 = 0, .f6 = 0 });
}


v7 = ((v8 & 32) != 0);
}


return v5;
}
static inline int32_t f__signed_glyphs(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 >= 128);
switch (t_2) {
case INT64_C(1):
{
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v0, 256, &t_3), 0)) tn_panic(217, 80195092922, 0, 0);
t_1 = t_3;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline float f__part_glyphs(tn_arr * v0, int32_t v1) {
int32_t t_1 = f_short_cff(v0, v1);
return (((float)t_1) / (16384.0f));
}
static S_glyphs_Picture * f_draw_glyphs(S_glyphs_Font * v0, int32_t v1, float v2) {
S_outline_Box v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
E_373d748e t_1 = f_box_glyphs(v0, v1);
E_373d748e t_2 = t_1;
switch (t_2.tag) {
case INT64_C(0):
{
v3 = t_2.v0_0;
int32_t t_3 = v3.f0;
float t_4 = floorf((((float)t_3) * v2));
int32_t t_5 = tn_f2i32(t_4);
v4 = t_5;
int32_t t_6 = v3.f3;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(0, t_6, &t_7), 0)) tn_panic(217, 80195092933, 0, 0);
float t_8 = floorf((((float)t_7) * v2));
int32_t t_9 = tn_f2i32(t_8);
v5 = t_9;
int32_t t_10 = v3.f2;
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(0, t_10, &t_11), 0)) tn_panic(217, 80195092934, 0, 0);
float t_12 = floorf((((float)t_11) * v2));
int32_t t_13 = tn_f2i32(t_12);
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(0, t_13, &t_14), 0)) tn_panic(217, 80195092934, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(t_14, v4, &t_15), 0)) tn_panic(217, 80195092934, 0, 0);
v6 = t_15;
int32_t t_16 = v3.f1;
float t_17 = floorf((((float)t_16) * v2));
int32_t t_18 = tn_f2i32(t_17);
int32_t t_19; if (__builtin_expect(__builtin_sub_overflow(0, t_18, &t_19), 0)) tn_panic(217, 80195092935, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(t_19, v5, &t_20), 0)) tn_panic(217, 80195092935, 0, 0);
v7 = t_20;
uint8_t t_21 = (v6 > 0);
if (t_21) {
t_21 = (v7 > 0);
}
uint8_t t_22 = t_21;
if (t_22) {
t_22 = (v6 <= 16384);
}
uint8_t t_23 = t_22;
if (t_23) {
t_23 = (v7 <= 16384);
}
if (t_23) {
tn_arr * t_24 = f_outline_of_glyphs(v0, v1);
tn_arr * t_25 = f_fill_raster(t_24, v2, v4, v5, v6, v7);
S_glyphs_Picture * t_26 = tn_alloc(sizeof(S_glyphs_Picture));
t_26->f0 = v4;
t_26->f1 = v5;
t_26->f2 = v6;
t_26->f3 = v7;
t_26->f4 = t_25;
return t_26;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
tn_arr * t_27 = tn_del_arr_new(0, 0, 1, 5151, 80195092938);
S_glyphs_Picture * t_28 = tn_alloc(sizeof(S_glyphs_Picture));
t_28->f0 = 0;
t_28->f1 = 0;
t_28->f2 = 0;
t_28->f3 = 0;
t_28->f4 = t_27;
return t_28;
}
static tn_arr * f_decode_text_direction(tn_arr * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
uint8_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5156, 93314875429);
v1 = t_1;
int32_t t_2 = v0->len;
v2 = t_2;
v3 = 0;
for (;;) {
if (!(v3 < v2)) break;
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 93314875433, t_3, v0->len);
int32_t t_4 = ((tn_u8 *)v0->p)[t_3];
v4 = t_4;
if ((v4 < 128)) {
tn_del_alive(v1, 0, 93314875435);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = v4;
v3 = (v3 + 1);
continue;
}
int32_t t_5;
uint8_t t_6 = ((v4 >> (5 & 31)) == 6);
switch (t_6) {
case INT64_C(1):
{
t_5 = 1;
break;
}
default: {
int32_t t_7;
uint8_t t_8 = ((v4 >> (4 & 31)) == 14);
switch (t_8) {
case INT64_C(1):
{
t_7 = 2;
break;
}
default: {
int32_t t_9;
uint8_t t_10 = ((v4 >> (3 & 31)) == 30);
switch (t_10) {
case INT64_C(1):
{
t_9 = 3;
break;
}
default: {
t_9 = (-1);
break;
}
}
t_7 = t_9;
break;
}
}
t_5 = t_7;
break;
}
}
v5 = t_5;
uint8_t t_11 = (v5 > 0);
if (t_11) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v3, v5, &t_12), 0)) tn_panic(217, 93314875440, 0, 0);
t_11 = (t_12 < v2);
}
v6 = t_11;
int32_t t_13 = 0 > v5 ? 0 : v5;
v7 = (v4 & (63 >> (t_13 & 31)));
v8 = 1;
int64_t l_14 = v0->len; void *d_14 = (void *)v0->p;
for (;;) {
uint8_t t_15 = v6;
if (t_15) {
t_15 = (v8 <= v5);
}
if (!t_15) break;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v3, v8, &t_16), 0)) tn_panic(217, 93314875444, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_14, 0)) tn_panic(1, 93314875444, t_17, l_14);
int32_t t_18 = ((tn_u8 *)d_14)[t_17];
v9 = t_18;
v6 = ((v9 & 192) == 128);
v7 = (((int32_t)((uint32_t)v7 << (6 & 31))) | (v9 & 63));
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_19), 0)) tn_panic(217, 93314875447, 0, 0);
v8 = t_19;
}


int32_t t_20;
uint8_t t_21 = v6;
switch (t_21) {
case INT64_C(1):
{
t_20 = v7;
break;
}
default: {
t_20 = 65533;
break;
}
}
tn_del_alive(v1, 0, 93314875449);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = t_20;
int32_t t_22;
uint8_t t_23 = v6;
switch (t_23) {
case INT64_C(1):
{
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_24), 0)) tn_panic(217, 93314875450, 0, 0);
t_22 = t_24;
break;
}
default: {
t_22 = 1;
break;
}
}
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v3, t_22, &t_25), 0)) tn_panic(217, 93314875450, 0, 0);
v3 = t_25;
}


return v1;
}
static tn_arr * f_encode_text_direction(tn_arr * v0) {
tn_arr * v1;
int32_t v2;
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 5151, 93314875456);
v1 = t_1;
tn_arr * t_2 = v0;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) {
v2 = ((int32_t *)t_2->p)[it_2];
uint8_t t_3 = (v2 >= 0);
if (t_3) {
t_3 = (v2 < 128);
}
if (t_3) {
tn_del_alive(v1, 0, 93314875459);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = v2;
} else {
uint8_t t_4 = (v2 >= 0);
if (t_4) {
t_4 = (v2 < 2048);
}
if (t_4) {
tn_del_alive(v1, 0, 93314875461);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = (192 | (v2 >> (6 & 31)));
tn_del_alive(v1, 0, 93314875462);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = (128 | (v2 & 63));
} else {
uint8_t t_5 = (v2 >= 0);
if (t_5) {
t_5 = (v2 < 65536);
}
if (t_5) {
tn_del_alive(v1, 0, 93314875464);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = (224 | (v2 >> (12 & 31)));
tn_del_alive(v1, 0, 93314875465);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = (128 | ((v2 >> (6 & 31)) & 63));
tn_del_alive(v1, 0, 93314875466);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = (128 | (v2 & 63));
} else {
tn_del_alive(v1, 0, 93314875468);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = ((240 | (v2 >> (18 & 31))) & 255);
tn_del_alive(v1, 0, 93314875469);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = (128 | ((v2 >> (12 & 31)) & 63));
tn_del_alive(v1, 0, 93314875470);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = (128 | ((v2 >> (6 & 31)) & 63));
tn_del_alive(v1, 0, 93314875471);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = (128 | (v2 & 63));
}
}
}
}


return v1;
}
static inline uint8_t f__in_text_direction(int32_t v0, int32_t v1, int32_t v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static inline uint8_t f_is_rtl(int32_t v0) {
uint8_t t_1 = f__in_text_direction(v0, 1424, 2303);
uint8_t t_2 = t_1;
if (!t_2) {
uint8_t t_3 = f__in_text_direction(v0, 64285, 65023);
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f__in_text_direction(v0, 65136, 65278);
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = f__in_text_direction(v0, 67584, 69631);
t_6 = t_7;
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = f__in_text_direction(v0, 124928, 126975);
t_8 = t_9;
}
return t_8;
}
static inline uint8_t f_has_rtl(tn_arr * v0) {
int32_t v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = f_decode_text_direction(v0);
tn_arr *x_3 = t_2;
int64_t n_3 = x_3->len;
int32_t *p_3 = x_3->p;
uint8_t t_3 = 0;
struct c_mesh_reduce_111 c_mesh_reduce_111 = { p_3, 0 };
if (tn_par(w_mesh_reduce_110, &c_mesh_reduce_111, sizeof c_mesh_reduce_111, n_3, 663, 1)) {
t_3 = tn_par_any();
} else {
for (int64_t i_3 = 0; i_3 < n_3; i_3++) {
v1 = p_3[i_3];
uint8_t t_4 = f_is_rtl(v1);
uint8_t t_5 = t_4;
if (t_5) {
int32_t t_6 = f__class_text_direction(v1);
t_5 = (t_6 == 1);
}
if (t_5) { t_3 = 1; break; }
}
}
uint8_t t_7 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_7;
}
static inline uint8_t f__is_mark_text_direction(int32_t v0) {
if ((v0 < 768)) {
return 0;
}
if ((v0 < 1424)) {
return (v0 <= 879);
}
if ((v0 < 1792)) {
uint8_t t_1 = (v0 <= 1469);
if (t_1) {
t_1 = (v0 != 1424);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 == 1471);
}
uint8_t t_3 = t_2;
if (!t_3) {
uint8_t t_4 = f__in_text_direction(v0, 1473, 1474);
t_3 = t_4;
}
uint8_t t_5 = t_3;
if (!t_5) {
uint8_t t_6 = f__in_text_direction(v0, 1476, 1477);
t_5 = t_6;
}
uint8_t t_7 = t_5;
if (!t_7) {
t_7 = (v0 == 1479);
}
uint8_t t_8 = t_7;
if (!t_8) {
uint8_t t_9 = f__in_text_direction(v0, 1552, 1562);
t_8 = t_9;
}
uint8_t t_10 = t_8;
if (!t_10) {
uint8_t t_11 = f__in_text_direction(v0, 1611, 1631);
t_10 = t_11;
}
uint8_t t_12 = t_10;
if (!t_12) {
t_12 = (v0 == 1648);
}
uint8_t t_13 = t_12;
if (!t_13) {
uint8_t t_14 = f__in_text_direction(v0, 1750, 1756);
t_13 = t_14;
}
uint8_t t_15 = t_13;
if (!t_15) {
uint8_t t_16 = f__in_text_direction(v0, 1759, 1764);
t_15 = t_16;
}
uint8_t t_17 = t_15;
if (!t_17) {
uint8_t t_18 = f__in_text_direction(v0, 1767, 1768);
t_17 = t_18;
}
uint8_t t_19 = t_17;
if (!t_19) {
uint8_t t_20 = f__in_text_direction(v0, 1770, 1773);
t_19 = t_20;
}
return t_19;
}
uint8_t t_21 = f__in_text_direction(v0, 8400, 8447);
uint8_t t_22 = t_21;
if (!t_22) {
uint8_t t_23 = f__in_text_direction(v0, 65056, 65071);
t_22 = t_23;
}
return t_22;
}
static inline int32_t f__joins_text_direction(int32_t v0) {
uint8_t t_1 = f__in_text_direction(v0, 1569, 1740);
if ((!t_1)) {
return 0;
}
int32_t t_2;
int32_t t_3 = v0;
switch (t_3) {
case INT64_C(1569):
{
t_2 = 1;
break;
}
case INT64_C(1600):
{
t_2 = 4;
break;
}
case INT64_C(1570):
case INT64_C(1571):
case INT64_C(1572):
case INT64_C(1573):
case INT64_C(1575):
case INT64_C(1577):
case INT64_C(1583):
case INT64_C(1584):
case INT64_C(1585):
case INT64_C(1586):
case INT64_C(1608):
case INT64_C(1609):
case INT64_C(1688):
{
t_2 = 2;
break;
}
case INT64_C(1662):
case INT64_C(1670):
case INT64_C(1705):
case INT64_C(1711):
case INT64_C(1740):
{
t_2 = 3;
break;
}
default: {
int32_t t_4;
uint8_t t_5 = (v0 == 1574);
if (!t_5) {
t_5 = (v0 == 1576);
}
uint8_t t_6 = t_5;
if (!t_6) {
uint8_t t_7 = f__in_text_direction(v0, 1578, 1582);
t_6 = t_7;
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = f__in_text_direction(v0, 1587, 1594);
t_8 = t_9;
}
uint8_t t_10 = t_8;
if (!t_10) {
uint8_t t_11 = f__in_text_direction(v0, 1601, 1607);
t_10 = t_11;
}
uint8_t t_12 = t_10;
if (!t_12) {
t_12 = (v0 == 1610);
}
uint8_t t_13 = t_12;
switch (t_13) {
case INT64_C(1):
{
t_4 = 3;
break;
}
default: {
t_4 = 0;
break;
}
}
t_2 = t_4;
break;
}
}
return t_2;
}
static inline int32_t f__alone_text_direction(int32_t v0) {
int32_t t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(1569):
{
t_1 = 65152;
break;
}
case INT64_C(1570):
{
t_1 = 65153;
break;
}
case INT64_C(1571):
{
t_1 = 65155;
break;
}
case INT64_C(1572):
{
t_1 = 65157;
break;
}
case INT64_C(1573):
{
t_1 = 65159;
break;
}
case INT64_C(1574):
{
t_1 = 65161;
break;
}
case INT64_C(1575):
{
t_1 = 65165;
break;
}
case INT64_C(1576):
{
t_1 = 65167;
break;
}
case INT64_C(1577):
{
t_1 = 65171;
break;
}
case INT64_C(1583):
{
t_1 = 65193;
break;
}
case INT64_C(1584):
{
t_1 = 65195;
break;
}
case INT64_C(1585):
{
t_1 = 65197;
break;
}
case INT64_C(1586):
{
t_1 = 65199;
break;
}
case INT64_C(1608):
{
t_1 = 65261;
break;
}
case INT64_C(1609):
{
t_1 = 65263;
break;
}
case INT64_C(1610):
{
t_1 = 65265;
break;
}
case INT64_C(1662):
{
t_1 = 64342;
break;
}
case INT64_C(1670):
{
t_1 = 64378;
break;
}
case INT64_C(1688):
{
t_1 = 64394;
break;
}
case INT64_C(1705):
{
t_1 = 64398;
break;
}
case INT64_C(1711):
{
t_1 = 64402;
break;
}
case INT64_C(1740):
{
t_1 = 64508;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = (v0 <= 1582);
switch (t_4) {
case INT64_C(1):
{
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v0, 1578, &t_5), 0)) tn_panic(217, 93314875536, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(t_5, 4, &t_6), 0)) tn_panic(217, 93314875536, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(65173, t_6, &t_7), 0)) tn_panic(217, 93314875536, 0, 0);
t_3 = t_7;
break;
}
default: {
int32_t t_8;
uint8_t t_9 = (v0 <= 1594);
switch (t_9) {
case INT64_C(1):
{
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(v0, 1587, &t_10), 0)) tn_panic(217, 93314875536, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(t_10, 4, &t_11), 0)) tn_panic(217, 93314875536, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(65201, t_11, &t_12), 0)) tn_panic(217, 93314875536, 0, 0);
t_8 = t_12;
break;
}
default: {
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(v0, 1601, &t_13), 0)) tn_panic(217, 93314875536, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(t_13, 4, &t_14), 0)) tn_panic(217, 93314875536, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(65233, t_14, &t_15), 0)) tn_panic(217, 93314875536, 0, 0);
t_8 = t_15;
break;
}
}
t_3 = t_8;
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static inline int32_t f__lam_with(int32_t v0) {
int32_t t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(1570):
{
t_1 = 65269;
break;
}
case INT64_C(1571):
{
t_1 = 65271;
break;
}
case INT64_C(1573):
{
t_1 = 65273;
break;
}
case INT64_C(1575):
{
t_1 = 65275;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static tn_arr * f_shape_text_direction(tn_arr * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
uint8_t v9;
int32_t v10;
uint8_t v11;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5156, 93314875552);
v1 = t_1;
int32_t t_2 = v0->len;
v2 = t_2;
v3 = 0;
v4 = 0;
for (;;) {
if (!(v4 < v2)) break;
int64_t t_3 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 93314875557, t_3, v0->len);
int32_t t_4 = ((int32_t *)v0->p)[t_3];
v5 = t_4;
int32_t t_5 = f__joins_text_direction(v5);
v6 = t_5;
if ((v6 == 0)) {
tn_del_alive(v1, 0, 93314875560);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = v5;
uint8_t t_6 = f__is_mark_text_direction(v5);
if ((!t_6)) {
v3 = 0;
}
v4 = (v4 + 1);
continue;
}
v7 = (v4 + 1);
for (;;) {
uint8_t t_7 = (v7 < v2);
if (t_7) {
int64_t t_8 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 93314875566, t_8, v0->len);
int32_t t_9 = ((int32_t *)v0->p)[t_8];
uint8_t t_10 = f__is_mark_text_direction(t_9);
t_7 = t_10;
}
if (!t_7) break;
v7 = (v7 + 1);
}


int32_t t_11;
uint8_t t_12 = (v7 < v2);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 93314875567, t_13, v0->len);
int32_t t_14 = ((int32_t *)v0->p)[t_13];
int32_t t_15 = f__joins_text_direction(t_14);
t_11 = t_15;
break;
}
default: {
t_11 = 0;
break;
}
}
v8 = t_11;
uint8_t t_16 = (v3 >= 3);
if (t_16) {
t_16 = (v6 >= 2);
}
v9 = t_16;
int32_t t_17;
uint8_t t_18 = (v5 == 1604);
if (t_18) {
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_19), 0)) tn_panic(217, 93314875569, 0, 0);
t_18 = (v7 == t_19);
}
uint8_t t_20 = t_18;
if (t_20) {
t_20 = (v7 < v2);
}
uint8_t t_21 = t_20;
switch (t_21) {
case INT64_C(1):
{
int64_t t_22 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 93314875569, t_22, v0->len);
int32_t t_23 = ((int32_t *)v0->p)[t_22];
int32_t t_24 = f__lam_with(t_23);
t_17 = t_24;
break;
}
default: {
t_17 = 0;
break;
}
}
v10 = t_17;
if ((v10 != 0)) {
int32_t t_25;
uint8_t t_26 = v9;
switch (t_26) {
case INT64_C(1):
{
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_27), 0)) tn_panic(217, 93314875571, 0, 0);
t_25 = t_27;
break;
}
default: {
t_25 = v10;
break;
}
}
tn_del_alive(v1, 0, 93314875571);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = t_25;
v3 = v8;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_28), 0)) tn_panic(217, 93314875573, 0, 0);
v4 = t_28;
continue;
}
uint8_t t_29 = (v6 >= 3);
if (t_29) {
t_29 = (v8 >= 2);
}
v11 = t_29;
int32_t t_30;
uint8_t t_31 = (v6 == 4);
switch (t_31) {
case INT64_C(1):
{
t_30 = v5;
break;
}
default: {
int32_t t_32 = f__alone_text_direction(v5);
int32_t t_33;
uint8_t t_34 = v9;
switch (t_34) {
case INT64_C(1):
{
t_33 = 1;
break;
}
default: {
t_33 = 0;
break;
}
}
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_32, t_33, &t_35), 0)) tn_panic(217, 93314875577, 0, 0);
int32_t t_36;
uint8_t t_37 = v11;
switch (t_37) {
case INT64_C(1):
{
t_36 = 2;
break;
}
default: {
t_36 = 0;
break;
}
}
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_35, t_36, &t_38), 0)) tn_panic(217, 93314875577, 0, 0);
t_30 = t_38;
break;
}
}
tn_del_alive(v1, 0, 93314875577);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = t_30;
v3 = v6;
v4 = (v4 + 1);
}


return v1;
}
static inline int32_t f__class_text_direction(int32_t v0) {
uint8_t t_1 = f__in_text_direction(v0, 48, 57);
if (t_1) {
return 2;
}
uint8_t t_2 = f__in_text_direction(v0, 97, 122);
uint8_t t_3 = t_2;
if (!t_3) {
uint8_t t_4 = f__in_text_direction(v0, 65, 90);
t_3 = t_4;
}
if (t_3) {
return 0;
}
uint8_t t_5 = f__in_text_direction(v0, 1632, 1641);
uint8_t t_6 = t_5;
if (!t_6) {
uint8_t t_7 = f__in_text_direction(v0, 1776, 1785);
t_6 = t_7;
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = f__in_text_direction(v0, 65296, 65305);
t_8 = t_9;
}
if (t_8) {
return 2;
}
uint8_t t_10 = (v0 == 32);
if (!t_10) {
t_10 = (v0 == 9);
}
uint8_t t_11 = t_10;
if (!t_11) {
t_11 = (v0 == 160);
}
uint8_t t_12 = t_11;
if (!t_12) {
uint8_t t_13 = f__in_text_direction(v0, 8192, 8202);
t_12 = t_13;
}
uint8_t t_14 = t_12;
if (!t_14) {
t_14 = (v0 == 12288);
}
uint8_t t_15 = t_14;
if (!t_15) {
t_15 = (v0 == 5760);
}
if (t_15) {
return 5;
}
if ((v0 == 8206)) {
return 0;
}
uint8_t t_16 = (v0 == 8207);
if (!t_16) {
t_16 = (v0 == 1564);
}
if (t_16) {
return 1;
}
uint8_t t_17 = f__in_text_direction(v0, 8234, 8238);
uint8_t t_18 = t_17;
if (!t_18) {
uint8_t t_19 = f__in_text_direction(v0, 8294, 8297);
t_18 = t_19;
}
uint8_t t_20 = t_18;
if (!t_20) {
uint8_t t_21 = f__in_text_direction(v0, 8203, 8205);
t_20 = t_21;
}
uint8_t t_22 = t_20;
if (!t_22) {
t_22 = (v0 == 65279);
}
uint8_t t_23 = t_22;
if (!t_23) {
uint8_t t_24 = f__in_text_direction(v0, 0, 31);
t_23 = t_24;
}
if (t_23) {
return 8;
}
uint8_t t_25 = f__is_mark_text_direction(v0);
if (t_25) {
return 7;
}
uint8_t t_26 = (v0 == 46);
if (!t_26) {
t_26 = (v0 == 44);
}
uint8_t t_27 = t_26;
if (!t_27) {
t_27 = (v0 == 58);
}
uint8_t t_28 = t_27;
if (!t_28) {
t_28 = (v0 == 47);
}
uint8_t t_29 = t_28;
if (!t_29) {
t_29 = (v0 == 1548);
}
uint8_t t_30 = t_29;
if (!t_30) {
t_30 = (v0 == 1643);
}
uint8_t t_31 = t_30;
if (!t_31) {
t_31 = (v0 == 1644);
}
if (t_31) {
return 3;
}
uint8_t t_32 = (v0 == 43);
if (!t_32) {
t_32 = (v0 == 45);
}
uint8_t t_33 = t_32;
if (!t_33) {
t_33 = (v0 == 37);
}
uint8_t t_34 = t_33;
if (!t_34) {
t_34 = (v0 == 35);
}
uint8_t t_35 = t_34;
if (!t_35) {
t_35 = (v0 == 36);
}
uint8_t t_36 = t_35;
if (!t_36) {
t_36 = (v0 == 176);
}
uint8_t t_37 = t_36;
if (!t_37) {
t_37 = (v0 == 8240);
}
uint8_t t_38 = t_37;
if (!t_38) {
t_38 = (v0 == 8722);
}
uint8_t t_39 = t_38;
if (!t_39) {
uint8_t t_40 = f__in_text_direction(v0, 8352, 8399);
t_39 = t_40;
}
uint8_t t_41 = t_39;
if (!t_41) {
t_41 = (v0 == 162);
}
uint8_t t_42 = t_41;
if (!t_42) {
t_42 = (v0 == 163);
}
uint8_t t_43 = t_42;
if (!t_43) {
t_43 = (v0 == 165);
}
uint8_t t_44 = t_43;
if (!t_44) {
t_44 = (v0 == 1642);
}
if (t_44) {
return 4;
}
uint8_t t_45 = f_is_rtl(v0);
if (t_45) {
return 1;
}
uint8_t t_46 = f__in_text_direction(v0, 0, 127);
if (t_46) {
return 6;
}
uint8_t t_47 = f__in_text_direction(v0, 161, 191);
uint8_t t_48 = t_47;
if (t_48) {
t_48 = (v0 != 170);
}
uint8_t t_49 = t_48;
if (t_49) {
t_49 = (v0 != 181);
}
uint8_t t_50 = t_49;
if (t_50) {
t_50 = (v0 != 186);
}
uint8_t t_51 = t_50;
if (!t_51) {
t_51 = (v0 == 215);
}
uint8_t t_52 = t_51;
if (!t_52) {
t_52 = (v0 == 247);
}
if (t_52) {
return 6;
}
uint8_t t_53 = f__in_text_direction(v0, 8208, 8233);
uint8_t t_54 = t_53;
if (!t_54) {
uint8_t t_55 = f__in_text_direction(v0, 8240, 8286);
t_54 = t_55;
}
uint8_t t_56 = t_54;
if (!t_56) {
uint8_t t_57 = f__in_text_direction(v0, 8448, 11263);
uint8_t t_58 = t_57;
if (t_58) {
uint8_t t_59 = f__in_text_direction(v0, 8544, 8584);
t_58 = (!t_59);
}
t_56 = t_58;
}
uint8_t t_60 = t_56;
if (!t_60) {
uint8_t t_61 = f__in_text_direction(v0, 12289, 12292);
t_60 = t_61;
}
uint8_t t_62 = t_60;
if (!t_62) {
uint8_t t_63 = f__in_text_direction(v0, 12296, 12320);
t_62 = t_63;
}
if (t_62) {
return 6;
}
uint8_t t_64 = f__in_text_direction(v0, 65072, 65103);
uint8_t t_65 = t_64;
if (!t_65) {
uint8_t t_66 = f__in_text_direction(v0, 65104, 65131);
t_65 = t_66;
}
uint8_t t_67 = t_65;
if (!t_67) {
uint8_t t_68 = f__in_text_direction(v0, 65281, 65295);
t_67 = t_68;
}
uint8_t t_69 = t_67;
if (!t_69) {
uint8_t t_70 = f__in_text_direction(v0, 65306, 65312);
t_69 = t_70;
}
uint8_t t_71 = t_69;
if (!t_71) {
uint8_t t_72 = f__in_text_direction(v0, 65339, 65344);
t_71 = t_72;
}
uint8_t t_73 = t_71;
if (!t_73) {
uint8_t t_74 = f__in_text_direction(v0, 65371, 65381);
t_73 = t_74;
}
uint8_t t_75 = t_73;
if (!t_75) {
uint8_t t_76 = f__in_text_direction(v0, 126976, 129791);
t_75 = t_76;
}
if (t_75) {
return 6;
}
return 0;
}
static inline int32_t f__mirrored_text_direction(int32_t v0) {
int32_t t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(40):
{
t_1 = 41;
break;
}
case INT64_C(41):
{
t_1 = 40;
break;
}
case INT64_C(91):
{
t_1 = 93;
break;
}
case INT64_C(93):
{
t_1 = 91;
break;
}
case INT64_C(123):
{
t_1 = 125;
break;
}
case INT64_C(125):
{
t_1 = 123;
break;
}
case INT64_C(60):
{
t_1 = 62;
break;
}
case INT64_C(62):
{
t_1 = 60;
break;
}
case INT64_C(171):
{
t_1 = 187;
break;
}
case INT64_C(187):
{
t_1 = 171;
break;
}
case INT64_C(8249):
{
t_1 = 8250;
break;
}
case INT64_C(8250):
{
t_1 = 8249;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline int32_t f_first_strong(tn_arr * v0) {
int32_t v1;
int32_t v2;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v1 = ((int32_t *)t_1->p)[it_1];
int32_t t_3 = f__class_text_direction(v1);
v2 = t_3;
if ((v2 == 0)) {
return 1;
}
if ((v2 == 1)) {
return 2;
}
}


return 1;
}
static inline uint8_t f__is_neutral(int32_t v0) {
uint8_t t_1 = (v0 == 5);
if (!t_1) {
t_1 = (v0 == 6);
}
return t_1;
}
static void f__turn_text_direction(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
v3 = v1;
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_1), 0)) tn_panic(217, 93314875637, 0, 0);
v4 = t_1;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
for (;;) {
if (!(v3 < v4)) break;
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)l_2, 0)) tn_panic(1, 93314875639, t_3, l_2);
int32_t t_4 = ((int32_t *)d_2)[t_3];
v5 = t_4;
int64_t t_5 = (int64_t)v3;
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 93314875640, t_6, l_2);
int32_t t_7 = ((int32_t *)d_2)[t_6];
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_2, 0)) tn_panic(1, 93314875640, t_5, l_2);
((int32_t *)d_2)[t_5] = t_7;
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_2, 0)) tn_panic(1, 93314875641, t_8, l_2);
((int32_t *)d_2)[t_8] = v5;
v3 = (v3 + 1);
v4 = (v4 - 1);
}


}
static tn_arr * f_visual(tn_arr * v0, int32_t v1) {
tn_arr * v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
uint8_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
uint8_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
tn_arr * v22;
int32_t v23;
int32_t v24;
int32_t v25;
int32_t v26;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5156, 93314875649);
v2 = t_1;
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 5156, 93314875650);
v3 = t_2;
tn_arr * t_3 = v0;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) {
v4 = ((int32_t *)t_3->p)[it_3];
int32_t t_4 = f__class_text_direction(v4);
v5 = t_4;
if ((v5 != 8)) {
tn_del_alive(v2, 0, 93314875654);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
((int32_t *)v2->p)[v2->len++] = v4;
tn_del_alive(v3, 0, 93314875655);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((int32_t *)v3->p)[v3->len++] = v5;
}
}


int32_t t_5 = v2->len;
v6 = t_5;
int32_t t_6;
uint8_t t_7 = (v1 == 0);
switch (t_7) {
case INT64_C(1):
{
int32_t t_8 = f_first_strong(v2);
t_6 = t_8;
break;
}
default: {
t_6 = v1;
break;
}
}
v7 = (t_6 == 2);
int32_t t_9;
uint8_t t_10 = v7;
switch (t_10) {
case INT64_C(1):
{
t_9 = 1;
break;
}
default: {
t_9 = 0;
break;
}
}
v8 = t_9;
int32_t t_11 = v6;
int64_t l_12 = v3->len; void *d_12 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_11, l_12), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_11; v9++) {
int32_t t_13 = ((int32_t *)d_12)[(int64_t)v9];
if ((t_13 == 7)) {
int64_t t_14 = (int64_t)v9;
int32_t t_15;
uint8_t t_16 = (v9 > 0);
switch (t_16) {
case INT64_C(1):
{
int64_t t_17 = ((int64_t)v9 - (int64_t)1);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_12, 0)) tn_panic(1, 93314875663, t_17, l_12);
int32_t t_18 = ((int32_t *)d_12)[t_17];
t_15 = t_18;
break;
}
default: {
t_15 = v8;
break;
}
}
((int32_t *)d_12)[t_14] = t_15;
}
}
} else {
for (v9 = 0; v9 < t_11; v9++) {
int64_t t_19 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_12, 0)) tn_panic(1, 93314875663, t_19, l_12);
int32_t t_20 = ((int32_t *)d_12)[t_19];
if ((t_20 == 7)) {
int64_t t_21 = (int64_t)v9;
int32_t t_22;
uint8_t t_23 = (v9 > 0);
switch (t_23) {
case INT64_C(1):
{
int64_t t_24 = ((int64_t)v9 - (int64_t)1);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_12, 0)) tn_panic(1, 93314875663, t_24, l_12);
int32_t t_25 = ((int32_t *)d_12)[t_24];
t_22 = t_25;
break;
}
default: {
t_22 = v8;
break;
}
}
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_12, 0)) tn_panic(1, 93314875663, t_21, l_12);
((int32_t *)d_12)[t_21] = t_22;
}
}

}

int32_t t_26 = (v6 - 1);
int64_t l_27 = v3->len; void *d_27 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, t_26, l_27), 1), 1, 1.0)) {
for (v10 = 1; v10 < t_26; v10++) {
int32_t t_28 = ((int32_t *)d_27)[(int64_t)v10];
uint8_t t_29 = (t_28 == 3);
if (t_29) {
int64_t t_30 = ((int64_t)v10 - (int64_t)1);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_27, 0)) tn_panic(1, 93314875667, t_30, l_27);
int32_t t_31 = ((int32_t *)d_27)[t_30];
t_29 = (t_31 == 2);
}
uint8_t t_32 = t_29;
if (t_32) {
int64_t t_33 = ((int64_t)v10 + (int64_t)1);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_27, 0)) tn_panic(1, 93314875667, t_33, l_27);
int32_t t_34 = ((int32_t *)d_27)[t_33];
t_32 = (t_34 == 2);
}
if (t_32) {
int64_t t_35 = (int64_t)v10;
((int32_t *)d_27)[t_35] = 2;
}
}
} else {
for (v10 = 1; v10 < t_26; v10++) {
int64_t t_36 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_27, 0)) tn_panic(1, 93314875667, t_36, l_27);
int32_t t_37 = ((int32_t *)d_27)[t_36];
uint8_t t_38 = (t_37 == 3);
if (t_38) {
int64_t t_39 = ((int64_t)v10 - (int64_t)1);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_27, 0)) tn_panic(1, 93314875667, t_39, l_27);
int32_t t_40 = ((int32_t *)d_27)[t_39];
t_38 = (t_40 == 2);
}
uint8_t t_41 = t_38;
if (t_41) {
int64_t t_42 = ((int64_t)v10 + (int64_t)1);
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_27, 0)) tn_panic(1, 93314875667, t_42, l_27);
int32_t t_43 = ((int32_t *)d_27)[t_42];
t_41 = (t_43 == 2);
}
if (t_41) {
int64_t t_44 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_27, 0)) tn_panic(1, 93314875667, t_44, l_27);
((int32_t *)d_27)[t_44] = 2;
}
}

}

v11 = 0;
int64_t l_45 = v3->len; void *d_45 = (void *)v3->p;
for (;;) {
if (!(v11 < v6)) break;
v12 = (v11 + 1);
int64_t t_46 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_45, 0)) tn_panic(1, 93314875673, t_46, l_45);
int32_t t_47 = ((int32_t *)d_45)[t_46];
if ((t_47 == 4)) {
for (;;) {
uint8_t t_48 = (v12 < v6);
if (t_48) {
int64_t t_49 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_45, 0)) tn_panic(1, 93314875674, t_49, l_45);
int32_t t_50 = ((int32_t *)d_45)[t_49];
t_48 = (t_50 == 4);
}
if (!t_48) break;
v12 = (v12 + 1);
}


uint8_t t_51 = (v11 > 0);
if (t_51) {
int32_t t_52; if (__builtin_expect(__builtin_sub_overflow(v11, 1, &t_52), 0)) tn_panic(217, 93314875675, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_45, 0)) tn_panic(1, 93314875675, t_53, l_45);
int32_t t_54 = ((int32_t *)d_45)[t_53];
t_51 = (t_54 == 2);
}
uint8_t t_55 = t_51;
if (!t_55) {
uint8_t t_56 = (v12 < v6);
if (t_56) {
int64_t t_57 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_45, 0)) tn_panic(1, 93314875675, t_57, l_45);
int32_t t_58 = ((int32_t *)d_45)[t_57];
t_56 = (t_58 == 2);
}
t_55 = t_56;
}
v13 = t_55;
int32_t t_59 = v12;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v11, t_59, l_45), 1), 1, 1.0)) {
for (v14 = v11; v14 < t_59; v14++) {
int64_t t_60 = (int64_t)v14;
int32_t t_61;
uint8_t t_62 = v13;
switch (t_62) {
case INT64_C(1):
{
t_61 = 2;
break;
}
default: {
t_61 = 6;
break;
}
}
((int32_t *)d_45)[t_60] = t_61;
}
} else {
for (v14 = v11; v14 < t_59; v14++) {
int64_t t_63 = (int64_t)v14;
int32_t t_64;
uint8_t t_65 = v13;
switch (t_65) {
case INT64_C(1):
{
t_64 = 2;
break;
}
default: {
t_64 = 6;
break;
}
}
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_45, 0)) tn_panic(1, 93314875676, t_63, l_45);
((int32_t *)d_45)[t_63] = t_64;
}

}

}
v11 = v12;
}


v15 = v8;
int32_t t_66 = v6;
int64_t l_67 = v3->len; void *d_67 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_66, l_67), 1), 1, 1.0)) {
for (v16 = 0; v16 < t_66; v16++) {
int32_t t_68 = ((int32_t *)d_67)[(int64_t)v16];
if ((t_68 == 3)) {
int64_t t_69 = (int64_t)v16;
((int32_t *)d_67)[t_69] = 6;
}
int32_t t_70 = ((int32_t *)d_67)[(int64_t)v16];
uint8_t t_71 = (t_70 == 0);
if (!t_71) {
int32_t t_72 = ((int32_t *)d_67)[(int64_t)v16];
t_71 = (t_72 == 1);
}
if (t_71) {
int32_t t_73 = ((int32_t *)d_67)[(int64_t)v16];
v15 = t_73;
} else {
int32_t t_74 = ((int32_t *)d_67)[(int64_t)v16];
uint8_t t_75 = (t_74 == 2);
if (t_75) {
t_75 = (v15 == 0);
}
if (t_75) {
int64_t t_76 = (int64_t)v16;
((int32_t *)d_67)[t_76] = 0;
}
}
}
} else {
for (v16 = 0; v16 < t_66; v16++) {
int64_t t_77 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_67, 0)) tn_panic(1, 93314875683, t_77, l_67);
int32_t t_78 = ((int32_t *)d_67)[t_77];
if ((t_78 == 3)) {
int64_t t_79 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_67, 0)) tn_panic(1, 93314875683, t_79, l_67);
((int32_t *)d_67)[t_79] = 6;
}
int64_t t_80 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_67, 0)) tn_panic(1, 93314875684, t_80, l_67);
int32_t t_81 = ((int32_t *)d_67)[t_80];
uint8_t t_82 = (t_81 == 0);
if (!t_82) {
int64_t t_83 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_67, 0)) tn_panic(1, 93314875684, t_83, l_67);
int32_t t_84 = ((int32_t *)d_67)[t_83];
t_82 = (t_84 == 1);
}
if (t_82) {
int64_t t_85 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_67, 0)) tn_panic(1, 93314875685, t_85, l_67);
int32_t t_86 = ((int32_t *)d_67)[t_85];
v15 = t_86;
} else {
int64_t t_87 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_67, 0)) tn_panic(1, 93314875686, t_87, l_67);
int32_t t_88 = ((int32_t *)d_67)[t_87];
uint8_t t_89 = (t_88 == 2);
if (t_89) {
t_89 = (v15 == 0);
}
if (t_89) {
int64_t t_90 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_67, 0)) tn_panic(1, 93314875687, t_90, l_67);
((int32_t *)d_67)[t_90] = 0;
}
}
}

}

v11 = 0;
int64_t l_91 = v3->len; void *d_91 = (void *)v3->p;
for (;;) {
if (!(v11 < v6)) break;
v17 = (v11 + 1);
int64_t t_92 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_91, 0)) tn_panic(1, 93314875694, t_92, l_91);
int32_t t_93 = ((int32_t *)d_91)[t_92];
uint8_t t_94 = f__is_neutral(t_93);
if (t_94) {
for (;;) {
uint8_t t_95 = (v17 < v6);
if (t_95) {
int64_t t_96 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_91, 0)) tn_panic(1, 93314875695, t_96, l_91);
int32_t t_97 = ((int32_t *)d_91)[t_96];
uint8_t t_98 = f__is_neutral(t_97);
t_95 = t_98;
}
if (!t_95) break;
v17 = (v17 + 1);
}


int32_t t_99;
uint8_t t_100 = (v11 == 0);
switch (t_100) {
case INT64_C(1):
{
t_99 = v8;
break;
}
default: {
int32_t t_101;
int32_t t_102; if (__builtin_expect(__builtin_sub_overflow(v11, 1, &t_102), 0)) tn_panic(217, 93314875696, 0, 0);
int64_t t_103 = (int64_t)t_102;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_91, 0)) tn_panic(1, 93314875696, t_103, l_91);
int32_t t_104 = ((int32_t *)d_91)[t_103];
uint8_t t_105 = (t_104 == 0);
switch (t_105) {
case INT64_C(1):
{
t_101 = 0;
break;
}
default: {
t_101 = 1;
break;
}
}
t_99 = t_101;
break;
}
}
v18 = t_99;
int32_t t_106;
uint8_t t_107 = (v17 == v6);
switch (t_107) {
case INT64_C(1):
{
t_106 = v8;
break;
}
default: {
int32_t t_108;
int64_t t_109 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)l_91, 0)) tn_panic(1, 93314875697, t_109, l_91);
int32_t t_110 = ((int32_t *)d_91)[t_109];
uint8_t t_111 = (t_110 == 0);
switch (t_111) {
case INT64_C(1):
{
t_108 = 0;
break;
}
default: {
t_108 = 1;
break;
}
}
t_106 = t_108;
break;
}
}
v19 = t_106;
int32_t t_112 = v17;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v11, t_112, l_91), 1), 1, 1.0)) {
for (v20 = v11; v20 < t_112; v20++) {
int64_t t_113 = (int64_t)v20;
int32_t t_114;
uint8_t t_115 = (v18 == v19);
switch (t_115) {
case INT64_C(1):
{
t_114 = v18;
break;
}
default: {
t_114 = v8;
break;
}
}
((int32_t *)d_91)[t_113] = t_114;
}
} else {
for (v20 = v11; v20 < t_112; v20++) {
int64_t t_116 = (int64_t)v20;
int32_t t_117;
uint8_t t_118 = (v18 == v19);
switch (t_118) {
case INT64_C(1):
{
t_117 = v18;
break;
}
default: {
t_117 = v8;
break;
}
}
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)l_91, 0)) tn_panic(1, 93314875698, t_116, l_91);
((int32_t *)d_91)[t_116] = t_117;
}

}

}
v11 = v17;
}


int64_t l_119 = v2->len; void *d_119 = (void *)v2->p;
char *m_120 = tn_mark();
int64_t dr_121 = tn_del_in();
{
for (v26 = 0; v26 < 1; v26++) { tn_release(m_120); tn_del_round(dr_121);
tn_arr *x_122 = v3;
int64_t n_122 = x_122->len;
int32_t *p_122 = x_122->p;
tn_arr *t_122 = tn_arr_new(n_122, 4, 93314875702);
int32_t *o_122 = t_122->p;
struct c_mesh_reduce_112 c_mesh_reduce_112 = { p_122, o_122, v7 };
if (tn_par(w_mesh_reduce_111, &c_mesh_reduce_112, sizeof c_mesh_reduce_112, n_122, 11, 0)) {
} else {
for (int64_t i_122 = 0; i_122 < n_122; i_122++) {
v21 = p_122[i_122];
int32_t t_123;
uint8_t t_124 = (v21 == 1);
switch (t_124) {
case INT64_C(1):
{
t_123 = 1;
break;
}
default: {
int32_t t_125;
uint8_t t_126 = (v21 == 0);
if (t_126) {
t_126 = (!v7);
}
uint8_t t_127 = t_126;
switch (t_127) {
case INT64_C(1):
{
t_125 = 0;
break;
}
default: {
t_125 = 2;
break;
}
}
t_123 = t_125;
break;
}
}
o_122[i_122] = t_123;
}
}
v22 = t_122;
v11 = (v6 - 1);
int64_t l_128 = v22->len; void *d_128 = (void *)v22->p;
for (;;) {
uint8_t t_129 = (v11 >= 0);
if (t_129) {
int64_t t_130 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)l_119, 0)) tn_panic(1, 93314875705, t_130, l_119);
int32_t t_131 = ((int32_t *)d_119)[t_130];
int32_t t_132 = f__class_text_direction(t_131);
t_129 = (t_132 == 5);
}
if (!t_129) break;
int64_t t_133 = (int64_t)v11;
int32_t t_134;
uint8_t t_135 = v7;
switch (t_135) {
case INT64_C(1):
{
t_134 = 1;
break;
}
default: {
t_134 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)l_128, 0)) tn_panic(1, 93314875706, t_133, l_128);
((int32_t *)d_128)[t_133] = t_134;
v11 = (v11 - 1);
}


int32_t t_136 = v6;
int64_t l_137 = v22->len; void *d_137 = (void *)v22->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_136, l_137) && tn_fits(INT64_C(0), 0, t_136, l_119), 1), 1, 1.0)) {
for (v23 = 0; v23 < t_136; v23++) {
int32_t t_138 = ((int32_t *)d_137)[(int64_t)v23];
if ((t_138 == 1)) {
int64_t t_139 = (int64_t)v23;
int32_t t_140 = ((int32_t *)d_119)[(int64_t)v23];
int32_t t_141 = f__mirrored_text_direction(t_140);
((int32_t *)d_119)[t_139] = t_141;
}
}
} else {
for (v23 = 0; v23 < t_136; v23++) {
int64_t t_142 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)l_137, 0)) tn_panic(1, 93314875711, t_142, l_137);
int32_t t_143 = ((int32_t *)d_137)[t_142];
if ((t_143 == 1)) {
int64_t t_144 = (int64_t)v23;
int64_t t_145 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)l_119, 0)) tn_panic(1, 93314875711, t_145, l_119);
int32_t t_146 = ((int32_t *)d_119)[t_145];
int32_t t_147 = f__mirrored_text_direction(t_146);
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)l_119, 0)) tn_panic(1, 93314875711, t_144, l_119);
((int32_t *)d_119)[t_144] = t_147;
}
}

}

tn_arr * t_148 = tn_del_arr_new(0, 2, 4, 5156, 93314875714);
((int32_t *)t_148->p)[0] = 2;
((int32_t *)t_148->p)[1] = 1;
tn_arr * t_149 = t_148;
int32_t t_150 = t_149->len;
int64_t l_151 = v22->len; void *d_151 = (void *)v22->p;
for (int64_t it_149 = 0; it_149 < t_150; it_149++) {
v24 = ((int32_t *)t_149->p)[it_149];
v11 = 0;
for (;;) {
if (!(v11 < v6)) break;
v25 = (v11 + 1);
int64_t t_152 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)l_151, 0)) tn_panic(1, 93314875718, t_152, l_151);
int32_t t_153 = ((int32_t *)d_151)[t_152];
if ((t_153 >= v24)) {
for (;;) {
uint8_t t_154 = (v25 < v6);
if (t_154) {
int64_t t_155 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)l_151, 0)) tn_panic(1, 93314875719, t_155, l_151);
int32_t t_156 = ((int32_t *)d_151)[t_155];
t_154 = (t_156 >= v24);
}
if (!t_154) break;
v25 = (v25 + 1);
}


f__turn_text_direction(v2, v11, v25);
f__turn_text_direction(v22, v11, v25);
}
v11 = v25;
}


}


}
tn_release(m_120); tn_del_round(dr_121);
}
 tn_del_out(dr_121);
return v2;
}
static tn_arr * f_drawn_text_direction(tn_arr * v0, int32_t v1) {
tn_arr * t_1 = f_decode_text_direction(v0);
tn_arr * t_2 = f_shape_text_direction(t_1);
tn_arr * t_3 = f_visual(t_2, v1);
tn_arr * t_4 = f_encode_text_direction(t_3);
return t_4;
}
static inline float f_cosf_math(float v0) { return x_cosf(v0); }
static inline float f_acosf_math(float v0) { return x_acosf(v0); }
static inline float f_ceilf(float v0) { return x_ceilf(v0); }
static inline float f_roundf_math(float v0) { return x_roundf(v0); }
static inline S_outline_Step f_move_outline(int32_t v0, int32_t v1) {
return ((S_outline_Step){ .f0 = 0, .f1 = v0, .f2 = v1, .f3 = 0, .f4 = 0, .f5 = 0, .f6 = 0 });
}
static inline S_outline_Step f_line_outline(int32_t v0, int32_t v1) {
return ((S_outline_Step){ .f0 = 1, .f1 = v0, .f2 = v1, .f3 = 0, .f4 = 0, .f5 = 0, .f6 = 0 });
}
static inline S_outline_Step f_curve_outline(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
return ((S_outline_Step){ .f0 = 2, .f1 = v2, .f2 = v3, .f3 = v0, .f4 = v1, .f5 = 0, .f6 = 0 });
}
static E_373d748e f_box_outline(tn_arr * v0) {
S_outline_Box v1;
S_outline_Step v2;
int32_t t_1 = v0->len;
if ((t_1 == 0)) {
return ((E_373d748e){ .tag = 1 });
}
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 134905593890, t_2, v0->len);
int32_t t_3 = ((S_outline_Step *)v0->p)[t_2].f1;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 134905593890, t_4, v0->len);
int32_t t_5 = ((S_outline_Step *)v0->p)[t_4].f2;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 134905593890, t_6, v0->len);
int32_t t_7 = ((S_outline_Step *)v0->p)[t_6].f1;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 134905593890, t_8, v0->len);
int32_t t_9 = ((S_outline_Step *)v0->p)[t_8].f2;
v1 = ((S_outline_Box){ .f0 = t_3, .f1 = t_5, .f2 = t_7, .f3 = t_9 });
tn_arr * t_10 = v0;
int32_t t_11 = t_10->len;
for (int64_t it_10 = 0; it_10 < t_11; it_10++) {
v2 = ((S_outline_Step *)t_10->p)[it_10];
int32_t t_12 = v2.f1;
int32_t t_13 = v2.f2;
S_outline_Box t_14 = f__with_outline(v1, t_12, t_13);
v1 = t_14;
uint8_t t_15 = v2.f0;
uint8_t t_16 = (t_15 == 2);
if (!t_16) {
uint8_t t_17 = v2.f0;
t_16 = (t_17 == 3);
}
if (t_16) {
int32_t t_18 = v2.f3;
int32_t t_19 = v2.f4;
S_outline_Box t_20 = f__with_outline(v1, t_18, t_19);
v1 = t_20;
}
uint8_t t_21 = v2.f0;
if ((t_21 == 3)) {
int32_t t_22 = v2.f5;
int32_t t_23 = v2.f6;
S_outline_Box t_24 = f__with_outline(v1, t_22, t_23);
v1 = t_24;
}
}


return ((E_373d748e){ .tag = 0, .v0_0 = v1 });
}
static inline S_outline_Box f__with_outline(S_outline_Box v0, int32_t v1, int32_t v2) {
int32_t t_1 = v0.f0;
int32_t t_2 = v1 < t_1 ? v1 : t_1;
int32_t t_3 = v0.f1;
int32_t t_4 = v2 < t_3 ? v2 : t_3;
int32_t t_5 = v0.f2;
int32_t t_6 = v1 > t_5 ? v1 : t_5;
int32_t t_7 = v0.f3;
int32_t t_8 = v2 > t_7 ? v2 : t_7;
return ((S_outline_Box){ .f0 = t_2, .f1 = t_4, .f2 = t_6, .f3 = t_8 });
}
static tn_arr * f_flatten_outline(tn_arr * v0, float v1) {
tn_arr * v2;
float v3;
S_outline_Point v4;
S_outline_Step v5;
S_outline_Point v6;
tn_arr * v7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 134905593905);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 134905593905);
#endif
v2 = t_1;
v3 = (v1 * v1);
v4 = ((S_outline_Point){ .f0 = (0.0f), .f1 = (0.0f) });
tn_arr * t_2 = v0;
tn_side sv0; tn_side_enter(&sv0);
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) { tn_release(m_3); tn_del_round(dr_4);
v5 = ((S_outline_Step *)t_2->p)[it_2];
int32_t t_5 = v5.f1;
int32_t t_6 = v5.f2;
S_outline_Point t_7 = f__point_outline(t_5, t_6);
v6 = t_7;
uint8_t t_8 = v5.f0;
uint8_t t_9 = (t_8 == 0);
if (!t_9) {
int32_t t_10 = v2->len;
t_9 = (t_10 == 0);
}
if (t_9) {
tn_arr * t_11 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Point), 134905593910);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_arr * *)v2->p)[v2->len++] = t_11;
}
int32_t t_12 = v2->len;
int64_t t_13 = ((int64_t)t_12 - (int64_t)1);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 134905593911, t_13, v2->len);
tn_arr * t_14 = ((tn_arr * *)v2->p)[t_13];
v7 = t_14;
uint8_t t_15 = v5.f0;
uint8_t t_16 = t_15;
switch (t_16) {
case INT64_C(0):
case INT64_C(1):
{
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, sizeof(S_outline_Point), &sv0);
((S_outline_Point *)v7->p)[v7->len++] = v6;
break;
}
case INT64_C(2):
{
int32_t t_17 = v5.f3;
int32_t t_18 = v5.f4;
S_outline_Point t_19 = f__point_outline(t_17, t_18);
tn_ks = &sv0; tn_ksd = 0;
f__curve_outline(v7, v4, t_19, v6, v3, 0);
break;
}
case INT64_C(3):
{
int32_t t_20 = v5.f3;
int32_t t_21 = v5.f4;
S_outline_Point t_22 = f__point_outline(t_20, t_21);
int32_t t_23 = v5.f5;
int32_t t_24 = v5.f6;
S_outline_Point t_25 = f__point_outline(t_23, t_24);
tn_ks = &sv0; tn_ksd = 0;
f__cubic(v7, v4, t_22, t_25, v6, v3, 0);
break;
}
default: __builtin_unreachable();
}
v4 = v6;
}
tn_release(m_3); tn_del_round(dr_4);
tn_side_exit(&sv0); tn_del_out(dr_4);
return v2;
}
static inline S_outline_Point f__point_outline(int32_t v0, int32_t v1) {
return ((S_outline_Point){ .f0 = ((float)v0), .f1 = ((float)v1) });
}
static inline S_outline_Point f__half_outline(S_outline_Point v0, S_outline_Point v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
return ((S_outline_Point){ .f0 = ((t_1 + t_2) / (2.0f)), .f1 = ((t_3 + t_4) / (2.0f)) });
}
static __attribute__((always_inline)) inline void f__curve_outline__2(tn_arr * v0, S_outline_Point v1, S_outline_Point v2, S_outline_Point v3, float v4, int32_t v5) {
S_outline_Point v6;
S_outline_Point v7;
float v8;
float v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v1.f0;
float t_2 = v2.f0;
float t_3 = v3.f0;
float t_4 = v1.f1;
float t_5 = v2.f1;
float t_6 = v3.f1;
S_outline_Point t_7 = (S_outline_Point){ .f0 = (((t_1 + ((2.0f) * t_2)) + t_3) / (4.0f)), .f1 = (((t_4 + ((2.0f) * t_5)) + t_6) / (4.0f)) };
v6 = t_7;
S_outline_Point t_8 = f__half_outline(v1, v3);
v7 = t_8;
float t_9 = v7.f0;
float t_10 = v6.f0;
v8 = (t_9 - t_10);
float t_11 = v7.f1;
float t_12 = v6.f1;
v9 = (t_11 - t_12);
if ((v5 > 16)) {
return;
}
if (((uint8_t)tn_lt_f32(v4, ((v8 * v8) + (v9 * v9))))) {
S_outline_Point t_13 = f__half_outline(v1, v2);
tn_ks = ks; tn_ksd = 0;
f__curve_outline(v0, v1, t_13, v6, v4, (v5 + 1));
S_outline_Point t_14 = f__half_outline(v2, v3);
tn_ks = ks; tn_ksd = 0;
f__curve_outline(v0, v6, t_14, v3, v4, (v5 + 1));
} else {
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Point), ks);
((S_outline_Point *)v0->p)[v0->len++] = v3;
}
}
static __attribute__((always_inline)) inline void f__curve_outline__1(tn_arr * v0, S_outline_Point v1, S_outline_Point v2, S_outline_Point v3, float v4, int32_t v5) {
S_outline_Point v6;
S_outline_Point v7;
float v8;
float v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v1.f0;
float t_2 = v2.f0;
float t_3 = v3.f0;
float t_4 = v1.f1;
float t_5 = v2.f1;
float t_6 = v3.f1;
S_outline_Point t_7 = (S_outline_Point){ .f0 = (((t_1 + ((2.0f) * t_2)) + t_3) / (4.0f)), .f1 = (((t_4 + ((2.0f) * t_5)) + t_6) / (4.0f)) };
v6 = t_7;
S_outline_Point t_8 = f__half_outline(v1, v3);
v7 = t_8;
float t_9 = v7.f0;
float t_10 = v6.f0;
v8 = (t_9 - t_10);
float t_11 = v7.f1;
float t_12 = v6.f1;
v9 = (t_11 - t_12);
if ((v5 > 16)) {
return;
}
if (((uint8_t)tn_lt_f32(v4, ((v8 * v8) + (v9 * v9))))) {
S_outline_Point t_13 = f__half_outline(v1, v2);
tn_ks = ks; tn_ksd = 0;
f__curve_outline__2(v0, v1, t_13, v6, v4, (v5 + 1));
S_outline_Point t_14 = f__half_outline(v2, v3);
tn_ks = ks; tn_ksd = 0;
f__curve_outline__2(v0, v6, t_14, v3, v4, (v5 + 1));
} else {
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Point), ks);
((S_outline_Point *)v0->p)[v0->len++] = v3;
}
}
static void f__curve_outline(tn_arr * v0, S_outline_Point v1, S_outline_Point v2, S_outline_Point v3, float v4, int32_t v5) {
S_outline_Point v6;
S_outline_Point v7;
float v8;
float v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v1.f0;
float t_2 = v2.f0;
float t_3 = v3.f0;
float t_4 = v1.f1;
float t_5 = v2.f1;
float t_6 = v3.f1;
S_outline_Point t_7 = (S_outline_Point){ .f0 = (((t_1 + ((2.0f) * t_2)) + t_3) / (4.0f)), .f1 = (((t_4 + ((2.0f) * t_5)) + t_6) / (4.0f)) };
v6 = t_7;
S_outline_Point t_8 = f__half_outline(v1, v3);
v7 = t_8;
float t_9 = v7.f0;
float t_10 = v6.f0;
v8 = (t_9 - t_10);
float t_11 = v7.f1;
float t_12 = v6.f1;
v9 = (t_11 - t_12);
if ((v5 > 16)) {
return;
}
if (((uint8_t)tn_lt_f32(v4, ((v8 * v8) + (v9 * v9))))) {
S_outline_Point t_13 = f__half_outline(v1, v2);
tn_ks = ks; tn_ksd = 0;
f__curve_outline__1(v0, v1, t_13, v6, v4, (v5 + 1));
S_outline_Point t_14 = f__half_outline(v2, v3);
tn_ks = ks; tn_ksd = 0;
f__curve_outline__1(v0, v6, t_14, v3, v4, (v5 + 1));
} else {
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Point), ks);
((S_outline_Point *)v0->p)[v0->len++] = v3;
}
}
static inline float f__length_outline(S_outline_Point v0, S_outline_Point v1) {
float t_1 = v1.f0;
float t_2 = v0.f0;
float t_3 = v1.f0;
float t_4 = v0.f0;
float t_5 = v1.f1;
float t_6 = v0.f1;
float t_7 = v1.f1;
float t_8 = v0.f1;
float t_9 = sqrtf((((t_1 - t_2) * (t_3 - t_4)) + ((t_5 - t_6) * (t_7 - t_8))));
return t_9;
}
static __attribute__((always_inline)) inline void f__cubic__2(tn_arr * v0, S_outline_Point v1, S_outline_Point v2, S_outline_Point v3, S_outline_Point v4, float v5, int32_t v6) {
float v7;
float v8;
S_outline_Point v9;
S_outline_Point v10;
S_outline_Point v11;
S_outline_Point v12;
S_outline_Point v13;
S_outline_Point v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v6 > 16)) {
return;
}
float t_1 = f__length_outline(v1, v2);
float t_2 = f__length_outline(v2, v3);
float t_3 = f__length_outline(v3, v4);
v7 = ((t_1 + t_2) + t_3);
float t_4 = f__length_outline(v1, v4);
v8 = t_4;
if (((uint8_t)tn_lt_f32(v5, ((v7 * v7) - (v8 * v8))))) {
S_outline_Point t_5 = f__half_outline(v1, v2);
v9 = t_5;
S_outline_Point t_6 = f__half_outline(v2, v3);
v10 = t_6;
S_outline_Point t_7 = f__half_outline(v3, v4);
v11 = t_7;
S_outline_Point t_8 = f__half_outline(v9, v10);
v12 = t_8;
S_outline_Point t_9 = f__half_outline(v10, v11);
v13 = t_9;
S_outline_Point t_10 = f__half_outline(v12, v13);
v14 = t_10;
tn_ks = ks; tn_ksd = 0;
f__cubic(v0, v1, v9, v12, v14, v5, (v6 + 1));
tn_ks = ks; tn_ksd = 0;
f__cubic(v0, v14, v13, v11, v4, v5, (v6 + 1));
} else {
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Point), ks);
((S_outline_Point *)v0->p)[v0->len++] = v4;
}
}
static __attribute__((always_inline)) inline void f__cubic__1(tn_arr * v0, S_outline_Point v1, S_outline_Point v2, S_outline_Point v3, S_outline_Point v4, float v5, int32_t v6) {
float v7;
float v8;
S_outline_Point v9;
S_outline_Point v10;
S_outline_Point v11;
S_outline_Point v12;
S_outline_Point v13;
S_outline_Point v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v6 > 16)) {
return;
}
float t_1 = f__length_outline(v1, v2);
float t_2 = f__length_outline(v2, v3);
float t_3 = f__length_outline(v3, v4);
v7 = ((t_1 + t_2) + t_3);
float t_4 = f__length_outline(v1, v4);
v8 = t_4;
if (((uint8_t)tn_lt_f32(v5, ((v7 * v7) - (v8 * v8))))) {
S_outline_Point t_5 = f__half_outline(v1, v2);
v9 = t_5;
S_outline_Point t_6 = f__half_outline(v2, v3);
v10 = t_6;
S_outline_Point t_7 = f__half_outline(v3, v4);
v11 = t_7;
S_outline_Point t_8 = f__half_outline(v9, v10);
v12 = t_8;
S_outline_Point t_9 = f__half_outline(v10, v11);
v13 = t_9;
S_outline_Point t_10 = f__half_outline(v12, v13);
v14 = t_10;
tn_ks = ks; tn_ksd = 0;
f__cubic__2(v0, v1, v9, v12, v14, v5, (v6 + 1));
tn_ks = ks; tn_ksd = 0;
f__cubic__2(v0, v14, v13, v11, v4, v5, (v6 + 1));
} else {
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Point), ks);
((S_outline_Point *)v0->p)[v0->len++] = v4;
}
}
static void f__cubic(tn_arr * v0, S_outline_Point v1, S_outline_Point v2, S_outline_Point v3, S_outline_Point v4, float v5, int32_t v6) {
float v7;
float v8;
S_outline_Point v9;
S_outline_Point v10;
S_outline_Point v11;
S_outline_Point v12;
S_outline_Point v13;
S_outline_Point v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v6 > 16)) {
return;
}
float t_1 = f__length_outline(v1, v2);
float t_2 = f__length_outline(v2, v3);
float t_3 = f__length_outline(v3, v4);
v7 = ((t_1 + t_2) + t_3);
float t_4 = f__length_outline(v1, v4);
v8 = t_4;
if (((uint8_t)tn_lt_f32(v5, ((v7 * v7) - (v8 * v8))))) {
S_outline_Point t_5 = f__half_outline(v1, v2);
v9 = t_5;
S_outline_Point t_6 = f__half_outline(v2, v3);
v10 = t_6;
S_outline_Point t_7 = f__half_outline(v3, v4);
v11 = t_7;
S_outline_Point t_8 = f__half_outline(v9, v10);
v12 = t_8;
S_outline_Point t_9 = f__half_outline(v10, v11);
v13 = t_9;
S_outline_Point t_10 = f__half_outline(v12, v13);
v14 = t_10;
tn_ks = ks; tn_ksd = 0;
f__cubic__1(v0, v1, v9, v12, v14, v5, (v6 + 1));
tn_ks = ks; tn_ksd = 0;
f__cubic__1(v0, v14, v13, v11, v4, v5, (v6 + 1));
} else {
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_outline_Point), ks);
((S_outline_Point *)v0->p)[v0->len++] = v4;
}
}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f_sources_gpu(void * v0, int32_t v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, tn_str * v6, tn_str * v7, tn_str * v8) { char b3[64]; char *s3 = tn_cstr_at(v3, b3, 3); char b4[64]; char *s4 = tn_cstr_at(v4, b4, 4); char b5[64]; char *s5 = tn_cstr_at(v5, b5, 5); char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); char b7[64]; char *s7 = tn_cstr_at(v7, b7, 7); char b8[64]; char *s8 = tn_cstr_at(v8, b8, 8); return x_nemi_gpu_shader(v0, v1, v2->p, s3, s4, s5, s6, s7, s8); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
static inline float f_number_gpu(int64_t v0) { return x_nemi_gpu_float(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
static inline void * f_inside_gpu(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void f_copy_gpu(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f_inside_ints(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f_inside_floats(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static tn_arr * f_bytes_at(void * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_del_arr_fill(v1, &(uint8_t){ 0 }, 1, 5151, 92073361525);
v2 = t_1;
if ((v1 > 0)) {
void * t_2 = f_inside_gpu(v2, INT64_C(0));
f_copy_gpu(t_2, v0, ((int64_t)v1));
}
return v2;
}
static inline int64_t f_yes_gpu(uint8_t v0) {
int64_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
t_1 = INT64_C(1);
break;
}
default: {
t_1 = INT64_C(0);
break;
}
}
return t_1;
}
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1) {
return ((v0 & INT64_C(4294967295)) | ((int64_t)((uint64_t)v1 << (32 & 63))));
}
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5160, 92073361553);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v2;
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 0, INT64_C(0), t_3, t_4, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361553, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 5, ((int64_t)v1), INT64_C(0));
}
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 39, ((int64_t)v1), INT64_C(0));
return t_2;
}
static inline S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5156, 95126814836);
S_gpu_draw_TextureDesc * t_2 = tn_alloc(sizeof(S_gpu_draw_TextureDesc));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
t_2->f3 = v3;
t_2->f4 = 1;
t_2->f5 = 1;
t_2->f6 = 1;
t_2->f7 = 0;
t_2->f8 = 1;
t_2->f9 = t_1;
t_2->f10 = v4;
return t_2;
}
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int32_t t_3 = v2->len;
tn_arr * t_4 = f__texture_cells(v1, ((int64_t)t_3));
int32_t t_5 = v2->len;
tn_str * t_6 = v1->f10;
int64_t t_7 = f_make_of(t_2, 64, INT64_C(0), t_4, v2, ((int64_t)t_5), t_6);
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 95126814840, t_7, 4);
int32_t t_8 = ((int32_t)t_7);
tn_release(mark); tn_del_out(dr_1); return t_8;
}
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1) {
tn_arr * v2;
int64_t v3;
int32_t v4;
int32_t t_1 = v0->f0;
int32_t t_2 = v0->f1;
int32_t t_3 = v0->f2;
int32_t t_4 = v0->f3;
int32_t t_5 = v0->f4;
int32_t t_6 = v0->f5;
int32_t t_7 = v0->f6;
int32_t t_8 = v0->f7;
int32_t t_9 = v0->f8;
tn_arr * t_10 = v0->f9;
int32_t t_11 = t_10->len;
tn_arr * t_12 = tn_del_arr_new(0, 10, 8, 5160, 95126814858);
((int64_t *)t_12->p)[0] = ((int64_t)t_1);
((int64_t *)t_12->p)[1] = ((int64_t)t_2);
((int64_t *)t_12->p)[2] = ((int64_t)t_3);
((int64_t *)t_12->p)[3] = ((int64_t)t_4);
((int64_t *)t_12->p)[4] = ((int64_t)t_5);
((int64_t *)t_12->p)[5] = ((int64_t)t_6);
((int64_t *)t_12->p)[6] = ((int64_t)t_7);
((int64_t *)t_12->p)[7] = ((int64_t)t_8);
((int64_t *)t_12->p)[8] = ((int64_t)t_9);
((int64_t *)t_12->p)[9] = ((int64_t)t_11);
v2 = t_12;
v3 = INT64_C(0);
tn_arr * t_13 = v0->f9;
tn_arr * t_14 = t_13;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) {
v4 = ((int32_t *)t_14->p)[it_14];
tn_del_alive(v2, 0, 95126814861);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
((int64_t *)v2->p)[v2->len++] = ((int64_t)v4);
v3 = (v3 + ((int64_t)v4));
}


if (__builtin_expect(!(v3 <= v1), 0)) tn_assert_cmp(95126814864, tn_str_int(v3), tn_str_int(v1));
return v2;
}
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 66, ((int64_t)v1), INT64_C(0));
}
static void f_update_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, tn_arr * v6, int32_t v7) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 6, 8, 5160, 95126814874);
((int64_t *)t_3->p)[0] = INT64_C(0);
((int64_t *)t_3->p)[1] = ((int64_t)v2);
((int64_t *)t_3->p)[2] = ((int64_t)v3);
((int64_t *)t_3->p)[3] = ((int64_t)v4);
((int64_t *)t_3->p)[4] = ((int64_t)v5);
((int64_t *)t_3->p)[5] = ((int64_t)v7);
int32_t t_4 = v6->len;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
int64_t t_6 = f_make_of(t_2, 65, ((int64_t)v1), t_3, v6, ((int64_t)t_4), ((tn_str *)&s_5));
tn_release(mark); tn_del_out(dr_1);
}
static inline S_gpu_draw_ShaderDesc * f_Shader_desc(tn_str * v0, tn_str * v1, tn_str * v2, tn_str * v3, int32_t v4, int32_t v5) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
S_gpu_draw_ShaderDesc * t_3 = tn_alloc(sizeof(S_gpu_draw_ShaderDesc));
t_3->f0 = v0;
t_3->f1 = v1;
t_3->f2 = v2;
t_3->f3 = ((tn_str *)&s_1);
t_3->f4 = ((tn_str *)&s_2);
t_3->f5 = v3;
t_3->f6 = v4;
t_3->f7 = v5;
t_3->f8 = 0;
t_3->f9 = 0;
t_3->f10 = 0;
return t_3;
}
static inline int64_t f__shader_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_ShaderDesc * v2) {
void * t_1 = v0->f0;
int32_t t_2 = v2->f6;
int32_t t_3 = v2->f7;
uint8_t t_4 = v2->f8;
int64_t t_5 = f_yes_gpu(t_4);
uint8_t t_6 = v2->f9;
int64_t t_7 = f_yes_gpu(t_6);
int32_t t_8 = v2->f10;
tn_arr * t_9 = tn_del_arr_new(0, 5, 8, 5160, 95126815054);
((int64_t *)t_9->p)[0] = ((int64_t)t_2);
((int64_t *)t_9->p)[1] = ((int64_t)t_3);
((int64_t *)t_9->p)[2] = t_5;
((int64_t *)t_9->p)[3] = t_7;
((int64_t *)t_9->p)[4] = ((int64_t)t_8);
tn_str * t_10 = v2->f5;
tn_str * t_11 = v2->f0;
tn_str * t_12 = v2->f1;
tn_str * t_13 = v2->f2;
tn_str * t_14 = v2->f3;
tn_str * t_15 = v2->f4;
int64_t t_16 = f_sources_gpu(t_1, v1, t_9, t_10, t_11, t_12, t_13, t_14, t_15);
return t_16;
}
static inline int32_t f_create_shader(S_gpu_Gpu * v0, S_gpu_draw_ShaderDesc * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f__shader_gpu_draw(v0, 75, v1);
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 95126815059, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
tn_release(mark); tn_del_out(dr_1); return t_3;
}
static void f_destroy_shader(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 77, ((int64_t)v1), INT64_C(0));
}
static inline S_gpu_draw_PipelineDesc * f_pipeline_desc(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3) {
tn_arr * t_1 = tn_del_arr_new(0, 1, 4, 5156, 95126815137);
((int32_t *)t_1->p)[0] = 0;
S_gpu_draw_PipelineDesc * t_2 = tn_alloc(sizeof(S_gpu_draw_PipelineDesc));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
t_2->f3 = 0;
t_2->f4 = 1;
t_2->f5 = 1;
t_2->f6 = 0;
t_2->f7 = 1;
t_2->f8 = 1;
t_2->f9 = 1;
t_2->f10 = 0;
t_2->f11 = 0;
t_2->f12 = 0;
t_2->f13 = 0;
t_2->f14 = (0.0f);
t_2->f15 = (0.0f);
t_2->f16 = 1;
t_2->f17 = t_1;
t_2->f18 = v3;
return t_2;
}
static inline int64_t f__pipeline_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_PipelineDesc * v2) {
tn_arr * v3;
int32_t v4;
S_gpu_draw_Attribute v5;
tn_arr * t_1 = v2->f1;
int32_t t_2 = t_1->len;
uint8_t t_3 = (t_2 <= 8);
if (t_3) {
tn_arr * t_4 = v2->f17;
int32_t t_5 = t_4->len;
t_3 = (t_5 <= 4);
}
if (__builtin_expect(!t_3, 0)) tn_panic(8, 95126815141, 0, 0);
int32_t t_6 = v2->f0;
int32_t t_7 = v2->f2;
int32_t t_8 = v2->f3;
int32_t t_9 = v2->f4;
int32_t t_10 = v2->f5;
int32_t t_11 = v2->f6;
uint8_t t_12 = v2->f7;
int64_t t_13 = f_yes_gpu(t_12);
uint8_t t_14 = v2->f8;
int64_t t_15 = f_yes_gpu(t_14);
uint8_t t_16 = v2->f9;
int64_t t_17 = f_yes_gpu(t_16);
uint8_t t_18 = v2->f10;
int64_t t_19 = f_yes_gpu(t_18);
uint8_t t_20 = v2->f11;
int64_t t_21 = f_yes_gpu(t_20);
uint8_t t_22 = v2->f12;
int64_t t_23 = f_yes_gpu(t_22);
uint8_t t_24 = v2->f13;
int64_t t_25 = f_yes_gpu(t_24);
float t_26 = v2->f14;
int64_t t_27 = f_bits_gpu(t_26);
float t_28 = v2->f15;
int64_t t_29 = f_bits_gpu(t_28);
int32_t t_30 = v2->f16;
tn_arr * t_31 = v2->f17;
int32_t t_32 = t_31->len;
tn_arr * t_33 = v2->f1;
int32_t t_34 = t_33->len;
tn_arr * t_35 = tn_del_arr_new(0, 18, 8, 5160, 95126815142);
((int64_t *)t_35->p)[0] = ((int64_t)t_6);
((int64_t *)t_35->p)[1] = ((int64_t)t_7);
((int64_t *)t_35->p)[2] = ((int64_t)t_8);
((int64_t *)t_35->p)[3] = ((int64_t)t_9);
((int64_t *)t_35->p)[4] = ((int64_t)t_10);
((int64_t *)t_35->p)[5] = ((int64_t)t_11);
((int64_t *)t_35->p)[6] = t_13;
((int64_t *)t_35->p)[7] = t_15;
((int64_t *)t_35->p)[8] = t_17;
((int64_t *)t_35->p)[9] = t_19;
((int64_t *)t_35->p)[10] = t_21;
((int64_t *)t_35->p)[11] = t_23;
((int64_t *)t_35->p)[12] = t_25;
((int64_t *)t_35->p)[13] = t_27;
((int64_t *)t_35->p)[14] = t_29;
((int64_t *)t_35->p)[15] = ((int64_t)t_30);
((int64_t *)t_35->p)[16] = ((int64_t)t_32);
((int64_t *)t_35->p)[17] = ((int64_t)t_34);
v3 = t_35;
tn_arr * t_36 = v2->f17;
tn_arr * t_37 = t_36;
for (int64_t it_37 = 0; it_37 < t_37->len; it_37++) {
v4 = ((int32_t *)t_37->p)[it_37];
tn_del_alive(v3, 0, 95126815143);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)v4);
}


tn_arr * t_38 = v2->f1;
tn_arr * t_39 = t_38;
for (int64_t it_39 = 0; it_39 < t_39->len; it_39++) {
v5 = ((S_gpu_draw_Attribute *)t_39->p)[it_39];
int32_t t_40 = v5.f0;
tn_del_alive(v3, 0, 95126815145);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)t_40);
int32_t t_41 = v5.f1;
tn_del_alive(v3, 0, 95126815146);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)t_41);
int32_t t_42 = v5.f2;
tn_del_alive(v3, 0, 95126815147);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)t_42);
}


void * t_43 = v0->f0;
void * t_44 = f_nothing_gpu();
tn_str * t_45 = v2->f18;
int64_t t_46 = f_make_gpu(t_43, v1, INT64_C(0), v3, t_44, INT64_C(0), t_45);
return t_46;
}
static inline int32_t f_create_pipeline(S_gpu_Gpu * v0, S_gpu_draw_PipelineDesc * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f__pipeline_gpu_draw(v0, 78, v1);
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 95126815153, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
tn_release(mark); tn_del_out(dr_1); return t_3;
}
static void f_destroy_pipeline(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 81, ((int64_t)v1), INT64_C(0));
}
static void f_viewport(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v1), ((int64_t)v2));
int64_t t_3 = f_pair_gpu(((int64_t)v3), ((int64_t)v4));
uint8_t t_4 = f_set_gpu_list(t_1, 8, INT64_C(0), t_2, t_3);
if ((!t_4)) {
void * t_5 = v0->f0;
int64_t t_6 = f_pair_gpu(((int64_t)v1), ((int64_t)v2));
int64_t t_7 = f_pair_gpu(((int64_t)v3), ((int64_t)v4));
int64_t t_8 = f_ask_gpu(t_5, 88, t_6, t_7);
}
}
static void f_scissor(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v1), ((int64_t)v2));
int64_t t_3 = f_pair_gpu(((int64_t)v3), ((int64_t)v4));
uint8_t t_4 = f_set_gpu_list(t_1, 9, INT64_C(0), t_2, t_3);
if ((!t_4)) {
void * t_5 = v0->f0;
int64_t t_6 = f_pair_gpu(((int64_t)v1), ((int64_t)v2));
int64_t t_7 = f_pair_gpu(((int64_t)v3), ((int64_t)v4));
int64_t t_8 = f_ask_gpu(t_5, 89, t_6, t_7);
}
}
static void f_set_pipeline(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
uint8_t t_2 = f_act_gpu_list(t_1, 0, ((int64_t)v1), INT64_C(0), INT64_C(0));
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 90, ((int64_t)v1), INT64_C(0));
}
}
static void f_set_vertices(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_set_gpu_list(t_1, 3, ((int64_t)v1), v2, INT64_C(0));
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 91, ((int64_t)v1), v2);
}
}
static void f_set_indices(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_set_gpu_list(t_1, 4, ((int64_t)v1), v2, INT64_C(0));
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 92, ((int64_t)v1), v2);
}
}
static void f_set_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_texture_gpu_list(t_1, v1, v2);
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 93, ((int64_t)v1), ((int64_t)v2));
}
}
static void f_set_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_floats_gpu_list(t_1, v1, v2);
if ((!t_2)) {
void * t_3 = v0->f0;
int32_t t_4 = v2->len;
int64_t t_5 = f_float_uniforms(t_3, 95, v1, v2, (INT64_C(4) * ((int64_t)((int64_t)t_4))));
}
}
static void f_draw_indexed(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(v2, v4);
uint8_t t_3 = f_act_gpu_list(t_1, 6, v1, t_2, v3);
if ((!t_3)) {
void * t_4 = v0->f0;
int64_t t_5 = f_pair_gpu(v1, v4);
int64_t t_6 = f_pair_gpu(v2, v3);
int64_t t_7 = f_ask_gpu(t_4, 97, t_5, t_6);
}
}
static inline void f__quiet_flat_draw(tn_str * v0) {
}
static tn_enum * f_flat_flat_draw(tn_arr * v0, float v1) {
tn_str * v2;
S_ui_font_Fonts * v3;
static void *const k_1 = (void *)f_flat_lambda;
S_ui_font_Fonts * t_2 = f_fonts_ui_font(((void *)&k_1));
v3 = t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = f_add_ui_font(v3, v0, ((tn_str *)&s_3), 0, 0);
if ((!t_4)) {
return ((tn_enum *)&tags[1]);
}
S_flat_draw_FlatDraw * t_5 = f__flat_flat_draw(v3, v1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_521d44f2));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_44e0c6ae));
#endif
t_6->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_521d44f2 *)t_6)->f0 = t_5;
#else
((V_44e0c6ae *)t_6)->f0 = t_5;
#endif
return t_6;
}
static S_flat_draw_FlatDraw * f__flat_flat_draw(S_ui_font_Fonts * v0, float v1) {
S_flat_draw_FlatDraw * v2;
tn_arr * t_1 = tn_del_arr_fill((5 * 4096), &(float){ (0.0f) }, 4, 5159, 16106127422);
tn_arr * t_2 = tn_del_arr_fill((3 * 8192), &(int32_t){ 0 }, 4, 5156, 16106127422);
S_flat_draw__Run t_3 = f__no_run();
tn_arr * t_4 = tn_arr_fill(64, (S_flat_draw__Run[]){ t_3 }, sizeof(S_flat_draw__Run), 16106127422);
tn_arr * t_5 = tn_del_arr_new(0, 0, 4, 5156, 16106127423);
tn_arr * t_6 = tn_del_arr_fill((4 * 16), &(float){ (0.0f) }, 4, 5159, 16106127423);
tn_arr * t_7 = tn_del_arr_fill((2 * (512 + 8)), &(float){ (0.0f) }, 4, 5159, 16106127423);
tn_arr * t_8 = tn_del_arr_new(0, 0, 4, 5156, 16106127423);
tn_arr * t_9 = tn_del_arr_new(0, 0, 4, 5156, 16106127423);
tn_arr * t_10 = tn_del_arr_fill(20, &(float){ (0.0f) }, 4, 5159, 16106127424);
tn_arr * t_11 = tn_del_arr_fill(8, &(float){ (0.0f) }, 4, 5159, 16106127424);
S_flat_draw_FlatDraw * t_12 = tn_alloc(sizeof(S_flat_draw_FlatDraw));
t_12->f0 = v0;
t_12->f1 = (f_roundf_math(v1));
t_12->f2 = (0.0f);
t_12->f3 = (0.0f);
t_12->f4 = (1.0f);
t_12->f5 = t_1;
t_12->f6 = t_2;
t_12->f7 = t_4;
t_12->f8 = 0;
t_12->f9 = 0;
t_12->f10 = 0;
t_12->f11 = 0;
t_12->f12 = t_5;
t_12->f13 = t_6;
t_12->f14 = 0;
t_12->f15 = t_7;
t_12->f16 = 0;
t_12->f17 = ((S_flat_draw_Panel){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = 0, .f4 = 0, .f5 = (0.0f), .f6 = (0.0f) });
t_12->f18 = t_8;
t_12->f19 = t_9;
t_12->f20 = t_10;
t_12->f21 = t_11;
t_12->f22 = 0;
t_12->f23 = 0;
t_12->f24 = 0;
t_12->f25 = 0;
v2 = t_12;
return v2;
}
static inline S_flat_draw__Run f__no_run(void) {
return ((S_flat_draw__Run){ .f0 = 0, .f1 = (-1), .f2 = 0, .f3 = 0, .f4 = (0.0f), .f5 = (0.0f), .f6 = (0.0f), .f7 = (0.0f) });
}
static void f_begin_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3) {
v0->f2 = v1;
v0->f3 = v2;
float t_1 = tn_max_f32(v3, (0.01f));
v0->f4 = t_1;
v0->f8 = 0;
v0->f9 = 0;
v0->f10 = 0;
v0->f14 = 0;
float t_2 = v0->f1;
int32_t t_3 = f__face_flat_draw(v0, t_2);
v0->f11 = t_3;
}
static void f_clip_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4) {
int32_t v5;
S_flat_draw__Run v6;
int32_t t_1 = v0->f14;
if ((t_1 == 16)) {
return;
}
int32_t t_2 = v0->f14;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(4, t_2, &t_3), 0)) tn_panic(217, 16106127446, 0, 0);
v5 = t_3;
S_flat_draw__Run t_4 = f__clip_flat_draw(v0);
v6 = t_4;
tn_arr * t_5 = v0->f13;
int64_t t_6 = (int64_t)v5;
float t_7 = v6.f4;
float t_8 = tn_max_f32(v1, t_7);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16106127448, t_6, t_5->len);
((float *)t_5->p)[t_6] = t_8;
tn_arr * t_9 = v0->f13;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_10), 0)) tn_panic(217, 16106127449, 0, 0);
int64_t t_11 = (int64_t)t_10;
float t_12 = v6.f5;
float t_13 = tn_max_f32(v2, t_12);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16106127449, t_11, t_9->len);
((float *)t_9->p)[t_11] = t_13;
tn_arr * t_14 = v0->f13;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_15), 0)) tn_panic(217, 16106127450, 0, 0);
int64_t t_16 = (int64_t)t_15;
float t_17 = v6.f6;
float t_18 = tn_min_f32(v3, t_17);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16106127450, t_16, t_14->len);
((float *)t_14->p)[t_16] = t_18;
tn_arr * t_19 = v0->f13;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v5, 3, &t_20), 0)) tn_panic(217, 16106127451, 0, 0);
int64_t t_21 = (int64_t)t_20;
float t_22 = v6.f7;
float t_23 = tn_min_f32(v4, t_22);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16106127451, t_21, t_19->len);
((float *)t_19->p)[t_21] = t_23;
int32_t t_24 = v0->f14;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, 1, &t_25), 0)) tn_panic(217, 16106127452, 0, 0);
v0->f14 = t_25;
}
static inline void f_unclip(S_flat_draw_FlatDraw * v0) {
int32_t t_1 = v0->f14;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 16106127455, 0, 0);
int32_t t_3 = t_2 > 0 ? t_2 : 0;
v0->f14 = t_3;
}
static inline S_flat_draw__Run f__clip_flat_draw(S_flat_draw_FlatDraw * v0) {
S_flat_draw__Run v1;
int32_t v2;
S_flat_draw__Run t_1 = f__no_run();
v1 = t_1;
float t_2 = v0->f2;
v1.f6 = t_2;
float t_3 = v0->f3;
v1.f7 = t_3;
int32_t t_4 = v0->f14;
if ((t_4 > 0)) {
int32_t t_5 = v0->f14;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 16106127462, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(4, t_6, &t_7), 0)) tn_panic(217, 16106127462, 0, 0);
v2 = t_7;
tn_arr * t_8 = v0->f13;
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16106127463, t_9, t_8->len);
float t_10 = ((float *)t_8->p)[t_9];
v1.f4 = t_10;
tn_arr * t_11 = v0->f13;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_12), 0)) tn_panic(217, 16106127464, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16106127464, t_13, t_11->len);
float t_14 = ((float *)t_11->p)[t_13];
v1.f5 = t_14;
tn_arr * t_15 = v0->f13;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_16), 0)) tn_panic(217, 16106127465, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16106127465, t_17, t_15->len);
float t_18 = ((float *)t_15->p)[t_17];
v1.f6 = t_18;
tn_arr * t_19 = v0->f13;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v2, 3, &t_20), 0)) tn_panic(217, 16106127466, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16106127466, t_21, t_19->len);
float t_22 = ((float *)t_19->p)[t_21];
v1.f7 = t_22;
}
return v1;
}
static void f_make_room_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1, int32_t v2) {
int32_t v3;
tn_arr * v4;
int32_t v5;
int32_t v6;
tn_arr * v7;
int32_t v8;
tn_arr * v9;
int32_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f8;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, v1, &t_2), 0)) tn_panic(217, 16106127473, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(5, t_2, &t_3), 0)) tn_panic(217, 16106127473, 0, 0);
tn_arr * t_4 = v0->f5;
int32_t t_5 = t_4->len;
if ((t_3 > t_5)) {
tn_arr * t_6 = v0->f5;
int32_t t_7 = t_6->len;
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(2, t_7, &t_8), 0)) tn_panic(217, 16106127474, 0, 0);
v3 = t_8;
for (;;) {
int32_t t_9 = v0->f8;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v1, &t_10), 0)) tn_panic(217, 16106127475, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(5, t_10, &t_11), 0)) tn_panic(217, 16106127475, 0, 0);
if (!(v3 < t_11)) break;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_12), 0)) tn_panic(217, 16106127475, 0, 0);
v3 = t_12;
}


tn_arr * t_13 = tn_del_arr_fill(v3, &(float){ (0.0f) }, 4, 5159, 16106127476);
static const int32_t D_14[] = { 0, 2, 4, 0, 5159 };
tn_arr * t_15 = tn_keep_made(t_13, ks, D_14);
v4 = t_15;
int32_t t_16 = v0->f8;
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(5, t_16, &t_17), 0)) tn_panic(217, 16106127477, 0, 0);
int32_t t_18 = t_17;
int64_t l_19 = v4->len; void *d_19 = (void *)v4->p;
tn_arr *r_20 = v0->f5; int64_t l_20 = r_20 ? r_20->len : 0; void *d_20 = r_20 ? r_20->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_18, l_19) && tn_fits(INT64_C(0), 0, t_18, l_20), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_18; v5++) {
int64_t t_21 = (int64_t)v5;
float t_22 = ((float *)d_20)[(int64_t)v5];
((float *)d_19)[t_21] = t_22;
}
} else {
for (v5 = 0; v5 < t_18; v5++) {
int64_t t_23 = (int64_t)v5;
tn_arr * t_24 = v0->f5;
int64_t t_25 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16106127477, t_25, t_24->len);
float t_26 = ((float *)t_24->p)[t_25];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_19, 0)) tn_panic(1, 16106127477, t_23, l_19);
((float *)d_19)[t_23] = t_26;
}

}

v0->f5 = v4;
}
int32_t t_27 = v0->f9;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, v2, &t_28), 0)) tn_panic(217, 16106127480, 0, 0);
tn_arr * t_29 = v0->f6;
int32_t t_30 = t_29->len;
if ((t_28 > t_30)) {
tn_arr * t_31 = v0->f6;
int32_t t_32 = t_31->len;
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(2, t_32, &t_33), 0)) tn_panic(217, 16106127481, 0, 0);
v6 = t_33;
for (;;) {
int32_t t_34 = v0->f9;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, v2, &t_35), 0)) tn_panic(217, 16106127482, 0, 0);
if (!(v6 < t_35)) break;
int32_t t_36; if (__builtin_expect(__builtin_mul_overflow(v6, 2, &t_36), 0)) tn_panic(217, 16106127482, 0, 0);
v6 = t_36;
}


tn_arr * t_37 = tn_del_arr_fill(v6, &(int32_t){ 0 }, 4, 5156, 16106127483);
static const int32_t D_38[] = { 0, 2, 4, 0, 5156 };
tn_arr * t_39 = tn_keep_made(t_37, ks, D_38);
v7 = t_39;
int32_t t_40 = v0->f9;
int32_t t_41 = t_40;
int64_t l_42 = v7->len; void *d_42 = (void *)v7->p;
tn_arr *r_43 = v0->f6; int64_t l_43 = r_43 ? r_43->len : 0; void *d_43 = r_43 ? r_43->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_41, l_42) && tn_fits(INT64_C(0), 0, t_41, l_43), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_41; v8++) {
int64_t t_44 = (int64_t)v8;
int32_t t_45 = ((int32_t *)d_43)[(int64_t)v8];
((int32_t *)d_42)[t_44] = t_45;
}
} else {
for (v8 = 0; v8 < t_41; v8++) {
int64_t t_46 = (int64_t)v8;
tn_arr * t_47 = v0->f6;
int64_t t_48 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16106127484, t_48, t_47->len);
int32_t t_49 = ((int32_t *)t_47->p)[t_48];
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_42, 0)) tn_panic(1, 16106127484, t_46, l_42);
((int32_t *)d_42)[t_46] = t_49;
}

}

v0->f6 = v7;
}
int32_t t_50 = v0->f10;
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(t_50, 8, &t_51), 0)) tn_panic(217, 16106127487, 0, 0);
tn_arr * t_52 = v0->f7;
int32_t t_53 = t_52->len;
if ((t_51 > t_53)) {
tn_arr * t_54 = v0->f7;
int32_t t_55 = t_54->len;
int32_t t_56; if (__builtin_expect(__builtin_mul_overflow(2, t_55, &t_56), 0)) tn_panic(217, 16106127488, 0, 0);
S_flat_draw__Run t_57 = f__no_run();
tn_arr * t_58 = tn_arr_fill(t_56, (S_flat_draw__Run[]){ t_57 }, sizeof(S_flat_draw__Run), 16106127488);
static const int32_t D_59[] = { 0, 2, 32, 0, -1 };
tn_arr * t_60 = tn_keep_made(t_58, ks, D_59);
v9 = t_60;
int32_t t_61 = v0->f10;
int32_t t_62 = t_61;
int64_t l_63 = v9->len; void *d_63 = (void *)v9->p;
tn_arr *r_64 = v0->f7; int64_t l_64 = r_64 ? r_64->len : 0; void *d_64 = r_64 ? r_64->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_62, l_63) && tn_fits(INT64_C(0), 0, t_62, l_64), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_62; v10++) {
int64_t t_65 = (int64_t)v10;
S_flat_draw__Run t_66 = ((S_flat_draw__Run *)d_64)[(int64_t)v10];
((S_flat_draw__Run *)d_63)[t_65] = t_66;
}
} else {
for (v10 = 0; v10 < t_62; v10++) {
int64_t t_67 = (int64_t)v10;
tn_arr * t_68 = v0->f7;
int64_t t_69 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_68->len, 0)) tn_panic(1, 16106127489, t_69, t_68->len);
S_flat_draw__Run t_70 = ((S_flat_draw__Run *)t_68->p)[t_69];
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_63, 0)) tn_panic(1, 16106127489, t_67, l_63);
((S_flat_draw__Run *)d_63)[t_67] = t_70;
}

}

{ static const int32_t D[] = { 0, 2, 32, 0, -1 }; tn_drop_ks(ks, ksd, (void *)(v0->f7), D); }
v0->f7 = v9;
}
}
static void f__open_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1, int32_t v2) {
S_flat_draw__Run v3;
S_flat_draw__Run v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_flat_draw__Run t_1 = f__clip_flat_draw(v0);
v3 = t_1;
int32_t t_2 = v0->f10;
if ((t_2 > 0)) {
tn_arr * t_3 = v0->f7;
int32_t t_4 = v0->f10;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 16106127498, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16106127498, t_6, t_3->len);
S_flat_draw__Run t_7 = ((S_flat_draw__Run *)t_3->p)[t_6];
v4 = t_7;
int32_t t_8 = v4.f0;
uint8_t t_9 = (t_8 == v1);
if (t_9) {
int32_t t_10 = v4.f1;
t_9 = (t_10 == v2);
}
uint8_t t_11 = t_9;
if (t_11) {
float t_12 = v4.f4;
float t_13 = v3.f4;
t_11 = (t_12 == t_13);
}
uint8_t t_14 = t_11;
if (t_14) {
float t_15 = v4.f5;
float t_16 = v3.f5;
t_14 = (t_15 == t_16);
}
uint8_t t_17 = t_14;
if (t_17) {
float t_18 = v4.f6;
float t_19 = v3.f6;
t_17 = (t_18 == t_19);
}
uint8_t t_20 = t_17;
if (t_20) {
float t_21 = v4.f7;
float t_22 = v3.f7;
t_20 = (t_21 == t_22);
}
if (t_20) {
return;
}
}
v3.f0 = v1;
v3.f1 = v2;
int32_t t_23 = v0->f9;
v3.f2 = t_23;
tn_arr * t_24 = v0->f7;
int32_t t_25 = v0->f10;
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16106127504, t_26, t_24->len);
((S_flat_draw__Run *)t_24->p)[t_26] = v3;
int32_t t_27 = v0->f10;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, 1, &t_28), 0)) tn_panic(217, 16106127505, 0, 0);
v0->f10 = t_28;
}
static inline void f__corner_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, float v5) {
int32_t v6;
int32_t t_1 = v0->f8;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(5, t_1, &t_2), 0)) tn_panic(217, 16106127509, 0, 0);
v6 = t_2;
tn_arr * t_3 = v0->f5;
int64_t t_4 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16106127510, t_4, t_3->len);
((float *)t_3->p)[t_4] = v1;
tn_arr * t_5 = v0->f5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_6), 0)) tn_panic(217, 16106127511, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16106127511, t_7, t_5->len);
((float *)t_5->p)[t_7] = v2;
tn_arr * t_8 = v0->f5;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_9), 0)) tn_panic(217, 16106127512, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16106127512, t_10, t_8->len);
((float *)t_8->p)[t_10] = v3;
tn_arr * t_11 = v0->f5;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v6, 3, &t_12), 0)) tn_panic(217, 16106127513, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16106127513, t_13, t_11->len);
((float *)t_11->p)[t_13] = v4;
tn_arr * t_14 = v0->f5;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v6, 4, &t_15), 0)) tn_panic(217, 16106127514, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16106127514, t_16, t_14->len);
((float *)t_14->p)[t_16] = v5;
int32_t t_17 = v0->f8;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, 1, &t_18), 0)) tn_panic(217, 16106127515, 0, 0);
v0->f8 = t_18;
}
static inline void f__triangle_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1, int32_t v2, int32_t v3) {
tn_arr * t_1 = v0->f6;
int32_t t_2 = v0->f9;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16106127519, t_3, t_1->len);
((int32_t *)t_1->p)[t_3] = v1;
tn_arr * t_4 = v0->f6;
int32_t t_5 = v0->f9;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 16106127520, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16106127520, t_7, t_4->len);
((int32_t *)t_4->p)[t_7] = v2;
tn_arr * t_8 = v0->f6;
int32_t t_9 = v0->f9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 2, &t_10), 0)) tn_panic(217, 16106127521, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16106127521, t_11, t_8->len);
((int32_t *)t_8->p)[t_11] = v3;
int32_t t_12 = v0->f9;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 16106127522, 0, 0);
v0->f9 = t_13;
tn_arr * t_14 = v0->f7;
int32_t t_15 = v0->f10;
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(t_15, 1, &t_16), 0)) tn_panic(217, 16106127523, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16106127523, t_17, t_14->len);
int32_t t_18 = ((S_flat_draw__Run *)t_14->p)[t_17].f3;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 3, &t_19), 0)) tn_panic(217, 16106127523, 0, 0);
((S_flat_draw__Run *)t_14->p)[t_17].f3 = t_19;
}
static void f__four_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8, float v9) {
int32_t v10;
int32_t t_1 = v0->f8;
v10 = t_1;
f__corner_flat_draw(v0, v1, v2, v5, v6, v9);
f__corner_flat_draw(v0, v3, v2, v7, v6, v9);
f__corner_flat_draw(v0, v3, v4, v7, v8, v9);
f__corner_flat_draw(v0, v1, v4, v5, v8, v9);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_2), 0)) tn_panic(217, 16106127532, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v10, 2, &t_3), 0)) tn_panic(217, 16106127532, 0, 0);
f__triangle_flat_draw(v0, v10, t_2, t_3);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v10, 2, &t_4), 0)) tn_panic(217, 16106127533, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v10, 3, &t_5), 0)) tn_panic(217, 16106127533, 0, 0);
f__triangle_flat_draw(v0, v10, t_4, t_5);
}
static inline S_flat_draw__White f__open_shape(S_flat_draw_FlatDraw * v0) {
S_ui_font_Sheet * v1;
S_ui_font_UiGlyph v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f11;
tn_ks = ks; tn_ksd = 0;
f__open_flat_draw(v0, 0, t_1);
S_ui_font_Fonts * t_2 = v0->f0;
tn_arr * t_3 = t_2->f1;
int32_t t_4 = v0->f11;
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16106127543, t_5, t_3->len);
S_ui_font_FontFace * t_6 = ((S_ui_font_FontFace * *)t_3->p)[t_5];
S_ui_font_Sheet * t_7 = t_6->f11;
v1 = t_7;
tn_ks = ks; tn_ksd = 0;
S_ui_font_UiGlyph t_8 = f_white_ui_font(v1);
v2 = t_8;
int32_t t_9 = v2.f5;
int32_t t_10 = v1->f3;
int32_t t_11 = v2.f6;
int32_t t_12 = v1->f4;
S_flat_draw__White t_13 = (S_flat_draw__White){ .f0 = ((((float)t_9) + (1.5f)) / ((float)t_10)), .f1 = ((((float)t_11) + (1.5f)) / ((float)t_12)) };
return t_13;
}
static inline int64_t f__faint_flat_draw(int64_t v0, float v1) {
int64_t t_1 = tn_f2i((((float)((v0 >> (24 & 63)) & INT64_C(255))) * v1));
return ((v0 & INT64_C(16777215)) | ((int64_t)((uint64_t)t_1 << (24 & 63))));
}
static inline void f_path_point(S_flat_draw_FlatDraw * v0, float v1, float v2) {
tn_arr * t_1 = v0->f15;
int32_t t_2 = v0->f16;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(2, t_2, &t_3), 0)) tn_panic(217, 16106127551, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16106127551, t_4, t_1->len);
((float *)t_1->p)[t_4] = v1;
tn_arr * t_5 = v0->f15;
int32_t t_6 = v0->f16;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(2, t_6, &t_7), 0)) tn_panic(217, 16106127552, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 16106127552, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16106127552, t_9, t_5->len);
((float *)t_5->p)[t_9] = v2;
int32_t t_10 = v0->f16;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 16106127553, 0, 0);
v0->f16 = t_11;
}
static inline S_flat_draw__Way f__edge_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1) {
int32_t v2;
float v3;
float v4;
float v5;
int32_t t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 16106127559, 0, 0);
int32_t t_3 = v0->f16;
uint8_t t_4 = (t_2 == t_3);
switch (t_4) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_5), 0)) tn_panic(217, 16106127559, 0, 0);
t_1 = t_5;
break;
}
}
v2 = t_1;
tn_arr * t_6 = v0->f15;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(2, v2, &t_7), 0)) tn_panic(217, 16106127560, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16106127560, t_8, t_6->len);
float t_9 = ((float *)t_6->p)[t_8];
tn_arr * t_10 = v0->f15;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(2, v1, &t_11), 0)) tn_panic(217, 16106127560, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16106127560, t_12, t_10->len);
float t_13 = ((float *)t_10->p)[t_12];
v3 = (t_9 - t_13);
tn_arr * t_14 = v0->f15;
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(2, v2, &t_15), 0)) tn_panic(217, 16106127561, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, 1, &t_16), 0)) tn_panic(217, 16106127561, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16106127561, t_17, t_14->len);
float t_18 = ((float *)t_14->p)[t_17];
tn_arr * t_19 = v0->f15;
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(2, v1, &t_20), 0)) tn_panic(217, 16106127561, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 1, &t_21), 0)) tn_panic(217, 16106127561, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16106127561, t_22, t_19->len);
float t_23 = ((float *)t_19->p)[t_22];
v4 = (t_18 - t_23);
float t_24 = sqrtf(((v3 * v3) + (v4 * v4)));
v5 = t_24;
S_flat_draw__Way t_25;
uint8_t t_26 = ((uint8_t)tn_lt_f32((0.0f), v5));
switch (t_26) {
case INT64_C(1):
{
t_25 = ((S_flat_draw__Way){ .f0 = (v4 / v5), .f1 = ((- v3) / v5) });
break;
}
default: {
t_25 = ((S_flat_draw__Way){ .f0 = (0.0f), .f1 = (0.0f) });
break;
}
}
return t_25;
}
static inline S_flat_draw__Way f__out_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1) {
S_flat_draw__Way v2;
S_flat_draw__Way v3;
float v4;
int32_t t_1;
uint8_t t_2 = (v1 == 0);
switch (t_2) {
case INT64_C(1):
{
int32_t t_3 = v0->f16;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 16106127568, 0, 0);
t_1 = t_4;
break;
}
default: {
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_5), 0)) tn_panic(217, 16106127568, 0, 0);
t_1 = t_5;
break;
}
}
S_flat_draw__Way t_6 = f__edge_flat_draw(v0, t_1);
v2 = t_6;
S_flat_draw__Way t_7 = f__edge_flat_draw(v0, v1);
v3 = t_7;
float t_8 = v2.f0;
float t_9 = v3.f0;
float t_10 = v2.f1;
float t_11 = v3.f1;
float t_12 = tn_max_f32((-0.9999619f), ((t_8 * t_9) + (t_10 * t_11)));
float t_13 = tn_min_f32((1000.0f), ((1.0f) / ((1.0f) + t_12)));
v4 = t_13;
float t_14 = v2.f0;
float t_15 = v3.f0;
float t_16 = v2.f1;
float t_17 = v3.f1;
return ((S_flat_draw__Way){ .f0 = ((t_14 + t_15) * v4), .f1 = ((t_16 + t_17) * v4) });
}
static void f_fill_flat_draw(S_flat_draw_FlatDraw * v0, int64_t v1) {
int32_t v2;
S_flat_draw__White v3;
int32_t v4;
float v5;
float v6;
float v7;
int32_t v8;
S_flat_draw__Way v9;
float v10;
float v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f16;
v2 = t_1;
v0->f16 = 0;
uint8_t t_2 = (v2 < 3);
if (!t_2) {
t_2 = (((v1 >> (24 & 63)) & INT64_C(255)) == INT64_C(0));
}
if (t_2) {
return;
}
tn_ks = ks; tn_ksd = 0;
S_flat_draw__White t_3 = f__open_shape(v0);
v3 = t_3;
v0->f16 = v2;
int32_t t_4 = v0->f8;
v4 = t_4;
float t_5 = v0->f4;
v5 = ((0.5f) / t_5);
float t_6 = f_number_gpu(v1);
v6 = t_6;
float t_7 = f_number_gpu((v1 & INT64_C(16777215)));
v7 = t_7;
int32_t t_8 = v2;
int64_t t_9 = INT64_C(0) * 2;
int64_t t_10 = INT64_C(0) * 2;
int64_t t_11 = 1;
int64_t t_12 = t_10 + t_11;
{
for (v8 = 0; v8 < t_8; v8++) {
S_flat_draw__Way t_13 = f__out_flat_draw(v0, v8);
v9 = t_13;
tn_arr * t_14 = v0->f15;
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(2, v8, &t_15), 0)) tn_panic(217, 16106127586, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16106127586, t_16, t_14->len);
float t_17 = ((float *)t_14->p)[t_16];
v10 = t_17;
tn_arr * t_18 = v0->f15;
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(2, v8, &t_19), 0)) tn_panic(217, 16106127587, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 16106127587, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16106127587, t_21, t_18->len);
float t_22 = ((float *)t_18->p)[t_21];
v11 = t_22;
float t_23 = v9.f0;
float t_24 = v9.f1;
float t_25 = v3.f0;
float t_26 = v3.f1;
f__corner_flat_draw(v0, (v10 - (t_23 * v5)), (v11 - (t_24 * v5)), t_25, t_26, v6);
float t_27 = v9.f0;
float t_28 = v9.f1;
float t_29 = v3.f0;
float t_30 = v3.f1;
f__corner_flat_draw(v0, (v10 + (t_27 * v5)), (v11 + (t_28 * v5)), t_29, t_30, v7);
}

}

int32_t t_31 = v2;
{
for (v12 = 2; v12 < t_31; v12++) {
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(2, v12, &t_32), 0)) tn_panic(217, 16106127591, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v4, t_32, &t_33), 0)) tn_panic(217, 16106127591, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_mul_overflow(2, v12, &t_34), 0)) tn_panic(217, 16106127591, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v4, t_34, &t_35), 0)) tn_panic(217, 16106127591, 0, 0);
f__triangle_flat_draw(v0, v4, (t_33 - 2), t_35);
}

}

int32_t t_36 = v2;
{
for (v13 = 0; v13 < t_36; v13++) {
int32_t t_37; if (__builtin_expect(__builtin_mul_overflow(2, v13, &t_37), 0)) tn_panic(217, 16106127593, 0, 0);
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v4, t_37, &t_38), 0)) tn_panic(217, 16106127593, 0, 0);
v14 = t_38;
int32_t t_39;
uint8_t t_40 = ((v13 + 1) == v2);
switch (t_40) {
case INT64_C(1):
{
t_39 = v4;
break;
}
default: {
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v14, 2, &t_41), 0)) tn_panic(217, 16106127594, 0, 0);
t_39 = t_41;
break;
}
}
v15 = t_39;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v14, 1, &t_42), 0)) tn_panic(217, 16106127595, 0, 0);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_43), 0)) tn_panic(217, 16106127595, 0, 0);
f__triangle_flat_draw(v0, v14, t_42, t_43);
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_44), 0)) tn_panic(217, 16106127596, 0, 0);
f__triangle_flat_draw(v0, v14, t_44, v15);
}

}

v0->f16 = 0;
}
static void f__stroke_flat_draw(S_flat_draw_FlatDraw * v0, int64_t v1, float v2, float v3) {
int32_t v4;
float v5;
int64_t v6;
float v7;
S_flat_draw__White v8;
int32_t v9;
float v10;
float v11;
float v12;
float v13;
float v14;
int32_t v15;
S_flat_draw__Way v16;
float v17;
float v18;
int32_t v19;
int32_t v20;
int32_t v21;
int32_t v22;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f16;
v4 = t_1;
float t_2 = v0->f4;
v5 = ((1.0f) / t_2);
v6 = v1;
v7 = v2;
if (((uint8_t)tn_lt_f32(v2, v5))) {
float t_3 = tn_max_f32(v2, (0.0f));
float t_4 = v0->f4;
int64_t t_5 = f__faint_flat_draw(v1, (t_3 * t_4));
v6 = t_5;
v7 = v5;
}
v0->f16 = 0;
uint8_t t_6 = (v4 < 3);
if (!t_6) {
t_6 = (((v6 >> (24 & 63)) & INT64_C(255)) == INT64_C(0));
}
if (t_6) {
return;
}
tn_ks = ks; tn_ksd = 0;
S_flat_draw__White t_7 = f__open_shape(v0);
v8 = t_7;
v0->f16 = v4;
int32_t t_8 = v0->f8;
v9 = t_8;
v10 = ((0.5f) * v5);
float t_9 = f_number_gpu(v6);
v11 = t_9;
float t_10 = f_number_gpu((v6 & INT64_C(16777215)));
v12 = t_10;
float t_11 = tn_min_f32((v7 - v10), v3);
v13 = t_11;
float t_12 = tn_min_f32((v7 + v10), v3);
v14 = t_12;
int32_t t_13 = v4;
int64_t t_14 = INT64_C(0) * 2;
int64_t t_15 = INT64_C(0) * 2;
int64_t t_16 = 1;
int64_t t_17 = t_15 + t_16;
{
for (v15 = 0; v15 < t_13; v15++) {
S_flat_draw__Way t_18 = f__out_flat_draw(v0, v15);
v16 = t_18;
tn_arr * t_19 = v0->f15;
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(2, v15, &t_20), 0)) tn_panic(217, 16106127623, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16106127623, t_21, t_19->len);
float t_22 = ((float *)t_19->p)[t_21];
v17 = t_22;
tn_arr * t_23 = v0->f15;
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(2, v15, &t_24), 0)) tn_panic(217, 16106127624, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, 1, &t_25), 0)) tn_panic(217, 16106127624, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16106127624, t_26, t_23->len);
float t_27 = ((float *)t_23->p)[t_26];
v18 = t_27;
float t_28 = v16.f0;
float t_29 = v16.f1;
float t_30 = v8.f0;
float t_31 = v8.f1;
f__corner_flat_draw(v0, (v17 + (t_28 * v10)), (v18 + (t_29 * v10)), t_30, t_31, v12);
float t_32 = v16.f0;
float t_33 = v16.f1;
float t_34 = v8.f0;
float t_35 = v8.f1;
f__corner_flat_draw(v0, (v17 - (t_32 * v10)), (v18 - (t_33 * v10)), t_34, t_35, v11);
float t_36 = v16.f0;
float t_37 = v16.f1;
float t_38 = v8.f0;
float t_39 = v8.f1;
f__corner_flat_draw(v0, (v17 - (t_36 * v13)), (v18 - (t_37 * v13)), t_38, t_39, v11);
float t_40 = v16.f0;
float t_41 = v16.f1;
float t_42 = v8.f0;
float t_43 = v8.f1;
f__corner_flat_draw(v0, (v17 - (t_40 * v14)), (v18 - (t_41 * v14)), t_42, t_43, v12);
}

}

int32_t t_44 = v4;
{
for (v19 = 0; v19 < t_44; v19++) {
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(4, v19, &t_45), 0)) tn_panic(217, 16106127631, 0, 0);
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v9, t_45, &t_46), 0)) tn_panic(217, 16106127631, 0, 0);
v20 = t_46;
int32_t t_47;
uint8_t t_48 = ((v19 + 1) == v4);
switch (t_48) {
case INT64_C(1):
{
t_47 = v9;
break;
}
default: {
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v20, 4, &t_49), 0)) tn_panic(217, 16106127632, 0, 0);
t_47 = t_49;
break;
}
}
v21 = t_47;
{
for (v22 = 0; v22 < 3; v22++) {
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v20, v22, &t_50), 0)) tn_panic(217, 16106127634, 0, 0);
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_51), 0)) tn_panic(217, 16106127634, 0, 0);
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_52), 0)) tn_panic(217, 16106127634, 0, 0);
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(t_52, 1, &t_53), 0)) tn_panic(217, 16106127634, 0, 0);
f__triangle_flat_draw(v0, t_50, t_51, t_53);
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v20, v22, &t_54), 0)) tn_panic(217, 16106127635, 0, 0);
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_55), 0)) tn_panic(217, 16106127635, 0, 0);
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, 1, &t_56), 0)) tn_panic(217, 16106127635, 0, 0);
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(v20, v22, &t_57), 0)) tn_panic(217, 16106127635, 0, 0);
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(t_57, 1, &t_58), 0)) tn_panic(217, 16106127635, 0, 0);
f__triangle_flat_draw(v0, t_54, t_56, t_58);
}

}

}

}

v0->f16 = 0;
}
static inline int32_t f_sides_for(float v0) {
int32_t v1;
if ((v0 <= (0.0f))) {
return 4;
}
float t_1 = tn_min_f32((0.3f), v0);
int32_t t_2 = tn_f2i32((f_ceilf(((3.1415927f) / (f_acosf_math(((1.0f) - (t_1 / v0))))))));
v1 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_3), 0)) tn_panic(217, 16106127645, 0, 0);
int32_t t_4 = ((t_3 / 4) * 4);
int32_t t_5 = 4 > t_4 ? 4 : t_4;
int32_t t_6 = 512 < t_5 ? 512 : t_5;
return t_6;
}
static void f__round_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, int32_t v4) {
int32_t v5;
int32_t v6;
float v7;
int32_t t_1;
uint8_t t_2 = (v4 <= 0);
switch (t_2) {
case INT64_C(1):
{
float t_3 = v0->f4;
int32_t t_4 = f_sides_for((v3 * t_3));
t_1 = t_4;
break;
}
default: {
int32_t t_5 = 3 > v4 ? 3 : v4;
int32_t t_6 = 512 < t_5 ? 512 : t_5;
t_1 = t_6;
break;
}
}
v5 = t_1;
int32_t t_7 = v5;
{
for (v6 = 0; v6 < t_7; v6++) {
v7 = (((((float)v6) * (2.0f)) * (3.1415927f)) / ((float)v5));
f_path_point(v0, (v1 + ((f_cos2f(v7)) * v3)), (v2 + ((f_sin2f(v7)) * v3)));
}

}

}
static void f__box_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, float v5) {
float v6;
int32_t v7;
int32_t v8;
float v9;
float v10;
int32_t v11;
float v12;
float t_1 = (v3 - v1);
float t_2 = fabsf(t_1);
float t_3 = (v4 - v2);
float t_4 = fabsf(t_3);
float t_5 = tn_min_f32(t_2, t_4);
float t_6 = tn_min_f32(v5, ((t_5 * (0.5f)) - (1.0f)));
v6 = t_6;
float t_7 = v0->f4;
if (((v6 * t_7) < (0.25f))) {
f_path_point(v0, v1, v2);
f_path_point(v0, v3, v2);
f_path_point(v0, v3, v4);
f_path_point(v0, v1, v4);
return;
}
float t_8 = v0->f4;
int32_t t_9 = f_sides_for((v6 * t_8));
v7 = (t_9 / 4);
{
for (v8 = 0; v8 < 4; v8++) {
float t_10;
uint8_t t_11 = (v8 == 0);
if (!t_11) {
t_11 = (v8 == 3);
}
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_10 = (v1 + v6);
break;
}
default: {
t_10 = (v3 - v6);
break;
}
}
v9 = t_10;
float t_13;
uint8_t t_14 = (v8 < 2);
switch (t_14) {
case INT64_C(1):
{
t_13 = (v2 + v6);
break;
}
default: {
t_13 = (v4 - v6);
break;
}
}
v10 = t_13;
int32_t t_15 = (v7 + 1);
{
for (v11 = 0; v11 < t_15; v11++) {
v12 = (((((float)(v8 + 2)) + (((float)v11) / ((float)v7))) * (0.5f)) * (3.1415927f));
f_path_point(v0, (v9 + ((f_cos2f(v12)) * v6)), (v10 + ((f_sin2f(v12)) * v6)));
}

}

}

}

}
static inline uint8_t f__is_whole_flat_draw(S_flat_draw_FlatDraw * v0, float v1) {
float t_1 = v0->f4;
float t_2 = floorf((v1 * t_1));
float t_3 = v0->f4;
return (t_2 == (v1 * t_3));
}
static void f_rect_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, int64_t v5, float v6) {
float v7;
int64_t v8;
float v9;
float v10;
S_flat_draw__White v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v0->f4;
v7 = ((1.0f) / t_1);
v8 = v5;
v9 = v3;
v10 = v4;
if (((uint8_t)tn_lt_f32((v3 - v1), v7))) {
float t_2 = tn_max_f32((v3 - v1), (0.0f));
float t_3 = v0->f4;
int64_t t_4 = f__faint_flat_draw(v8, (t_2 * t_3));
v8 = t_4;
v9 = (v1 + v7);
}
if (((uint8_t)tn_lt_f32((v4 - v2), v7))) {
float t_5 = tn_max_f32((v4 - v2), (0.0f));
float t_6 = v0->f4;
int64_t t_7 = f__faint_flat_draw(v8, (t_5 * t_6));
v8 = t_7;
v10 = (v2 + v7);
}
if ((((v8 >> (24 & 63)) & INT64_C(255)) == INT64_C(0))) {
return;
}
float t_8 = v0->f4;
uint8_t t_9 = ((v6 * t_8) < (0.25f));
if (t_9) {
uint8_t t_10 = f__is_whole_flat_draw(v0, v1);
t_9 = t_10;
}
uint8_t t_11 = t_9;
if (t_11) {
uint8_t t_12 = f__is_whole_flat_draw(v0, v2);
t_11 = t_12;
}
uint8_t t_13 = t_11;
if (t_13) {
uint8_t t_14 = f__is_whole_flat_draw(v0, v9);
t_13 = t_14;
}
uint8_t t_15 = t_13;
if (t_15) {
uint8_t t_16 = f__is_whole_flat_draw(v0, v10);
t_15 = t_16;
}
if (t_15) {
tn_ks = ks; tn_ksd = 0;
S_flat_draw__White t_17 = f__open_shape(v0);
v11 = t_17;
float t_18 = v11.f0;
float t_19 = v11.f1;
float t_20 = v11.f0;
float t_21 = v11.f1;
float t_22 = f_number_gpu(v8);
f__four_flat_draw(v0, v1, v2, v9, v10, t_18, t_19, t_20, t_21, t_22);
return;
}
f__box_flat_draw(v0, v1, v2, v9, v10, v6);
tn_ks = ks; tn_ksd = 0;
f_fill_flat_draw(v0, v8);
}
static void f_frame_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, int64_t v5, float v6, float v7) {
float v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = tn_min_f32((v3 - v1), (v4 - v2));
v8 = (t_1 * (0.5f));
if ((v8 <= v7)) {
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(v0, v1, v2, v3, v4, v5, v6);
return;
}
f__box_flat_draw(v0, v1, v2, v3, v4, v6);
tn_ks = ks; tn_ksd = 0;
f__stroke_flat_draw(v0, v5, v7, v8);
}
static void f_disc_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, int64_t v4, int32_t v5) {
float v6;
float v7;
int64_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v0->f4;
v6 = ((0.7071067f) / t_1);
float t_2 = tn_max_f32(v3, v6);
v7 = t_2;
int64_t t_3;
uint8_t t_4 = ((uint8_t)tn_lt_f32(v3, v6));
switch (t_4) {
case INT64_C(1):
{
float t_5 = tn_max_f32(v3, (0.0f));
int64_t t_6 = f__faint_flat_draw(v4, (t_5 / v6));
t_3 = t_6;
break;
}
default: {
t_3 = v4;
break;
}
}
v8 = t_3;
f__round_flat_draw(v0, v1, v2, v7, v5);
tn_ks = ks; tn_ksd = 0;
f_fill_flat_draw(v0, v8);
}
static void f_circle_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, int64_t v4, int32_t v5, float v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v3 <= v6)) {
tn_ks = ks; tn_ksd = 0;
f_disc_flat_draw(v0, v1, v2, v3, v4, v5);
return;
}
f__round_flat_draw(v0, v1, v2, v3, v5);
int32_t t_1 = v0->f16;
tn_ks = ks; tn_ksd = 0;
f__stroke_flat_draw(v0, v4, v6, (v3 * (f_cosf_math(((3.1415927f) / ((float)t_1))))));
}
static void f_oval(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, int64_t v5, int32_t v6, float v7) {
int32_t v8;
int32_t v9;
float v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1;
uint8_t t_2 = (v6 <= 0);
switch (t_2) {
case INT64_C(1):
{
float t_3 = tn_max_f32(v3, v4);
float t_4 = v0->f4;
int32_t t_5 = f_sides_for((t_3 * t_4));
t_1 = t_5;
break;
}
default: {
int32_t t_6 = 3 > v6 ? 3 : v6;
int32_t t_7 = 512 < t_6 ? 512 : t_6;
t_1 = t_7;
break;
}
}
v8 = t_1;
int32_t t_8 = v8;
{
for (v9 = 0; v9 < t_8; v9++) {
v10 = (((((float)v9) * (2.0f)) * (3.1415927f)) / ((float)v8));
f_path_point(v0, (v1 + ((f_cos2f(v10)) * v3)), (v2 + ((f_sin2f(v10)) * v4)));
}

}

if ((v7 <= (0.0f))) {
tn_ks = ks; tn_ksd = 0;
f_fill_flat_draw(v0, v5);
} else {
float t_9 = tn_min_f32(v3, v4);
tn_ks = ks; tn_ksd = 0;
f__stroke_flat_draw(v0, v5, v7, (t_9 * (f_cosf_math(((3.1415927f) / ((float)v8))))));
}
}
static void f_arc_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, float v5, int64_t v6, int32_t v7, float v8) {
int32_t v9;
S_flat_draw__White v10;
int32_t v11;
float v12;
float v13;
float v14;
int32_t v15;
float v16;
float v17;
float v18;
float v19;
int32_t v20;
int32_t v21;
int32_t v22;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((((v6 >> (24 & 63)) & INT64_C(255)) == INT64_C(0))) {
return;
}
int32_t t_1;
uint8_t t_2 = (v7 <= 0);
switch (t_2) {
case INT64_C(1):
{
float t_3 = v0->f4;
int32_t t_4 = f_sides_for((v3 * t_3));
float t_5 = (v5 - v4);
float t_6 = fabsf(t_5);
int32_t t_7 = tn_f2i32(((((float)t_4) * t_6) / ((2.0f) * (3.1415927f))));
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 16106127743, 0, 0);
int32_t t_9 = 2 > t_8 ? 2 : t_8;
t_1 = t_9;
break;
}
default: {
int32_t t_10 = 512 < v7 ? 512 : v7;
t_1 = t_10;
break;
}
}
v9 = t_1;
tn_ks = ks; tn_ksd = 0;
S_flat_draw__White t_11 = f__open_shape(v0);
v10 = t_11;
int32_t t_12 = v0->f8;
v11 = t_12;
float t_13 = v0->f4;
v12 = ((0.5f) / t_13);
float t_14 = f_number_gpu(v6);
v13 = t_14;
float t_15 = f_number_gpu((v6 & INT64_C(16777215)));
v14 = t_15;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 16106127749, 0, 0);
int32_t t_17 = t_16;
{
for (v15 = 0; v15 < t_17; v15++) {
v16 = (v4 + (((v5 - v4) * ((float)v15)) / ((float)v9)));
v17 = (f_cos2f(v16));
v18 = (f_sin2f(v16));
v19 = ((0.5f) * v8);
float t_18 = v10.f0;
float t_19 = v10.f1;
f__corner_flat_draw(v0, (v1 + (v17 * ((v3 + v19) + v12))), (v2 + (v18 * ((v3 + v19) + v12))), t_18, t_19, v14);
float t_20 = v10.f0;
float t_21 = v10.f1;
f__corner_flat_draw(v0, (v1 + (v17 * ((v3 + v19) - v12))), (v2 + (v18 * ((v3 + v19) - v12))), t_20, t_21, v13);
float t_22 = v10.f0;
float t_23 = v10.f1;
f__corner_flat_draw(v0, (v1 + (v17 * ((v3 - v19) + v12))), (v2 + (v18 * ((v3 - v19) + v12))), t_22, t_23, v13);
float t_24 = v10.f0;
float t_25 = v10.f1;
f__corner_flat_draw(v0, (v1 + (v17 * ((v3 - v19) - v12))), (v2 + (v18 * ((v3 - v19) - v12))), t_24, t_25, v14);
}

}

int32_t t_26 = v9;
{
for (v20 = 0; v20 < t_26; v20++) {
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(4, v20, &t_27), 0)) tn_panic(217, 16106127760, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v11, t_27, &t_28), 0)) tn_panic(217, 16106127760, 0, 0);
v21 = t_28;
{
for (v22 = 0; v22 < 3; v22++) {
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_29), 0)) tn_panic(217, 16106127762, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_30), 0)) tn_panic(217, 16106127762, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, 4, &t_31), 0)) tn_panic(217, 16106127762, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_32), 0)) tn_panic(217, 16106127762, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 5, &t_33), 0)) tn_panic(217, 16106127762, 0, 0);
f__triangle_flat_draw(v0, t_29, t_31, t_33);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_34), 0)) tn_panic(217, 16106127763, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_35), 0)) tn_panic(217, 16106127763, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(t_35, 5, &t_36), 0)) tn_panic(217, 16106127763, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v21, v22, &t_37), 0)) tn_panic(217, 16106127763, 0, 0);
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_37, 1, &t_38), 0)) tn_panic(217, 16106127763, 0, 0);
f__triangle_flat_draw(v0, t_34, t_36, t_38);
}

}

}

}

}
static void f_line_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, int64_t v5, float v6) {
float v7;
int64_t v8;
float v9;
float v10;
float v11;
float v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v0->f4;
v7 = ((1.0f) / t_1);
int64_t t_2;
uint8_t t_3 = ((uint8_t)tn_lt_f32(v6, v7));
switch (t_3) {
case INT64_C(1):
{
float t_4 = tn_max_f32(v6, (0.0f));
float t_5 = v0->f4;
int64_t t_6 = f__faint_flat_draw(v5, (t_4 * t_5));
t_2 = t_6;
break;
}
default: {
t_2 = v5;
break;
}
}
v8 = t_2;
float t_7 = sqrtf((((v3 - v1) * (v3 - v1)) + ((v4 - v2) * (v4 - v2))));
v9 = t_7;
if ((v9 <= (0.0f))) {
return;
}
float t_8 = tn_max_f32(v6, v7);
v10 = (((0.5f) * t_8) / v9);
v11 = ((v2 - v4) * v10);
v12 = ((v3 - v1) * v10);
f_path_point(v0, (v1 - v11), (v2 - v12));
f_path_point(v0, (v3 - v11), (v4 - v12));
f_path_point(v0, (v3 + v11), (v4 + v12));
f_path_point(v0, (v1 + v11), (v2 + v12));
tn_ks = ks; tn_ksd = 0;
f_fill_flat_draw(v0, v8);
}
static void f_polygon(S_flat_draw_FlatDraw * v0, tn_arr * v1, int32_t v2, int64_t v3) {
int32_t v4;
float v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = 4 < v2 ? 4 : v2;
v4 = t_1;
v5 = (0.0f);
int32_t t_2 = v4;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t t_4 = INT64_C(0) * 2;
int64_t t_5 = INT64_C(0) * 2;
int64_t t_6 = 1;
int64_t t_7 = t_5 + t_6;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_4, (int64_t)(0) * 2, ((int64_t)(t_2) - 1) * 2 + 1, l_3) && tn_fits(t_7, (int64_t)(0) * 2, ((int64_t)(t_2) - 1) * 2 + 1, l_3), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) {
int32_t t_8;
uint8_t t_9 = ((v6 + 1) == v4);
switch (t_9) {
case INT64_C(1):
{
t_8 = 0;
break;
}
default: {
t_8 = (v6 + 1);
break;
}
}
v7 = t_8;
float t_10 = ((float *)d_3)[((int64_t)2 * (int64_t)v6)];
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(2, v7, &t_11), 0)) tn_panic(217, 16106127789, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 16106127789, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 16106127789, t_13, l_3);
float t_14 = ((float *)d_3)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(2, v7, &t_15), 0)) tn_panic(217, 16106127789, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 16106127789, t_16, l_3);
float t_17 = ((float *)d_3)[t_16];
float t_18 = ((float *)d_3)[(((int64_t)2 * (int64_t)v6) + (int64_t)1)];
v5 = (v5 + ((t_10 * t_14) - (t_17 * t_18)));
}
} else {
for (v6 = 0; v6 < t_2; v6++) {
int32_t t_19;
uint8_t t_20 = ((v6 + 1) == v4);
switch (t_20) {
case INT64_C(1):
{
t_19 = 0;
break;
}
default: {
t_19 = (v6 + 1);
break;
}
}
v7 = t_19;
int64_t t_21 = ((int64_t)2 * (int64_t)v6);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_3, 0)) tn_panic(1, 16106127789, t_21, l_3);
float t_22 = ((float *)d_3)[t_21];
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(2, v7, &t_23), 0)) tn_panic(217, 16106127789, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 16106127789, 0, 0);
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_3, 0)) tn_panic(1, 16106127789, t_25, l_3);
float t_26 = ((float *)d_3)[t_25];
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(2, v7, &t_27), 0)) tn_panic(217, 16106127789, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_3, 0)) tn_panic(1, 16106127789, t_28, l_3);
float t_29 = ((float *)d_3)[t_28];
int64_t t_30 = (((int64_t)2 * (int64_t)v6) + (int64_t)1);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_3, 0)) tn_panic(1, 16106127789, t_30, l_3);
float t_31 = ((float *)d_3)[t_30];
v5 = (v5 + ((t_22 * t_26) - (t_29 * t_31)));
}

}

int32_t t_32 = v4;
int64_t l_33 = v1->len; void *d_33 = (void *)v1->p;
{
for (v8 = 0; v8 < t_32; v8++) {
int32_t t_34;
uint8_t t_35 = ((uint8_t)tn_lt_f32(v5, (0.0f)));
switch (t_35) {
case INT64_C(1):
{
int32_t t_36; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_36), 0)) tn_panic(217, 16106127792, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_sub_overflow(t_36, v8, &t_37), 0)) tn_panic(217, 16106127792, 0, 0);
t_34 = t_37;
break;
}
default: {
t_34 = v8;
break;
}
}
v9 = t_34;
int32_t t_38; if (__builtin_expect(__builtin_mul_overflow(2, v9, &t_38), 0)) tn_panic(217, 16106127793, 0, 0);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_33, 0)) tn_panic(1, 16106127793, t_39, l_33);
float t_40 = ((float *)d_33)[t_39];
int32_t t_41; if (__builtin_expect(__builtin_mul_overflow(2, v9, &t_41), 0)) tn_panic(217, 16106127793, 0, 0);
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(t_41, 1, &t_42), 0)) tn_panic(217, 16106127793, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_33, 0)) tn_panic(1, 16106127793, t_43, l_33);
float t_44 = ((float *)d_33)[t_43];
f_path_point(v0, t_40, t_44);
}

}

tn_ks = ks; tn_ksd = 0;
f_fill_flat_draw(v0, v3);
}
static void f_image_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8, float v9, int64_t v10) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = (v1 == 0);
if (!t_1) {
t_1 = (((v10 >> (24 & 63)) & INT64_C(255)) == INT64_C(0));
}
if (t_1) {
return;
}
tn_ks = ks; tn_ksd = 0;
f__open_flat_draw(v0, v1, (-1));
float t_2 = f_number_gpu(v10);
f__four_flat_draw(v0, v2, v3, v4, v5, v6, v7, v8, v9, t_2);
}
static void f_triangles_flat_draw(S_flat_draw_FlatDraw * v0, int32_t v1, void * v2, int32_t v3, float v4, float v5) {
int32_t v6;
S_flat_draw__White v7;
int32_t v8;
int32_t v9;
int32_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = (4 * 5);
int32_t t_2 = (v3 / t_1);
v6 = ((t_2 / 3) * 3);
if ((v6 == 0)) {
return;
}
v7 = ((S_flat_draw__White){ .f0 = (0.0f), .f1 = (0.0f) });
if ((v1 == 0)) {
tn_ks = ks; tn_ksd = 0;
S_flat_draw__White t_3 = f__open_shape(v0);
v7 = t_3;
} else {
tn_ks = ks; tn_ksd = 0;
f__open_flat_draw(v0, v1, (-1));
}
int32_t t_4 = v0->f8;
v8 = t_4;
tn_arr * t_5 = v0->f5;
void * t_6 = f_inside_floats(t_5, ((INT64_C(4) * INT64_C(5)) * ((int64_t)v8)));
f_copy_gpu(t_6, v2, ((INT64_C(4) * INT64_C(5)) * ((int64_t)v6)));
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v8, v6, &t_7), 0)) tn_panic(217, 16106127814, 0, 0);
int32_t t_8 = t_7;
int64_t t_9 = INT64_C(0) * 5;
tn_arr *r_10 = v0->f5; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
int64_t t_11 = INT64_C(0) * 5;
int64_t t_12 = 1;
int64_t t_13 = t_11 + t_12;
tn_arr *r_14 = v0->f5; int64_t l_14 = r_14 ? r_14->len : 0; void *d_14 = r_14 ? r_14->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_9, (int64_t)(v8) * 5, ((int64_t)(t_8) - 1) * 5 + 1) && tn_fits(t_9, (int64_t)(v8) * 5, ((int64_t)(t_8) - 1) * 5 + 1, l_10) && tn_fits_int(t_11, (int64_t)(v8) * 5, ((int64_t)(t_8) - 1) * 5 + 1) && tn_fits_int(t_13, (int64_t)(v8) * 5, ((int64_t)(t_8) - 1) * 5 + 1) && tn_fits(t_13, (int64_t)(v8) * 5, ((int64_t)(t_8) - 1) * 5 + 1, l_14), 1), 1, 1.0)) {
for (v9 = v8; v9 < t_8; v9++) {
int64_t t_15 = ((int64_t)5 * (int64_t)v9);
float t_16 = ((float *)d_10)[t_15];
((float *)d_10)[t_15] = (t_16 + v4);
int64_t t_17 = (((int64_t)5 * (int64_t)v9) + (int64_t)1);
float t_18 = ((float *)d_14)[t_17];
((float *)d_14)[t_17] = (t_18 + v5);
if ((v1 == 0)) {
tn_arr * t_19 = v0->f5;
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(5, v9, &t_20), 0)) tn_panic(217, 16106127818, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 2, &t_21), 0)) tn_panic(217, 16106127818, 0, 0);
int64_t t_22 = (int64_t)t_21;
float t_23 = v7.f0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16106127818, t_22, t_19->len);
((float *)t_19->p)[t_22] = t_23;
tn_arr * t_24 = v0->f5;
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(5, v9, &t_25), 0)) tn_panic(217, 16106127819, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, 3, &t_26), 0)) tn_panic(217, 16106127819, 0, 0);
int64_t t_27 = (int64_t)t_26;
float t_28 = v7.f1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16106127819, t_27, t_24->len);
((float *)t_24->p)[t_27] = t_28;
}
}
} else {
for (v9 = v8; v9 < t_8; v9++) {
tn_arr * t_29 = v0->f5;
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(5, v9, &t_30), 0)) tn_panic(217, 16106127815, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16106127815, t_31, t_29->len);
float t_32 = ((float *)t_29->p)[t_31];
((float *)t_29->p)[t_31] = (t_32 + v4);
tn_arr * t_33 = v0->f5;
int32_t t_34; if (__builtin_expect(__builtin_mul_overflow(5, v9, &t_34), 0)) tn_panic(217, 16106127816, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, 1, &t_35), 0)) tn_panic(217, 16106127816, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16106127816, t_36, t_33->len);
float t_37 = ((float *)t_33->p)[t_36];
((float *)t_33->p)[t_36] = (t_37 + v5);
if ((v1 == 0)) {
tn_arr * t_38 = v0->f5;
int32_t t_39; if (__builtin_expect(__builtin_mul_overflow(5, v9, &t_39), 0)) tn_panic(217, 16106127818, 0, 0);
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, 2, &t_40), 0)) tn_panic(217, 16106127818, 0, 0);
int64_t t_41 = (int64_t)t_40;
float t_42 = v7.f0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16106127818, t_41, t_38->len);
((float *)t_38->p)[t_41] = t_42;
tn_arr * t_43 = v0->f5;
int32_t t_44; if (__builtin_expect(__builtin_mul_overflow(5, v9, &t_44), 0)) tn_panic(217, 16106127819, 0, 0);
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(t_44, 3, &t_45), 0)) tn_panic(217, 16106127819, 0, 0);
int64_t t_46 = (int64_t)t_45;
float t_47 = v7.f1;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16106127819, t_46, t_43->len);
((float *)t_43->p)[t_46] = t_47;
}
}

}

int32_t t_48 = v0->f8;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(t_48, v6, &t_49), 0)) tn_panic(217, 16106127822, 0, 0);
v0->f8 = t_49;
int32_t t_50 = (v6 / 3);
{
for (v10 = 0; v10 < t_50; v10++) {
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(v8, (3 * v10), &t_51), 0)) tn_panic(217, 16106127823, 0, 0);
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v8, (3 * v10), &t_52), 0)) tn_panic(217, 16106127823, 0, 0);
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(t_52, 1, &t_53), 0)) tn_panic(217, 16106127823, 0, 0);
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v8, (3 * v10), &t_54), 0)) tn_panic(217, 16106127823, 0, 0);
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(t_54, 2, &t_55), 0)) tn_panic(217, 16106127823, 0, 0);
f__triangle_flat_draw(v0, t_51, t_53, t_55);
}

}

}
static inline int32_t f__face_flat_draw(S_flat_draw_FlatDraw * v0, float v1) {
int32_t v2;
S_ui_font_Fonts * t_1 = v0->f0;
float t_2 = v0->f4;
int32_t t_3 = tn_f2i32((f_roundf_math((v1 * t_2))));
int32_t t_4 = 4 > t_3 ? 4 : t_3;
int32_t t_5 = 256 < t_4 ? 256 : t_4;
int32_t t_6 = f_high_face(t_1, t_5);
v2 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
for (;;) { tn_release(m_7); tn_del_round(dr_8);
tn_arr * t_9 = v0->f12;
int32_t t_10 = t_9->len;
if (!(t_10 <= v2)) break;
S_ui_font_Fonts * t_11 = v0->f0;
tn_arr * t_12 = t_11->f1;
tn_arr * t_13 = v0->f12;
int32_t t_14 = t_13->len;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16106127831, t_15, t_12->len);
S_ui_font_FontFace * t_16 = ((S_ui_font_FontFace * *)t_12->p)[t_15];
S_ui_font_Sheet * t_17 = t_16->f11;
tn_ks = &sv0; tn_ksd = 0;
S_ui_font_UiGlyph t_18 = f_white_ui_font(t_17);
tn_arr * t_19 = v0->f12;
S_ui_font_Fonts * t_20 = v0->f0;
tn_arr * t_21 = t_20->f1;
tn_arr * t_22 = v0->f12;
int32_t t_23 = t_22->len;
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16106127832, t_24, t_21->len);
S_ui_font_FontFace * t_25 = ((S_ui_font_FontFace * *)t_21->p)[t_24];
S_ui_font_Sheet * t_26 = t_25->f11;
int32_t t_27 = t_26->f4;
tn_del_alive(t_19, 0, 16106127832);
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow_in(t_19, 4, &sv0);
((int32_t *)t_19->p)[t_19->len++] = t_27;
tn_arr * t_28 = v0->f18;
tn_del_alive(t_28, 0, 16106127833);
if (__builtin_expect(t_28->len == t_28->cap, 0)) tn_grow_in(t_28, 4, &sv0);
((int32_t *)t_28->p)[t_28->len++] = 0;
tn_arr * t_29 = v0->f19;
tn_del_alive(t_29, 0, 16106127834);
if (__builtin_expect(t_29->len == t_29->cap, 0)) tn_grow_in(t_29, 4, &sv0);
((int32_t *)t_29->p)[t_29->len++] = 0;
}
tn_release(m_7); tn_del_round(dr_8);
tn_side_exit(&sv0); tn_del_out(dr_8);
return v2;
}
static inline int32_t f__is_known_flat_draw(S_flat_draw_FlatDraw * v0, float v1) {
int32_t v2;
int32_t v3;
float t_1 = v0->f4;
int32_t t_2 = tn_f2i32((f_roundf_math((v1 * t_1))));
int32_t t_3 = 4 > t_2 ? 4 : t_2;
int32_t t_4 = 256 < t_3 ? 256 : t_3;
v2 = (- t_4);
tn_arr * t_5 = v0->f12;
int32_t t_6 = t_5->len;
int32_t t_7 = t_6;
{
for (v3 = 0; v3 < t_7; v3++) {
S_ui_font_Fonts * t_8 = v0->f0;
tn_arr * t_9 = t_8->f1;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16106127841, t_10, t_9->len);
S_ui_font_FontFace * t_11 = ((S_ui_font_FontFace * *)t_9->p)[t_10];
int32_t t_12 = t_11->f1;
if ((t_12 == v2)) {
return v3;
}
}

}

return (-1);
}
static inline uint8_t f__has_all(S_flat_draw_FlatDraw * v0, int32_t v1, tn_arr * v2) {
S_ui_font_Sheet * v3;
int32_t v4;
S_ui_font_Fonts * t_1 = v0->f0;
tn_arr * t_2 = t_1->f1;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16106127846, t_3, t_2->len);
S_ui_font_FontFace * t_4 = ((S_ui_font_FontFace * *)t_2->p)[t_3];
S_ui_font_Sheet * t_5 = t_4->f11;
v3 = t_5;
tn_arr * t_6 = v2;
int32_t t_7 = t_6->len;
for (int64_t it_6 = 0; it_6 < t_7; it_6++) {
v4 = ((int32_t *)t_6->p)[it_6];
uint8_t t_8 = f_is_there_ui_font(v3, v4);
if ((!t_8)) {
return 0;
}
}


return 1;
}
static void f_prepare_flat_draw(S_flat_draw_FlatDraw * v0, float v1, void * v2, int32_t v3) {
uint8_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
S_ui_font_Sheet * v9;
float v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
v4 = 0;
char *m_1 = tn_mark();
int64_t dr_2 = tn_del_in();
{
for (v5 = 0; v5 < 1; v5++) { tn_release(m_1); tn_del_round(dr_2);
int32_t t_3 = f__is_known_flat_draw(v0, v1);
v6 = t_3;
uint8_t t_4 = (v6 >= 0);
if (t_4) {
tn_arr * t_5 = f_bytes_at(v2, v3);
tn_arr * t_6 = f_line_of(t_5);
uint8_t t_7 = f__has_all(v0, v6, t_6);
t_4 = t_7;
}
v4 = t_4;
}
tn_release(m_1); tn_del_round(dr_2);
}
 tn_del_out(dr_2);
if (v4) {
return;
}
int32_t t_8 = f__face_flat_draw(v0, v1);
v7 = t_8;
tn_arr * t_9 = f_bytes_at(v2, v3);
tn_arr * t_10 = f_line_of(t_9);
tn_arr * t_11 = t_10;
for (int64_t it_11 = 0; it_11 < t_11->len; it_11++) {
v8 = ((int32_t *)t_11->p)[it_11];
S_ui_font_Fonts * t_12 = v0->f0;
S_ui_font_Fonts * t_13 = v0->f0;
tn_arr * t_14 = t_13->f1;
int64_t t_15 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16106127860, t_15, t_14->len);
S_ui_font_FontFace * t_16 = ((S_ui_font_FontFace * *)t_14->p)[t_15];
S_ui_font_UiGlyph t_17 = f_glyph_ui_font(t_12, t_16, v8);
}


S_ui_font_Fonts * t_18 = v0->f0;
tn_arr * t_19 = t_18->f1;
int64_t t_20 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16106127861, t_20, t_19->len);
S_ui_font_FontFace * t_21 = ((S_ui_font_FontFace * *)t_19->p)[t_20];
S_ui_font_Sheet * t_22 = t_21->f11;
v9 = t_22;
int32_t t_23 = v9->f4;
tn_arr * t_24 = v0->f12;
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16106127862, t_25, t_24->len);
int32_t t_26 = ((int32_t *)t_24->p)[t_25];
if ((t_23 == t_26)) {
return;
}
tn_arr * t_27 = v0->f12;
int64_t t_28 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16106127863, t_28, t_27->len);
int32_t t_29 = ((int32_t *)t_27->p)[t_28];
int32_t t_30 = v9->f4;
v10 = (((float)t_29) / ((float)t_30));
tn_arr * t_31 = v0->f12;
int64_t t_32 = (int64_t)v7;
int32_t t_33 = v9->f4;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16106127864, t_32, t_31->len);
((int32_t *)t_31->p)[t_32] = t_33;
int32_t t_34 = v0->f10;
int32_t t_35 = t_34;
{
for (v11 = 0; v11 < t_35; v11++) {
tn_arr * t_36 = v0->f7;
int64_t t_37 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16106127866, t_37, t_36->len);
int32_t t_38 = ((S_flat_draw__Run *)t_36->p)[t_37].f1;
if ((t_38 != v7)) {
continue;
}
tn_arr * t_39 = v0->f6;
tn_arr * t_40 = v0->f7;
int64_t t_41 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16106127868, t_41, t_40->len);
int32_t t_42 = ((S_flat_draw__Run *)t_40->p)[t_41].f2;
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16106127868, t_43, t_39->len);
int32_t t_44 = ((int32_t *)t_39->p)[t_43];
v12 = t_44;
int32_t t_45;
int32_t t_46 = v0->f10;
uint8_t t_47 = ((v11 + 1) == t_46);
switch (t_47) {
case INT64_C(1):
{
int32_t t_48 = v0->f8;
t_45 = t_48;
break;
}
default: {
tn_arr * t_49 = v0->f6;
tn_arr * t_50 = v0->f7;
int64_t t_51 = ((int64_t)v11 + (int64_t)1);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 16106127869, t_51, t_50->len);
int32_t t_52 = ((S_flat_draw__Run *)t_50->p)[t_51].f2;
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16106127869, t_53, t_49->len);
int32_t t_54 = ((int32_t *)t_49->p)[t_53];
t_45 = t_54;
break;
}
}
v13 = t_45;
int32_t t_55 = v13;
int64_t t_56 = INT64_C(0) * 5;
int64_t t_57 = 3;
int64_t t_58 = t_56 + t_57;
tn_arr *r_59 = v0->f5; int64_t l_59 = r_59 ? r_59->len : 0; void *d_59 = r_59 ? r_59->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_56, (int64_t)(v12) * 5, ((int64_t)(t_55) - 1) * 5 + 1) && tn_fits_int(t_58, (int64_t)(v12) * 5, ((int64_t)(t_55) - 1) * 5 + 1) && tn_fits(t_58, (int64_t)(v12) * 5, ((int64_t)(t_55) - 1) * 5 + 1, l_59), 1), 1, 1.0)) {
for (v14 = v12; v14 < t_55; v14++) {
int64_t t_60 = (((int64_t)5 * (int64_t)v14) + (int64_t)3);
float t_61 = ((float *)d_59)[t_60];
((float *)d_59)[t_60] = (t_61 * v10);
}
} else {
for (v14 = v12; v14 < t_55; v14++) {
tn_arr * t_62 = v0->f5;
int32_t t_63; if (__builtin_expect(__builtin_mul_overflow(5, v14, &t_63), 0)) tn_panic(217, 16106127870, 0, 0);
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(t_63, 3, &t_64), 0)) tn_panic(217, 16106127870, 0, 0);
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16106127870, t_65, t_62->len);
float t_66 = ((float *)t_62->p)[t_65];
((float *)t_62->p)[t_65] = (t_66 * v10);
}

}

}

}

}
static inline S_flat_draw__Line f__next_line(S_ui_font_FontFace * v0, tn_arr * v1, int32_t v2, float v3, float v4) {
float v5;
S_flat_draw__Line v6;
int32_t v7;
int32_t v8;
v5 = (0.0f);
v6 = ((S_flat_draw__Line){ .f0 = (-1), .f1 = 0, .f2 = (0.0f) });
int32_t t_1 = v1->len;
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v2, t_2, l_3), 1), 1, 1.0)) {
for (v7 = v2; v7 < t_2; v7++) {
int32_t t_4 = ((int32_t *)d_3)[(int64_t)v7];
v8 = t_4;
if ((v8 == 10)) {
return ((S_flat_draw__Line){ .f0 = v7, .f1 = (v7 + 1), .f2 = v5 });
}
if ((v8 == 13)) {
continue;
}
if ((v8 == 32)) {
v6 = ((S_flat_draw__Line){ .f0 = v7, .f1 = (v7 + 1), .f2 = v5 });
}
S_ui_font_Sheet * t_5 = v0->f11;
S_ui_font_UiGlyph t_6 = f_there_ui_font(t_5, v8);
float t_7 = t_6.f0;
v5 = (v5 + (t_7 * v3));
uint8_t t_8 = ((uint8_t)tn_lt_f32((0.0f), v4));
if (t_8) {
t_8 = ((uint8_t)tn_lt_f32(v4, v5));
}
uint8_t t_9 = t_8;
if (t_9) {
t_9 = (v7 > v2);
}
uint8_t t_10 = t_9;
if (t_10) {
t_10 = (v8 != 32);
}
if (t_10) {
S_flat_draw__Line t_11;
int32_t t_12 = v6.f0;
uint8_t t_13 = (t_12 >= 0);
switch (t_13) {
case INT64_C(1):
{
t_11 = v6;
break;
}
default: {
S_ui_font_Sheet * t_14 = v0->f11;
S_ui_font_UiGlyph t_15 = f_there_ui_font(t_14, v8);
float t_16 = t_15.f0;
t_11 = ((S_flat_draw__Line){ .f0 = v7, .f1 = v7, .f2 = (v5 - (t_16 * v3)) });
break;
}
}
return t_11;
}
}
} else {
for (v7 = v2; v7 < t_2; v7++) {
int64_t t_17 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 16106127884, t_17, l_3);
int32_t t_18 = ((int32_t *)d_3)[t_17];
v8 = t_18;
if ((v8 == 10)) {
return ((S_flat_draw__Line){ .f0 = v7, .f1 = (v7 + 1), .f2 = v5 });
}
if ((v8 == 13)) {
continue;
}
if ((v8 == 32)) {
v6 = ((S_flat_draw__Line){ .f0 = v7, .f1 = (v7 + 1), .f2 = v5 });
}
S_ui_font_Sheet * t_19 = v0->f11;
S_ui_font_UiGlyph t_20 = f_there_ui_font(t_19, v8);
float t_21 = t_20.f0;
v5 = (v5 + (t_21 * v3));
uint8_t t_22 = ((uint8_t)tn_lt_f32((0.0f), v4));
if (t_22) {
t_22 = ((uint8_t)tn_lt_f32(v4, v5));
}
uint8_t t_23 = t_22;
if (t_23) {
t_23 = (v7 > v2);
}
uint8_t t_24 = t_23;
if (t_24) {
t_24 = (v8 != 32);
}
if (t_24) {
S_flat_draw__Line t_25;
int32_t t_26 = v6.f0;
uint8_t t_27 = (t_26 >= 0);
switch (t_27) {
case INT64_C(1):
{
t_25 = v6;
break;
}
default: {
S_ui_font_Sheet * t_28 = v0->f11;
S_ui_font_UiGlyph t_29 = f_there_ui_font(t_28, v8);
float t_30 = t_29.f0;
t_25 = ((S_flat_draw__Line){ .f0 = v7, .f1 = v7, .f2 = (v5 - (t_30 * v3)) });
break;
}
}
return t_25;
}
}

}

int32_t t_31 = v1->len;
int32_t t_32 = v1->len;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 16106127891, 0, 0);
return ((S_flat_draw__Line){ .f0 = t_31, .f1 = t_33, .f2 = v5 });
}
static inline S_flat_draw_TextSize f_text_size(S_flat_draw_FlatDraw * v0, float v1, float v2, tn_arr * v3) {
S_ui_font_FontFace * v4;
tn_arr * v5;
S_flat_draw_TextSize v6;
int32_t v7;
S_flat_draw__Line v8;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_ui_font_Fonts * t_2 = v0->f0;
tn_arr * t_3 = t_2->f1;
int32_t t_4 = f__is_known_flat_draw(v0, v1);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16106127896, t_5, t_3->len);
S_ui_font_FontFace * t_6 = ((S_ui_font_FontFace * *)t_3->p)[t_5];
v4 = t_6;
tn_arr * t_7 = f_line_of(v3);
v5 = t_7;
v6 = ((S_flat_draw_TextSize){ .f0 = (0.0f), .f1 = (0.0f) });
v7 = 0;
for (;;) {
int32_t t_8 = v5->len;
if (!(v7 <= t_8)) break;
int32_t t_9 = v4->f1;
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(0, t_9, &t_10), 0)) tn_panic(217, 16106127901, 0, 0);
S_flat_draw__Line t_11 = f__next_line(v4, v5, v7, (v1 / ((float)t_10)), v2);
v8 = t_11;
float t_12 = v6.f0;
float t_13 = v8.f2;
float t_14 = tn_max_f32(t_12, t_13);
v6.f0 = t_14;
float t_15 = v6.f1;
v6.f1 = (t_15 + v1);
int32_t t_16 = v8.f1;
v7 = t_16;
}


S_flat_draw_TextSize t_17 = v6;
tn_release(mark); tn_del_out(dr_1); return t_17;
}
static void f_letters_flat_draw(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4, int64_t v5, tn_arr * v6) {
int32_t v7;
S_ui_font_FontFace * v8;
tn_arr * v9;
S_ui_font_Sheet * v10;
float v11;
float v12;
float v13;
float v14;
float v15;
float v16;
int32_t v17;
S_flat_draw__Line v18;
float v19;
int32_t v20;
S_ui_font_UiGlyph v21;
float v22;
float v23;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = (((v5 >> (24 & 63)) & INT64_C(255)) == INT64_C(0));
if (!t_1) {
int32_t t_2 = v6->len;
t_1 = (t_2 == 0);
}
if (t_1) {
return;
}
int32_t t_3 = f__is_known_flat_draw(v0, v1);
v7 = t_3;
S_ui_font_Fonts * t_4 = v0->f0;
tn_arr * t_5 = t_4->f1;
int64_t t_6 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16106127913, t_6, t_5->len);
S_ui_font_FontFace * t_7 = ((S_ui_font_FontFace * *)t_5->p)[t_6];
v8 = t_7;
tn_arr * t_8 = f_line_of(v6);
v9 = t_8;
v0->f11 = v7;
tn_ks = ks; tn_ksd = 0;
f__open_flat_draw(v0, 0, v7);
S_ui_font_Sheet * t_9 = v8->f11;
v10 = t_9;
int32_t t_10 = v8->f1;
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(0, t_10, &t_11), 0)) tn_panic(217, 16106127918, 0, 0);
v11 = (v1 / ((float)t_11));
float t_12 = v0->f4;
float t_13 = floorf((v2 * t_12));
float t_14 = v0->f4;
v12 = (t_13 / t_14);
float t_15 = v0->f4;
float t_16 = floorf((v3 * t_15));
float t_17 = v0->f4;
float t_18 = v8->f5;
v13 = ((t_16 / t_17) + ((f_ceilf(t_18)) * v11));
int32_t t_19 = v10->f3;
v14 = ((1.0f) / ((float)t_19));
int32_t t_20 = v10->f4;
v15 = ((1.0f) / ((float)t_20));
float t_21 = f_number_gpu(v5);
v16 = t_21;
v17 = 0;
int64_t l_22 = v9->len; void *d_22 = (void *)v9->p;
for (;;) {
int32_t t_23 = v9->len;
if (!(v17 <= t_23)) break;
S_flat_draw__Line t_24 = f__next_line(v8, v9, v17, v11, v4);
v18 = t_24;
v19 = v12;
int32_t t_25 = v18.f0;
int32_t t_26 = t_25;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v17, t_26, l_22), 1), 1, 1.0)) {
for (v20 = v17; v20 < t_26; v20++) {
int32_t t_27 = ((int32_t *)d_22)[(int64_t)v20];
if ((t_27 == 13)) {
continue;
}
int32_t t_28 = ((int32_t *)d_22)[(int64_t)v20];
S_ui_font_UiGlyph t_29 = f_there_ui_font(v10, t_28);
v21 = t_29;
int32_t t_30 = v21.f3;
if ((t_30 > 0)) {
int32_t t_31 = v21.f1;
v22 = (v19 + (((float)t_31) * v11));
int32_t t_32 = v21.f2;
v23 = (v13 + (((float)t_32) * v11));
int32_t t_33 = v21.f3;
int32_t t_34 = v21.f4;
int32_t t_35 = v21.f5;
int32_t t_36 = v21.f6;
int32_t t_37 = v21.f5;
int32_t t_38 = v21.f3;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_37, t_38, &t_39), 0)) tn_panic(217, 16106127934, 0, 0);
int32_t t_40 = v21.f6;
int32_t t_41 = v21.f4;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(t_40, t_41, &t_42), 0)) tn_panic(217, 16106127934, 0, 0);
f__four_flat_draw(v0, v22, v23, (v22 + (((float)t_33) * v11)), (v23 + (((float)t_34) * v11)), (((float)t_35) * v14), (((float)t_36) * v15), (((float)t_39) * v14), (((float)t_42) * v15), v16);
}
float t_43 = v21.f0;
v19 = (v19 + (t_43 * v11));
}
} else {
for (v20 = v17; v20 < t_26; v20++) {
int64_t t_44 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_22, 0)) tn_panic(1, 16106127929, t_44, l_22);
int32_t t_45 = ((int32_t *)d_22)[t_44];
if ((t_45 == 13)) {
continue;
}
int64_t t_46 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_22, 0)) tn_panic(1, 16106127930, t_46, l_22);
int32_t t_47 = ((int32_t *)d_22)[t_46];
S_ui_font_UiGlyph t_48 = f_there_ui_font(v10, t_47);
v21 = t_48;
int32_t t_49 = v21.f3;
if ((t_49 > 0)) {
int32_t t_50 = v21.f1;
v22 = (v19 + (((float)t_50) * v11));
int32_t t_51 = v21.f2;
v23 = (v13 + (((float)t_51) * v11));
int32_t t_52 = v21.f3;
int32_t t_53 = v21.f4;
int32_t t_54 = v21.f5;
int32_t t_55 = v21.f6;
int32_t t_56 = v21.f5;
int32_t t_57 = v21.f3;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(t_56, t_57, &t_58), 0)) tn_panic(217, 16106127934, 0, 0);
int32_t t_59 = v21.f6;
int32_t t_60 = v21.f4;
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(t_59, t_60, &t_61), 0)) tn_panic(217, 16106127934, 0, 0);
f__four_flat_draw(v0, v22, v23, (v22 + (((float)t_52) * v11)), (v23 + (((float)t_53) * v11)), (((float)t_54) * v14), (((float)t_55) * v15), (((float)t_58) * v14), (((float)t_61) * v15), v16);
}
float t_62 = v21.f0;
v19 = (v19 + (t_62 * v11));
}

}

v13 = (v13 + v1);
int32_t t_63 = v18.f1;
v17 = t_63;
}


}
static void f_open_panel(S_flat_draw_FlatDraw * v0, float v1, float v2, float v3, float v4) {
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f8;
v5 = t_1;
int64_t t_2 = tn_f2i(((v3 * (255.0f)) + (0.5f)));
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(v0, v1, v2, (v1 + (100.0f)), (v2 + (100.0f)), (INT64_C(2500134) | ((int64_t)((uint64_t)t_2 << (24 & 63)))), (6.0f));
int32_t t_3 = v0->f8;
v0->f17 = ((S_flat_draw_Panel){ .f0 = v1, .f1 = v2, .f2 = v4, .f3 = v5, .f4 = t_3, .f5 = (0.0f), .f6 = (0.0f) });
}
static void f_add_row(S_flat_draw_FlatDraw * v0, float v1, float v2, int64_t v3, tn_arr * v4) {
S_flat_draw_Panel v5;
float v6;
S_flat_draw_TextSize v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_flat_draw_Panel t_1 = v0->f17;
v5 = t_1;
float t_2;
float t_3 = v5.f6;
uint8_t t_4 = ((uint8_t)tn_lt_f32((0.0f), t_3));
switch (t_4) {
case INT64_C(1):
{
float t_5 = v5.f6;
float t_6 = v5.f2;
t_2 = (t_5 + ((0.5f) * t_6));
break;
}
default: {
t_2 = (0.0f);
break;
}
}
v6 = t_2;
S_flat_draw_TextSize t_7 = f_text_size(v0, v1, v2, v4);
v7 = t_7;
float t_8 = v5.f0;
float t_9 = v5.f2;
float t_10 = v5.f1;
float t_11 = v5.f2;
tn_ks = ks; tn_ksd = 0;
f_letters_flat_draw(v0, v1, (t_8 + t_9), ((t_10 + t_11) + v6), v2, v3, v4);
float t_12 = v5.f5;
float t_13 = v7.f0;
float t_14 = tn_max_f32(t_12, t_13);
v0->f17.f5 = t_14;
float t_15 = v7.f1;
v0->f17.f6 = (v6 + t_15);
}
static void f_close_panel(S_flat_draw_FlatDraw * v0) {
S_flat_draw_Panel v1;
float v2;
float v3;
int32_t v4;
S_flat_draw_Panel t_1 = v0->f17;
v1 = t_1;
float t_2 = v1.f5;
float t_3 = v1.f2;
v2 = ((t_2 + ((2.0f) * t_3)) - (100.0f));
float t_4 = v1.f6;
float t_5 = v1.f2;
v3 = ((t_4 + ((2.0f) * t_5)) - (100.0f));
int32_t t_6 = v1.f3;
int32_t t_7 = v1.f4;
int32_t t_8 = t_7;
int64_t t_9 = INT64_C(0) * 5;
tn_arr *r_10 = v0->f5; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
int64_t t_11 = INT64_C(0) * 5;
tn_arr *r_12 = v0->f5; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
int64_t t_13 = INT64_C(0) * 5;
int64_t t_14 = 1;
int64_t t_15 = t_13 + t_14;
tn_arr *r_16 = v0->f5; int64_t l_16 = r_16 ? r_16->len : 0; void *d_16 = r_16 ? r_16->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_9, (int64_t)(t_6) * 5, ((int64_t)(t_8) - 1) * 5 + 1) && tn_fits(t_9, (int64_t)(t_6) * 5, ((int64_t)(t_8) - 1) * 5 + 1, l_10) && tn_fits_int(t_11, (int64_t)(t_6) * 5, ((int64_t)(t_8) - 1) * 5 + 1) && tn_fits(t_11, (int64_t)(t_6) * 5, ((int64_t)(t_8) - 1) * 5 + 1, l_12) && tn_fits_int(t_13, (int64_t)(t_6) * 5, ((int64_t)(t_8) - 1) * 5 + 1) && tn_fits_int(t_15, (int64_t)(t_6) * 5, ((int64_t)(t_8) - 1) * 5 + 1) && tn_fits(t_15, (int64_t)(t_6) * 5, ((int64_t)(t_8) - 1) * 5 + 1, l_16), 1), 1, 1.0)) {
for (v4 = t_6; v4 < t_8; v4++) {
float t_17 = ((float *)d_10)[((int64_t)5 * (int64_t)v4)];
float t_18 = v1.f0;
if (((uint8_t)tn_lt_f32((t_18 + ((0.5f) * (100.0f))), t_17))) {
int64_t t_19 = ((int64_t)5 * (int64_t)v4);
float t_20 = ((float *)d_12)[t_19];
((float *)d_12)[t_19] = (t_20 + v2);
}
float t_21 = ((float *)d_16)[(((int64_t)5 * (int64_t)v4) + (int64_t)1)];
float t_22 = v1.f1;
if (((uint8_t)tn_lt_f32((t_22 + ((0.5f) * (100.0f))), t_21))) {
tn_arr * t_23 = v0->f5;
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(5, v4, &t_24), 0)) tn_panic(217, 16106127995, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, 1, &t_25), 0)) tn_panic(217, 16106127995, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16106127995, t_26, t_23->len);
float t_27 = ((float *)t_23->p)[t_26];
((float *)t_23->p)[t_26] = (t_27 + v3);
}
}
} else {
for (v4 = t_6; v4 < t_8; v4++) {
tn_arr * t_28 = v0->f5;
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(5, v4, &t_29), 0)) tn_panic(217, 16106127994, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16106127994, t_30, t_28->len);
float t_31 = ((float *)t_28->p)[t_30];
float t_32 = v1.f0;
if (((uint8_t)tn_lt_f32((t_32 + ((0.5f) * (100.0f))), t_31))) {
tn_arr * t_33 = v0->f5;
int32_t t_34; if (__builtin_expect(__builtin_mul_overflow(5, v4, &t_34), 0)) tn_panic(217, 16106127994, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16106127994, t_35, t_33->len);
float t_36 = ((float *)t_33->p)[t_35];
((float *)t_33->p)[t_35] = (t_36 + v2);
}
tn_arr * t_37 = v0->f5;
int32_t t_38; if (__builtin_expect(__builtin_mul_overflow(5, v4, &t_38), 0)) tn_panic(217, 16106127995, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 16106127995, 0, 0);
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16106127995, t_40, t_37->len);
float t_41 = ((float *)t_37->p)[t_40];
float t_42 = v1.f1;
if (((uint8_t)tn_lt_f32((t_42 + ((0.5f) * (100.0f))), t_41))) {
tn_arr * t_43 = v0->f5;
int32_t t_44; if (__builtin_expect(__builtin_mul_overflow(5, v4, &t_44), 0)) tn_panic(217, 16106127995, 0, 0);
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(t_44, 1, &t_45), 0)) tn_panic(217, 16106127995, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16106127995, t_46, t_43->len);
float t_47 = ((float *)t_43->p)[t_46];
((float *)t_43->p)[t_46] = (t_47 + v3);
}
}

}

}
static inline uint8_t f_open_flat_draw(S_gpu_Gpu * v0, S_flat_draw_FlatDraw * v1, tn_arr * v2) {
S_gpu_draw_PipelineDesc * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16106128003, t_2, v2->len);
tn_str * t_3 = ((tn_str * *)v2->p)[t_2];
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16106128003, t_4, v2->len);
tn_str * t_5 = ((tn_str * *)v2->p)[t_4];
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16106128003, t_6, v2->len);
tn_str * t_7 = ((tn_str * *)v2->p)[t_6];
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 102,108,97,116,0 } };
S_gpu_draw_ShaderDesc * t_9 = f_Shader_desc(t_3, t_5, t_7, ((tn_str *)&s_8), 1, 1);
int32_t t_10 = f_create_shader(v0, t_9);
v1->f22 = t_10;
int32_t t_11 = v1->f22;
if ((t_11 == 0)) {
uint8_t t_12 = 0;
tn_release(mark); tn_del_out(dr_1); return t_12;
}
int32_t t_13 = v1->f22;
tn_arr * t_14 = tn_arr_new(3, sizeof(S_gpu_draw_Attribute), 16106128005);
((S_gpu_draw_Attribute *)t_14->p)[0] = ((S_gpu_draw_Attribute){ .f0 = 0, .f1 = 0, .f2 = 0 });
((S_gpu_draw_Attribute *)t_14->p)[1] = ((S_gpu_draw_Attribute){ .f0 = 1, .f1 = 0, .f2 = 8 });
((S_gpu_draw_Attribute *)t_14->p)[2] = ((S_gpu_draw_Attribute){ .f0 = 2, .f1 = 3, .f2 = 16 });
static const struct { int32_t len; char d[5]; } s_15 = { 4, { 102,108,97,116,0 } };
S_gpu_draw_PipelineDesc * t_16 = f_pipeline_desc(t_13, t_14, (4 * 5), ((tn_str *)&s_15));
v3 = t_16;
v3->f4 = 2;
v3->f5 = 0;
v3->f6 = 1;
v3->f7 = 0;
v3->f8 = 0;
int32_t t_17 = f_create_pipeline(v0, v3);
v1->f23 = t_17;
static const struct { int32_t len; char d[8]; } s_18 = { 7, { 102,108,97,116,45,118,98,0 } };
int32_t t_19 = f_create_buffer(v0, 0, (INT64_C(256) * INT64_C(1024)), 1, ((tn_str *)&s_18));
v1->f24 = t_19;
static const struct { int32_t len; char d[8]; } s_20 = { 7, { 102,108,97,116,45,105,98,0 } };
int32_t t_21 = f_create_buffer(v0, 1, (INT64_C(256) * INT64_C(1024)), 1, ((tn_str *)&s_20));
v1->f25 = t_21;
int32_t t_22 = v1->f23;
uint8_t t_23 = (t_22 != 0);
tn_release(mark); tn_del_out(dr_1); return t_23;
}
static void f_close_flat_draw(S_gpu_Gpu * v0, S_flat_draw_FlatDraw * v1) {
int32_t v2;
tn_arr * t_1 = v1->f18;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) {
tn_arr * t_4 = v1->f18;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16106128021, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
if ((t_6 != 0)) {
tn_arr * t_7 = v1->f18;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16106128021, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
f_destroy_texture(v0, t_9);
}
tn_arr * t_10 = v1->f18;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16106128022, t_11, t_10->len);
((int32_t *)t_10->p)[t_11] = 0;
tn_arr * t_12 = v1->f19;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16106128023, t_13, t_12->len);
((int32_t *)t_12->p)[t_13] = 0;
}

}

int32_t t_14 = v1->f24;
if ((t_14 != 0)) {
int32_t t_15 = v1->f24;
f_destroy_buffer(v0, t_15);
}
int32_t t_16 = v1->f25;
if ((t_16 != 0)) {
int32_t t_17 = v1->f25;
f_destroy_buffer(v0, t_17);
}
int32_t t_18 = v1->f23;
if ((t_18 != 0)) {
int32_t t_19 = v1->f23;
f_destroy_pipeline(v0, t_19);
}
int32_t t_20 = v1->f22;
if ((t_20 != 0)) {
int32_t t_21 = v1->f22;
f_destroy_shader(v0, t_21);
}
v1->f24 = 0;
v1->f25 = 0;
v1->f23 = 0;
v1->f22 = 0;
}
static void f__send_sheet(S_gpu_Gpu * v0, S_flat_draw_FlatDraw * v1, int32_t v2) {
S_ui_font_Sheet * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_ui_font_Fonts * t_2 = v1->f0;
tn_arr * t_3 = t_2->f1;
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16106128036, t_4, t_3->len);
S_ui_font_FontFace * t_5 = ((S_ui_font_FontFace * *)t_3->p)[t_4];
S_ui_font_Sheet * t_6 = t_5->f11;
v3 = t_6;
tn_arr * t_7 = v1->f19;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16106128037, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
int32_t t_10 = v3->f4;
uint8_t t_11 = (t_9 == t_10);
if (t_11) {
uint8_t t_12 = v3->f9;
t_11 = (!t_12);
}
if (t_11) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
tn_arr * t_13 = v1->f19;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16106128038, t_14, t_13->len);
int32_t t_15 = ((int32_t *)t_13->p)[t_14];
int32_t t_16 = v3->f4;
if ((t_15 == t_16)) {
tn_arr * t_17 = v1->f18;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16106128038, t_18, t_17->len);
int32_t t_19 = ((int32_t *)t_17->p)[t_18];
int32_t t_20 = v3->f3;
int32_t t_21 = v3->f4;
tn_arr * t_22 = v3->f8;
int32_t t_23 = v3->f3;
f_update_texture(v0, t_19, 0, 0, t_20, t_21, t_22, t_23);
} else {
tn_arr * t_24 = v1->f18;
int64_t t_25 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16106128039, t_25, t_24->len);
int32_t t_26 = ((int32_t *)t_24->p)[t_25];
if ((t_26 != 0)) {
tn_arr * t_27 = v1->f18;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16106128039, t_28, t_27->len);
int32_t t_29 = ((int32_t *)t_27->p)[t_28];
f_destroy_texture(v0, t_29);
}
tn_arr * t_30 = v1->f18;
int64_t t_31 = (int64_t)v2;
int32_t t_32 = v3->f3;
int32_t t_33 = v3->f4;
static const struct { int32_t len; char d[13]; } s_34 = { 12, { 102,108,97,116,45,108,101,116,116,101,114,115,0 } };
S_gpu_draw_TextureDesc * t_35 = f_texture_desc(t_32, t_33, 1, 1, ((tn_str *)&s_34));
tn_arr * t_36 = v3->f8;
int32_t t_37 = f_create_texture(v0, t_35, t_36);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16106128040, t_31, t_30->len);
((int32_t *)t_30->p)[t_31] = t_37;
tn_arr * t_38 = v1->f19;
int64_t t_39 = (int64_t)v2;
int32_t t_40 = v3->f4;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16106128041, t_39, t_38->len);
((int32_t *)t_38->p)[t_39] = t_40;
}
v3->f9 = 0;
tn_release(mark); tn_del_out(dr_1);
}
static void f_paint_flat_draw(S_gpu_Gpu * v0, S_flat_draw_FlatDraw * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
uint8_t v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
S_flat_draw__Run v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
float t_1 = v1->f2;
float t_2 = v1->f4;
int32_t t_3 = tn_f2i32((t_1 * t_2));
v2 = t_3;
float t_4 = v1->f3;
float t_5 = v1->f4;
int32_t t_6 = tn_f2i32((t_4 * t_5));
v3 = t_6;
int32_t t_7 = v1->f9;
uint8_t t_8 = (t_7 == 0);
if (!t_8) {
t_8 = (v2 <= 0);
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = (v3 <= 0);
}
if (t_9) {
return;
}
void * t_10 = v0->f0;
int32_t t_11 = v1->f24;
tn_arr * t_12 = v1->f5;
void * t_13 = f_inside_floats(t_12, INT64_C(0));
int32_t t_14 = v1->f8;
int64_t t_15 = f_data_at(t_10, 1, ((int64_t)t_11), INT64_C(0), t_13, ((INT64_C(4) * INT64_C(5)) * ((int64_t)t_14)));
void * t_16 = v0->f0;
int32_t t_17 = v1->f25;
tn_arr * t_18 = v1->f6;
void * t_19 = f_inside_ints(t_18, INT64_C(0));
int32_t t_20 = v1->f9;
int64_t t_21 = f_data_at(t_16, 1, ((int64_t)t_17), INT64_C(0), t_19, (INT64_C(4) * ((int64_t)t_20)));
int32_t t_22 = v1->f10;
int32_t t_23 = t_22;
{
for (v4 = 0; v4 < t_23; v4++) {
tn_arr * t_24 = v1->f7;
int64_t t_25 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16106128053, t_25, t_24->len);
int32_t t_26 = ((S_flat_draw__Run *)t_24->p)[t_25].f1;
if ((t_26 >= 0)) {
tn_arr * t_27 = v1->f7;
int64_t t_28 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16106128053, t_28, t_27->len);
int32_t t_29 = ((S_flat_draw__Run *)t_27->p)[t_28].f1;
f__send_sheet(v0, v1, t_29);
}
}

}

int64_t t_30 = f_fact_gpu(v0, 1);
v5 = (t_30 != INT64_C(0));
tn_arr * t_31 = v1->f20;
v6 = t_31;
int64_t t_32 = (int64_t)0;
float t_33 = v1->f2;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106128056, t_32, v6->len);
((float *)v6->p)[t_32] = ((2.0f) / t_33);
int64_t t_34 = (int64_t)5;
float t_35 = v1->f3;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106128057, t_34, v6->len);
((float *)v6->p)[t_34] = ((-2.0f) / t_35);
int64_t t_36 = (int64_t)10;
float t_37;
uint8_t t_38 = v5;
switch (t_38) {
case INT64_C(1):
{
t_37 = (-0.5f);
break;
}
default: {
t_37 = (-1.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106128058, t_36, v6->len);
((float *)v6->p)[t_36] = t_37;
int64_t t_39 = (int64_t)12;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106128059, t_39, v6->len);
((float *)v6->p)[t_39] = (-1.0f);
int64_t t_40 = (int64_t)13;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106128060, t_40, v6->len);
((float *)v6->p)[t_40] = (1.0f);
int64_t t_41 = (int64_t)14;
float t_42;
uint8_t t_43 = v5;
switch (t_43) {
case INT64_C(1):
{
t_42 = (0.5f);
break;
}
default: {
t_42 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106128061, t_41, v6->len);
((float *)v6->p)[t_41] = t_42;
int64_t t_44 = (int64_t)15;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106128062, t_44, v6->len);
((float *)v6->p)[t_44] = (1.0f);
f_viewport(v0, 0, 0, v2, v3);
int32_t t_45 = v1->f23;
f_set_pipeline(v0, t_45);
int32_t t_46 = v1->f24;
f_set_vertices(v0, t_46, INT64_C(0));
int32_t t_47 = v1->f25;
f_set_indices(v0, t_47, INT64_C(0));
v7 = (-1);
int32_t t_48 = v1->f10;
int32_t t_49 = t_48;
int64_t l_50 = v6->len; void *d_50 = (void *)v6->p;
{
for (v8 = 0; v8 < t_49; v8++) {
tn_arr * t_51 = v1->f7;
int64_t t_52 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16106128069, t_52, t_51->len);
S_flat_draw__Run t_53 = ((S_flat_draw__Run *)t_51->p)[t_52];
v9 = t_53;
float t_54 = v9.f4;
float t_55 = tn_max_f32(t_54, (0.0f));
float t_56 = v1->f4;
int32_t t_57 = tn_f2i32((t_55 * t_56));
v10 = t_57;
float t_58 = v9.f5;
float t_59 = tn_max_f32(t_58, (0.0f));
float t_60 = v1->f4;
int32_t t_61 = tn_f2i32((t_59 * t_60));
v11 = t_61;
float t_62 = v9.f6;
float t_63 = v1->f2;
float t_64 = tn_min_f32(t_62, t_63);
float t_65 = v1->f4;
int32_t t_66 = tn_f2i32((t_64 * t_65));
v12 = t_66;
float t_67 = v9.f7;
float t_68 = v1->f3;
float t_69 = tn_min_f32(t_67, t_68);
float t_70 = v1->f4;
int32_t t_71 = tn_f2i32((t_69 * t_70));
v13 = t_71;
int32_t t_72 = v9.f3;
uint8_t t_73 = (t_72 == 0);
if (!t_73) {
t_73 = (v12 <= v10);
}
uint8_t t_74 = t_73;
if (!t_74) {
t_74 = (v13 <= v11);
}
if (t_74) {
continue;
}
int32_t t_75; if (__builtin_expect(__builtin_sub_overflow(v12, v10, &t_75), 0)) tn_panic(217, 16106128075, 0, 0);
int32_t t_76; if (__builtin_expect(__builtin_sub_overflow(v13, v11, &t_76), 0)) tn_panic(217, 16106128075, 0, 0);
f_scissor(v0, v10, v11, t_75, t_76);
int32_t t_77;
int32_t t_78 = v9.f1;
uint8_t t_79 = (t_78 >= 0);
switch (t_79) {
case INT64_C(1):
{
tn_arr * t_80 = v1->f18;
int32_t t_81 = v9.f1;
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)t_80->len, 0)) tn_panic(1, 16106128076, t_82, t_80->len);
int32_t t_83 = ((int32_t *)t_80->p)[t_82];
t_77 = t_83;
break;
}
default: {
int32_t t_84 = v9.f0;
t_77 = t_84;
break;
}
}
f_set_texture(v0, 0, t_77);
int32_t t_85;
int32_t t_86 = v9.f1;
uint8_t t_87 = (t_86 >= 0);
switch (t_87) {
case INT64_C(1):
{
t_85 = 1;
break;
}
default: {
t_85 = 0;
break;
}
}
v14 = t_85;
if ((v14 != v7)) {
v7 = v14;
int64_t t_88 = (int64_t)16;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_50, 0)) tn_panic(1, 16106128080, t_88, l_50);
((float *)d_50)[t_88] = ((float)v14);
f_set_floats(v0, 0, v6);
}
int32_t t_89 = v9.f3;
int32_t t_90 = v9.f2;
f_draw_indexed(v0, ((int64_t)t_89), ((int64_t)t_90), INT64_C(0), INT64_C(1));
}

}

f_scissor(v0, 0, 0, 0, 0);
}
static inline int64_t f_call_flat_draw(S_gpu_Gpu * v0, S_flat_draw_FlatDraw * v1, uint8_t v2, int64_t v3, int32_t v4, void * v5, int32_t v6, void * v7, int32_t v8) {
tn_arr * v9;
int32_t v10;
int32_t v11;
S_flat_draw_TextSize v12;
int32_t v13;
int32_t v14;
tn_arr * t_1 = v1->f21;
v9 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(4, v8, &t_2), 0)) tn_panic(217, 16106128095, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(2048, t_2, &t_3), 0)) tn_panic(217, 16106128095, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(6, v8, &t_4), 0)) tn_panic(217, 16106128095, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(9216, t_4, &t_5), 0)) tn_panic(217, 16106128095, 0, 0);
f_make_room_flat_draw(v1, t_3, t_5);
if ((v6 > 0)) {
void * t_6 = f_inside_floats(v9, INT64_C(0));
int64_t t_7 = ((int64_t)v6);
int64_t t_8 = INT64_C(8);
int64_t t_9 = t_8 < t_7 ? t_8 : t_7;
f_copy_gpu(t_6, v5, (INT64_C(4) * t_9));
}
uint8_t t_10 = v2;
switch (t_10) {
case INT64_C(0):
{
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128098, t_11, v9->len);
float t_12 = ((float *)v9->p)[t_11];
int64_t t_13 = (int64_t)1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128098, t_13, v9->len);
float t_14 = ((float *)v9->p)[t_13];
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128098, t_15, v9->len);
float t_16 = ((float *)v9->p)[t_15];
f_begin_flat_draw(v1, t_12, t_14, t_16);
break;
}
case INT64_C(1):
{
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128099, t_17, v9->len);
float t_18 = ((float *)v9->p)[t_17];
int64_t t_19 = (int64_t)1;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128099, t_19, v9->len);
float t_20 = ((float *)v9->p)[t_19];
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128099, t_21, v9->len);
float t_22 = ((float *)v9->p)[t_21];
int64_t t_23 = (int64_t)3;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128099, t_23, v9->len);
float t_24 = ((float *)v9->p)[t_23];
f_clip_flat_draw(v1, t_18, t_20, t_22, t_24);
break;
}
case INT64_C(2):
{
f_unclip(v1);
break;
}
case INT64_C(3):
{
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128101, t_25, v9->len);
float t_26 = ((float *)v9->p)[t_25];
int64_t t_27 = (int64_t)1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128101, t_27, v9->len);
float t_28 = ((float *)v9->p)[t_27];
int64_t t_29 = (int64_t)2;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128101, t_29, v9->len);
float t_30 = ((float *)v9->p)[t_29];
int64_t t_31 = (int64_t)3;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128101, t_31, v9->len);
float t_32 = ((float *)v9->p)[t_31];
int64_t t_33 = (int64_t)4;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128101, t_33, v9->len);
float t_34 = ((float *)v9->p)[t_33];
f_rect_flat_draw(v1, t_26, t_28, t_30, t_32, v3, t_34);
break;
}
case INT64_C(4):
{
int64_t t_35 = (int64_t)0;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128102, t_35, v9->len);
float t_36 = ((float *)v9->p)[t_35];
int64_t t_37 = (int64_t)1;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128102, t_37, v9->len);
float t_38 = ((float *)v9->p)[t_37];
int64_t t_39 = (int64_t)2;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128102, t_39, v9->len);
float t_40 = ((float *)v9->p)[t_39];
int64_t t_41 = (int64_t)3;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128102, t_41, v9->len);
float t_42 = ((float *)v9->p)[t_41];
int64_t t_43 = (int64_t)4;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128102, t_43, v9->len);
float t_44 = ((float *)v9->p)[t_43];
int64_t t_45 = (int64_t)5;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128102, t_45, v9->len);
float t_46 = ((float *)v9->p)[t_45];
f_frame_flat_draw(v1, t_36, t_38, t_40, t_42, v3, t_44, t_46);
break;
}
case INT64_C(5):
{
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128103, t_47, v9->len);
float t_48 = ((float *)v9->p)[t_47];
int64_t t_49 = (int64_t)1;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128103, t_49, v9->len);
float t_50 = ((float *)v9->p)[t_49];
int64_t t_51 = (int64_t)2;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128103, t_51, v9->len);
float t_52 = ((float *)v9->p)[t_51];
f_disc_flat_draw(v1, t_48, t_50, t_52, v3, v4);
break;
}
case INT64_C(6):
{
int64_t t_53 = (int64_t)0;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128104, t_53, v9->len);
float t_54 = ((float *)v9->p)[t_53];
int64_t t_55 = (int64_t)1;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128104, t_55, v9->len);
float t_56 = ((float *)v9->p)[t_55];
int64_t t_57 = (int64_t)2;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128104, t_57, v9->len);
float t_58 = ((float *)v9->p)[t_57];
int64_t t_59 = (int64_t)3;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128104, t_59, v9->len);
float t_60 = ((float *)v9->p)[t_59];
f_circle_flat_draw(v1, t_54, t_56, t_58, v3, v4, t_60);
break;
}
case INT64_C(7):
{
int64_t t_61 = (int64_t)0;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128105, t_61, v9->len);
float t_62 = ((float *)v9->p)[t_61];
int64_t t_63 = (int64_t)1;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128105, t_63, v9->len);
float t_64 = ((float *)v9->p)[t_63];
int64_t t_65 = (int64_t)2;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128105, t_65, v9->len);
float t_66 = ((float *)v9->p)[t_65];
int64_t t_67 = (int64_t)3;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128105, t_67, v9->len);
float t_68 = ((float *)v9->p)[t_67];
int64_t t_69 = (int64_t)4;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128105, t_69, v9->len);
float t_70 = ((float *)v9->p)[t_69];
f_line_flat_draw(v1, t_62, t_64, t_66, t_68, v3, t_70);
break;
}
case INT64_C(20):
{
int64_t t_71 = (int64_t)0;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128106, t_71, v9->len);
float t_72 = ((float *)v9->p)[t_71];
int64_t t_73 = (int64_t)1;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128106, t_73, v9->len);
float t_74 = ((float *)v9->p)[t_73];
int64_t t_75 = (int64_t)2;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128106, t_75, v9->len);
float t_76 = ((float *)v9->p)[t_75];
int64_t t_77 = (int64_t)3;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128106, t_77, v9->len);
float t_78 = ((float *)v9->p)[t_77];
int64_t t_79 = (int64_t)4;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128106, t_79, v9->len);
float t_80 = ((float *)v9->p)[t_79];
f_oval(v1, t_72, t_74, t_76, t_78, v3, v4, t_80);
break;
}
case INT64_C(21):
{
int64_t t_81 = (int64_t)0;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128107, t_81, v9->len);
float t_82 = ((float *)v9->p)[t_81];
int64_t t_83 = (int64_t)1;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128107, t_83, v9->len);
float t_84 = ((float *)v9->p)[t_83];
int64_t t_85 = (int64_t)2;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128107, t_85, v9->len);
float t_86 = ((float *)v9->p)[t_85];
int64_t t_87 = (int64_t)3;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128107, t_87, v9->len);
float t_88 = ((float *)v9->p)[t_87];
int64_t t_89 = (int64_t)4;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128107, t_89, v9->len);
float t_90 = ((float *)v9->p)[t_89];
int64_t t_91 = (int64_t)5;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128107, t_91, v9->len);
float t_92 = ((float *)v9->p)[t_91];
f_arc_flat_draw(v1, t_82, t_84, t_86, t_88, t_90, v3, v4, t_92);
break;
}
case INT64_C(8):
{
f_polygon(v1, v9, (v6 / 2), v3);
break;
}
case INT64_C(9):
{
int64_t t_93 = (int64_t)0;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128109, t_93, v9->len);
float t_94 = ((float *)v9->p)[t_93];
int64_t t_95 = (int64_t)1;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128109, t_95, v9->len);
float t_96 = ((float *)v9->p)[t_95];
int64_t t_97 = (int64_t)2;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128109, t_97, v9->len);
float t_98 = ((float *)v9->p)[t_97];
int64_t t_99 = (int64_t)3;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128109, t_99, v9->len);
float t_100 = ((float *)v9->p)[t_99];
int64_t t_101 = (int64_t)4;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128109, t_101, v9->len);
float t_102 = ((float *)v9->p)[t_101];
int64_t t_103 = (int64_t)5;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128109, t_103, v9->len);
float t_104 = ((float *)v9->p)[t_103];
int64_t t_105 = (int64_t)6;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128109, t_105, v9->len);
float t_106 = ((float *)v9->p)[t_105];
int64_t t_107 = (int64_t)7;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128109, t_107, v9->len);
float t_108 = ((float *)v9->p)[t_107];
f_image_flat_draw(v1, v4, t_94, t_96, t_98, t_100, t_102, t_104, t_106, t_108, v3);
break;
}
case INT64_C(10):
{
int64_t t_109 = (int64_t)0;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128110, t_109, v9->len);
float t_110 = ((float *)v9->p)[t_109];
int64_t t_111 = (int64_t)1;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128110, t_111, v9->len);
float t_112 = ((float *)v9->p)[t_111];
f_triangles_flat_draw(v1, v4, v7, v8, t_110, t_112);
break;
}
case INT64_C(11):
{
int64_t t_113 = (int64_t)0;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128112, t_113, v9->len);
float t_114 = ((float *)v9->p)[t_113];
f_prepare_flat_draw(v1, t_114, v7, v8);
int64_t l_115 = v9->len; void *d_115 = (void *)v9->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_116 = tn_mark();
int64_t dr_117 = tn_del_in();
{
for (v10 = 0; v10 < 1; v10++) { tn_release(m_116); tn_del_round(dr_117);
int64_t t_118 = (int64_t)0;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_115, 0)) tn_panic(1, 16106128113, t_118, l_115);
float t_119 = ((float *)d_115)[t_118];
int64_t t_120 = (int64_t)1;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)l_115, 0)) tn_panic(1, 16106128113, t_120, l_115);
float t_121 = ((float *)d_115)[t_120];
int64_t t_122 = (int64_t)2;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)l_115, 0)) tn_panic(1, 16106128113, t_122, l_115);
float t_123 = ((float *)d_115)[t_122];
int64_t t_124 = (int64_t)3;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)l_115, 0)) tn_panic(1, 16106128113, t_124, l_115);
float t_125 = ((float *)d_115)[t_124];
tn_arr * t_126 = f_bytes_at(v7, v8);
tn_ks = &sv0; tn_ksd = 0;
f_letters_flat_draw(v1, t_119, t_121, t_123, t_125, v3, t_126);
}
tn_release(m_116); tn_del_round(dr_117);
}
tn_side_exit(&sv0); tn_del_out(dr_117);
break;
}
case INT64_C(12):
{
int64_t t_127 = (int64_t)0;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128116, t_127, v9->len);
float t_128 = ((float *)v9->p)[t_127];
f_prepare_flat_draw(v1, t_128, v7, v8);
int64_t l_129 = v9->len; void *d_129 = (void *)v9->p;
char *m_130 = tn_mark();
int64_t dr_131 = tn_del_in();
{
for (v11 = 0; v11 < 1; v11++) { tn_release(m_130); tn_del_round(dr_131);
int64_t t_132 = (int64_t)0;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)l_129, 0)) tn_panic(1, 16106128118, t_132, l_129);
float t_133 = ((float *)d_129)[t_132];
int64_t t_134 = (int64_t)3;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)l_129, 0)) tn_panic(1, 16106128118, t_134, l_129);
float t_135 = ((float *)d_129)[t_134];
tn_arr * t_136 = f_bytes_at(v7, v8);
S_flat_draw_TextSize t_137 = f_text_size(v1, t_133, t_135, t_136);
v12 = t_137;
int64_t t_138 = (int64_t)1;
float t_139 = v12.f0;
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)l_129, 0)) tn_panic(1, 16106128119, t_138, l_129);
((float *)d_129)[t_138] = t_139;
int64_t t_140 = (int64_t)2;
float t_141 = v12.f1;
if (__builtin_expect((uint64_t)t_140 >= (uint64_t)l_129, 0)) tn_panic(1, 16106128120, t_140, l_129);
((float *)d_129)[t_140] = t_141;
}
tn_release(m_130); tn_del_round(dr_131);
}
 tn_del_out(dr_131);
void * t_142 = f_inside_floats(v9, INT64_C(0));
f_copy_gpu(v5, t_142, INT64_C(12));
break;
}
case INT64_C(13):
{
int64_t t_143 = (int64_t)0;
if (__builtin_expect((uint64_t)t_143 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128124, t_143, v9->len);
float t_144 = ((float *)v9->p)[t_143];
int64_t t_145 = (int64_t)1;
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128124, t_145, v9->len);
float t_146 = ((float *)v9->p)[t_145];
int64_t t_147 = (int64_t)2;
if (__builtin_expect((uint64_t)t_147 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128124, t_147, v9->len);
float t_148 = ((float *)v9->p)[t_147];
int64_t t_149 = (int64_t)3;
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128124, t_149, v9->len);
float t_150 = ((float *)v9->p)[t_149];
f_open_panel(v1, t_144, t_146, t_148, t_150);
break;
}
case INT64_C(14):
{
int64_t t_151 = (int64_t)0;
if (__builtin_expect((uint64_t)t_151 >= (uint64_t)v9->len, 0)) tn_panic(1, 16106128126, t_151, v9->len);
float t_152 = ((float *)v9->p)[t_151];
f_prepare_flat_draw(v1, t_152, v7, v8);
int64_t l_153 = v9->len; void *d_153 = (void *)v9->p;
tn_side sv1; tn_side_enter(&sv1);
char *m_154 = tn_mark();
int64_t dr_155 = tn_del_in();
{
for (v13 = 0; v13 < 1; v13++) { tn_release(m_154); tn_del_round(dr_155);
int64_t t_156 = (int64_t)0;
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)l_153, 0)) tn_panic(1, 16106128127, t_156, l_153);
float t_157 = ((float *)d_153)[t_156];
int64_t t_158 = (int64_t)1;
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)l_153, 0)) tn_panic(1, 16106128127, t_158, l_153);
float t_159 = ((float *)d_153)[t_158];
tn_arr * t_160 = f_bytes_at(v7, v8);
tn_ks = &sv1; tn_ksd = 0;
f_add_row(v1, t_157, t_159, v3, t_160);
}
tn_release(m_154); tn_del_round(dr_155);
}
tn_side_exit(&sv1); tn_del_out(dr_155);
break;
}
case INT64_C(15):
{
f_close_panel(v1);
break;
}
case INT64_C(16):
{
{
for (v14 = 0; v14 < 1; v14++) {
f_paint_flat_draw(v0, v1);
}

}

break;
}
case INT64_C(17):
{
int32_t t_161 = v1->f23;
int64_t t_162 = f_yes_gpu((t_161 != 0));
return t_162;
break;
}
case INT64_C(18):
{
f_close_flat_draw(v0, v1);
break;
}
case INT64_C(19):
{
break;
}
default: __builtin_unreachable();
}
return INT64_C(0);
}
static S_flat_window_FlatWindows * f_windows_flat_window(S_flat_draw_FlatDraw * v0, float v1) {
tn_arr * t_1 = tn_del_arr_fill(256, &(int32_t){ 0 }, 4, 5156, 16122904699);
S_flat_window__Window t_2 = f__no_window_flat_window();
tn_arr * t_3 = tn_arr_fill(8, (S_flat_window__Window[]){ t_2 }, sizeof(S_flat_window__Window), 16122904700);
tn_arr * t_4 = tn_del_arr_fill(8, &(float){ (0.0f) }, 4, 5159, 16122904701);
tn_arr * t_5 = tn_del_arr_fill(32, &(int64_t){ INT64_C(0) }, 8, 5160, 16122904702);
tn_arr * t_6 = tn_del_arr_fill(32, &(int64_t){ INT64_C(0) }, 8, 5160, 16122904702);
tn_arr * t_7 = tn_del_arr_fill(256, &(int32_t){ 0 }, 4, 5156, 16122904702);
tn_arr * t_8 = tn_del_arr_fill(8, &(float){ (0.0f) }, 4, 5159, 16122904703);
S_flat_window_FlatWindows * t_9 = tn_alloc(sizeof(S_flat_window_FlatWindows));
t_9->f0 = v0;
t_9->f1 = v1;
t_9->f2 = (-1000000.0f);
t_9->f3 = (-1000000.0f);
t_9->f4 = (0.0f);
t_9->f5 = 0;
t_9->f6 = 0;
t_9->f7 = 0;
t_9->f8 = 0;
t_9->f9 = (0.0f);
t_9->f10 = (0.0f);
t_9->f11 = t_1;
t_9->f12 = 0;
t_9->f13 = (-1);
t_9->f14 = INT64_C(0);
t_9->f15 = (0.0f);
t_9->f16 = (0.0f);
t_9->f17 = t_3;
t_9->f18 = 0;
t_9->f19 = (-1);
t_9->f20 = 0;
t_9->f21 = 0;
t_9->f22 = (0.0f);
t_9->f23 = (0.0f);
t_9->f24 = (0.0f);
t_9->f25 = (0.0f);
t_9->f26 = 0;
t_9->f27 = 0;
t_9->f28 = (0.0f);
t_9->f29 = (0.0f);
t_9->f30 = (0.0f);
t_9->f31 = (0.0f);
t_9->f32 = (0.0f);
t_9->f33 = (0.0f);
t_9->f34 = (0.0f);
t_9->f35 = (0.0f);
t_9->f36 = (0.0f);
t_9->f37 = 0;
t_9->f38 = t_4;
t_9->f39 = 0;
t_9->f40 = 0;
t_9->f41 = (0.0f);
t_9->f42 = INT64_C(0);
t_9->f43 = t_5;
t_9->f44 = 0;
t_9->f45 = 0;
t_9->f46 = (0.0f);
t_9->f47 = (-1.0f);
t_9->f48 = (-1.0f);
t_9->f49 = (-1.0f);
t_9->f50 = INT64_C(0);
t_9->f51 = INT64_C(0);
t_9->f52 = INT64_C(0);
t_9->f53 = INT64_C(0);
t_9->f54 = (0.0f);
t_9->f55 = (0.0f);
t_9->f56 = (0.0f);
t_9->f57 = (0.0f);
t_9->f58 = 0;
t_9->f59 = 0;
t_9->f60 = 0;
t_9->f61 = INT64_C(0);
t_9->f62 = t_6;
t_9->f63 = 0;
t_9->f64 = INT64_C(0);
t_9->f65 = INT64_C(0);
t_9->f66 = INT64_C(0);
t_9->f67 = t_7;
t_9->f68 = 0;
t_9->f69 = 0;
t_9->f70 = 0;
t_9->f71 = 0;
t_9->f72 = t_8;
return t_9;
}
static inline S_flat_window__Window f__no_window_flat_window(void) {
S_flat_window__Window t_1 = (S_flat_window__Window){ .f0 = INT64_C(0), .f1 = (0.0f), .f2 = (0.0f), .f3 = (0.0f), .f4 = (0.0f), .f5 = (0.0f), .f6 = (0.0f), .f7 = (-9), .f8 = 0, .f9 = 0, .f10 = 0, .f11 = 0, .f12 = 0 };
return t_1;
}
static inline float f__pad_flat_window(S_flat_window_FlatWindows * v0) {
float t_1;
float t_2 = v0->f49;
uint8_t t_3 = (t_2 >= (0.0f));
switch (t_3) {
case INT64_C(1):
{
float t_4 = v0->f49;
t_1 = t_4;
break;
}
default: {
float t_5 = v0->f1;
t_1 = ((8.0f) * t_5);
break;
}
}
return t_1;
}
static inline float f__soft_flat_window(S_flat_window_FlatWindows * v0) {
float t_1;
float t_2 = v0->f48;
uint8_t t_3 = (t_2 >= (0.0f));
switch (t_3) {
case INT64_C(1):
{
float t_4 = v0->f48;
t_1 = t_4;
break;
}
default: {
float t_5 = v0->f1;
t_1 = ((4.0f) * t_5);
break;
}
}
return t_1;
}
static inline int64_t f__ink(S_flat_window_FlatWindows * v0) {
int64_t t_1;
int64_t t_2 = v0->f53;
uint8_t t_3 = (t_2 == INT64_C(0));
switch (t_3) {
case INT64_C(1):
{
t_1 = INT64_C(4294967295);
break;
}
default: {
int64_t t_4 = v0->f53;
t_1 = t_4;
break;
}
}
return t_1;
}
static inline float f__across_flat_window(S_flat_window_FlatWindows * v0) {
float t_1 = v0->f1;
return ((8.0f) * t_1);
}
static inline float f__above_flat_window(S_flat_window_FlatWindows * v0) {
float t_1 = v0->f1;
return ((5.0f) * t_1);
}
static inline float f__between_flat_window(S_flat_window_FlatWindows * v0) {
float t_1 = v0->f1;
return ((4.0f) * t_1);
}
static inline float f__high_flat_window(S_flat_window_FlatWindows * v0) {
S_flat_draw_FlatDraw * t_1 = v0->f0;
float t_2 = t_1->f1;
float t_3 = f__above_flat_window(v0);
return (t_2 + ((2.0f) * t_3));
}
static inline int32_t f__end_of_label(tn_arr * v0) {
int32_t v1;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 - 1);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v1 = 0; v1 < t_2; v1++) {
int32_t t_4 = ((tn_u8 *)d_3)[(int64_t)v1];
uint8_t t_5 = (t_4 == 35);
if (t_5) {
int64_t t_6 = ((int64_t)v1 + (int64_t)1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 16122904721, t_6, l_3);
int32_t t_7 = ((tn_u8 *)d_3)[t_6];
t_5 = (t_7 == 35);
}
if (t_5) {
return v1;
}
}
} else {
for (v1 = 0; v1 < t_2; v1++) {
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 16122904721, t_8, l_3);
int32_t t_9 = ((tn_u8 *)d_3)[t_8];
uint8_t t_10 = (t_9 == 35);
if (t_10) {
int64_t t_11 = ((int64_t)v1 + (int64_t)1);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 16122904721, t_11, l_3);
int32_t t_12 = ((tn_u8 *)d_3)[t_11];
t_10 = (t_12 == 35);
}
if (t_10) {
return v1;
}
}

}

int32_t t_13 = v0->len;
return t_13;
}
static tn_arr * f__label_flat_window(tn_arr * v0) {
int32_t v1;
int32_t t_1 = f__end_of_label(v0);
v1 = t_1;
tn_arr * t_2;
int32_t t_3 = v0->len;
uint8_t t_4 = (v1 == t_3);
switch (t_4) {
case INT64_C(1):
{
t_2 = v0;
break;
}
default: {
tn_arr * t_5 = tn_arr_slice(v0, 0, (int64_t)v1, 1, 5151, 16122904727);
t_2 = t_5;
break;
}
}
return t_2;
}
static inline int64_t f__mix_flat_window(int64_t v0, int64_t v1) {
return ((v0 ^ v1) * INT64_C(1099511628211));
}
static inline int64_t f__id_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1) {
int64_t v2;
int32_t v3;
int32_t v4;
v2 = INT64_C(1469598103934665603);
int32_t t_1 = v0->f19;
if ((t_1 >= 0)) {
tn_arr * t_2 = v0->f17;
int32_t t_3 = v0->f19;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16122904734, t_4, t_2->len);
int64_t t_5 = ((S_flat_window__Window *)t_2->p)[t_4].f0;
int64_t t_6 = f__mix_flat_window(v2, t_5);
v2 = t_6;
}
int32_t t_7 = v0->f44;
int32_t t_8 = t_7;
tn_arr *r_9 = v0->f43; int64_t l_9 = r_9 ? r_9->len : 0; void *d_9 = r_9 ? r_9->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_8, l_9), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_8; v3++) {
int64_t t_10 = ((int64_t *)d_9)[(int64_t)v3];
int64_t t_11 = f__mix_flat_window(v2, t_10);
v2 = t_11;
}
} else {
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_12 = v0->f43;
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16122904735, t_13, t_12->len);
int64_t t_14 = ((int64_t *)t_12->p)[t_13];
int64_t t_15 = f__mix_flat_window(v2, t_14);
v2 = t_15;
}

}

tn_arr * t_16 = v1;
int32_t t_17 = t_16->len;
for (int64_t it_16 = 0; it_16 < t_17; it_16++) {
v4 = ((tn_u8 *)t_16->p)[it_16];
int64_t t_18 = f__mix_flat_window(v2, ((int64_t)v4));
v2 = t_18;
}


int64_t t_19;
uint8_t t_20 = (v2 == INT64_C(0));
switch (t_20) {
case INT64_C(1):
{
t_19 = INT64_C(1);
break;
}
default: {
t_19 = v2;
break;
}
}
return t_19;
}
static inline int32_t f__is_turned(S_flat_window_FlatWindows * v0, int64_t v1) {
int32_t v2;
int32_t t_1 = v0->f63;
int32_t t_2 = t_1;
tn_arr *r_3 = v0->f62; int64_t l_3 = r_3 ? r_3->len : 0; void *d_3 = r_3 ? r_3->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) {
int64_t t_4 = ((int64_t *)d_3)[(int64_t)v2];
if ((t_4 == v1)) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) {
tn_arr * t_5 = v0->f62;
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16122904741, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
if ((t_7 == v1)) {
return v2;
}
}

}

return (-1);
}
static void f__turn_flat_window(S_flat_window_FlatWindows * v0, int64_t v1) {
int32_t v2;
int32_t t_1 = f__is_turned(v0, v1);
v2 = t_1;
if ((v2 < 0)) {
tn_arr * t_2 = v0->f62;
int32_t t_3 = v0->f63;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16122904748, t_4, t_2->len);
((int64_t *)t_2->p)[t_4] = v1;
int32_t t_5 = v0->f63;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 16122904749, 0, 0);
v0->f63 = t_6;
return;
}
int32_t t_7 = v0->f63;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 16122904752, 0, 0);
v0->f63 = t_8;
tn_arr * t_9 = v0->f62;
int64_t t_10 = (int64_t)v2;
tn_arr * t_11 = v0->f62;
int32_t t_12 = v0->f63;
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16122904753, t_13, t_11->len);
int64_t t_14 = ((int64_t *)t_11->p)[t_13];
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16122904753, t_10, t_9->len);
((int64_t *)t_9->p)[t_10] = t_14;
}
static void f_begin_flat_window(S_flat_window_FlatWindows * v0) {
int32_t v1;
int32_t v2;
S_flat_window__Window v3;
v0->f13 = (-1);
v1 = (-1);
int32_t t_1 = v0->f18;
int32_t t_2 = t_1;
tn_arr *r_3 = v0->f17; int64_t l_3 = r_3 ? r_3->len : 0; void *d_3 = r_3 ? r_3->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) {
S_flat_window__Window t_4 = ((S_flat_window__Window *)d_3)[(int64_t)v2];
v3 = t_4;
int32_t t_5 = v3.f7;
int32_t t_6 = v0->f21;
uint8_t t_7 = (t_5 != t_6);
if (!t_7) {
int32_t t_8 = v3.f9;
t_7 = ((t_8 & 8) != 0);
}
uint8_t t_9 = t_7;
if (!t_9) {
int32_t t_10 = v3.f8;
t_9 = (t_10 < v1);
}
if (t_9) {
continue;
}
float t_11 = v0->f2;
float t_12 = v3.f1;
uint8_t t_13 = (t_11 >= t_12);
if (t_13) {
float t_14 = v0->f2;
float t_15 = v3.f1;
float t_16 = v3.f3;
t_13 = ((uint8_t)tn_lt_f32(t_14, (t_15 + t_16)));
}
uint8_t t_17 = t_13;
if (t_17) {
float t_18 = v0->f3;
float t_19 = v3.f2;
t_17 = (t_18 >= t_19);
}
uint8_t t_20 = t_17;
if (t_20) {
float t_21 = v0->f3;
float t_22 = v3.f2;
float t_23 = v3.f4;
t_20 = ((uint8_t)tn_lt_f32(t_21, (t_22 + t_23)));
}
if (t_20) {
v0->f13 = v2;
int32_t t_24 = v3.f8;
v1 = t_24;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) {
tn_arr * t_25 = v0->f17;
int64_t t_26 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16122904763, t_26, t_25->len);
S_flat_window__Window t_27 = ((S_flat_window__Window *)t_25->p)[t_26];
v3 = t_27;
int32_t t_28 = v3.f7;
int32_t t_29 = v0->f21;
uint8_t t_30 = (t_28 != t_29);
if (!t_30) {
int32_t t_31 = v3.f9;
t_30 = ((t_31 & 8) != 0);
}
uint8_t t_32 = t_30;
if (!t_32) {
int32_t t_33 = v3.f8;
t_32 = (t_33 < v1);
}
if (t_32) {
continue;
}
float t_34 = v0->f2;
float t_35 = v3.f1;
uint8_t t_36 = (t_34 >= t_35);
if (t_36) {
float t_37 = v0->f2;
float t_38 = v3.f1;
float t_39 = v3.f3;
t_36 = ((uint8_t)tn_lt_f32(t_37, (t_38 + t_39)));
}
uint8_t t_40 = t_36;
if (t_40) {
float t_41 = v0->f3;
float t_42 = v3.f2;
t_40 = (t_41 >= t_42);
}
uint8_t t_43 = t_40;
if (t_43) {
float t_44 = v0->f3;
float t_45 = v3.f2;
float t_46 = v3.f4;
t_43 = ((uint8_t)tn_lt_f32(t_44, (t_45 + t_46)));
}
if (t_43) {
v0->f13 = v2;
int32_t t_47 = v3.f8;
v1 = t_47;
}
}

}

int32_t t_48 = v0->f21;
v0->f21 = ((int32_t)((((int64_t)t_48) + INT64_C(1))));
v0->f20 = 0;
v0->f19 = (-1);
v0->f44 = 0;
v0->f45 = 0;
v0->f39 = 0;
v0->f40 = 0;
v0->f41 = (0.0f);
tn_arr * t_49 = v0->f38;
int64_t t_50 = (int64_t)7;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16122904778, t_50, t_49->len);
((float *)t_49->p)[t_50] = (1.0f);
v0->f42 = INT64_C(0);
float t_51 = v0->f2;
float t_52 = v0->f9;
v0->f10 = (t_51 - t_52);
float t_53 = v0->f2;
v0->f9 = t_53;
uint8_t t_54 = v0->f6;
uint8_t t_55 = t_54;
if (t_55) {
int32_t t_56 = v0->f13;
t_55 = (t_56 < 0);
}
if (t_55) {
f__leave_flat_window(v0);
v0->f64 = INT64_C(0);
}
}
static inline void f_finish_flat_window(S_flat_window_FlatWindows * v0) {
uint8_t t_1 = v0->f7;
uint8_t t_2 = t_1;
if (!t_2) {
uint8_t t_3 = v0->f5;
uint8_t t_4 = (!t_3);
if (t_4) {
uint8_t t_5 = v0->f8;
t_4 = (!t_5);
}
t_2 = t_4;
}
if (t_2) {
v0->f14 = INT64_C(0);
}
v0->f6 = 0;
uint8_t t_6 = v0->f8;
v0->f7 = t_6;
uint8_t t_7 = v0->f8;
if (t_7) {
v0->f5 = 0;
}
v0->f8 = 0;
v0->f4 = (0.0f);
v0->f12 = 0;
}
static inline void f__leave_flat_window(S_flat_window_FlatWindows * v0) {
uint8_t t_1 = v0->f71;
uint8_t t_2 = t_1;
if (t_2) {
int64_t t_3 = v0->f65;
t_2 = (t_3 != INT64_C(0));
}
if (t_2) {
int64_t t_4 = v0->f65;
v0->f66 = t_4;
}
v0->f71 = 0;
v0->f65 = INT64_C(0);
}
static inline void f__point_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2, int32_t v3) {
v0->f2 = v1;
v0->f3 = v2;
if ((v3 > 0)) {
v0->f5 = 1;
v0->f6 = 1;
v0->f9 = v1;
}
uint8_t t_1 = (v3 < 0);
if (t_1) {
uint8_t t_2 = v0->f5;
t_1 = t_2;
}
if (t_1) {
uint8_t t_3 = v0->f6;
if (t_3) {
v0->f8 = 1;
} else {
v0->f5 = 0;
v0->f7 = 1;
}
}
}
static inline int64_t f__wants_flat_window(S_flat_window_FlatWindows * v0) {
uint8_t v1;
int32_t v2;
S_flat_window__Window v3;
int64_t t_1 = v0->f14;
v1 = (t_1 != INT64_C(0));
int32_t t_2 = v0->f18;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f17; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_3; v2++) {
S_flat_window__Window t_5 = ((S_flat_window__Window *)d_4)[(int64_t)v2];
v3 = t_5;
int32_t t_6 = v0->f21;
int32_t t_7 = v3.f7;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_6, t_7, &t_8), 0)) tn_panic(217, 16122904825, 0, 0);
uint8_t t_9 = (t_8 <= 0);
if (t_9) {
int32_t t_10 = v3.f9;
t_9 = ((t_10 & 8) == 0);
}
uint8_t t_11 = t_9;
if (t_11) {
float t_12 = v0->f2;
float t_13 = v3.f1;
t_11 = (t_12 >= t_13);
}
uint8_t t_14 = t_11;
if (t_14) {
float t_15 = v0->f2;
float t_16 = v3.f1;
float t_17 = v3.f3;
t_14 = ((uint8_t)tn_lt_f32(t_15, (t_16 + t_17)));
}
uint8_t t_18 = t_14;
if (t_18) {
float t_19 = v0->f3;
float t_20 = v3.f2;
t_18 = (t_19 >= t_20);
}
uint8_t t_21 = t_18;
if (t_21) {
float t_22 = v0->f3;
float t_23 = v3.f2;
float t_24 = v3.f4;
t_21 = ((uint8_t)tn_lt_f32(t_22, (t_23 + t_24)));
}
if (t_21) {
v1 = 1;
}
}
} else {
for (v2 = 0; v2 < t_3; v2++) {
tn_arr * t_25 = v0->f17;
int64_t t_26 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16122904824, t_26, t_25->len);
S_flat_window__Window t_27 = ((S_flat_window__Window *)t_25->p)[t_26];
v3 = t_27;
int32_t t_28 = v0->f21;
int32_t t_29 = v3.f7;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(t_28, t_29, &t_30), 0)) tn_panic(217, 16122904825, 0, 0);
uint8_t t_31 = (t_30 <= 0);
if (t_31) {
int32_t t_32 = v3.f9;
t_31 = ((t_32 & 8) == 0);
}
uint8_t t_33 = t_31;
if (t_33) {
float t_34 = v0->f2;
float t_35 = v3.f1;
t_33 = (t_34 >= t_35);
}
uint8_t t_36 = t_33;
if (t_36) {
float t_37 = v0->f2;
float t_38 = v3.f1;
float t_39 = v3.f3;
t_36 = ((uint8_t)tn_lt_f32(t_37, (t_38 + t_39)));
}
uint8_t t_40 = t_36;
if (t_40) {
float t_41 = v0->f3;
float t_42 = v3.f2;
t_40 = (t_41 >= t_42);
}
uint8_t t_43 = t_40;
if (t_43) {
float t_44 = v0->f3;
float t_45 = v3.f2;
float t_46 = v3.f4;
t_43 = ((uint8_t)tn_lt_f32(t_44, (t_45 + t_46)));
}
if (t_43) {
v1 = 1;
}
}

}

int64_t t_47 = f_yes_gpu(v1);
int64_t t_48 = v0->f65;
int64_t t_49 = f_yes_gpu((t_48 != INT64_C(0)));
int64_t t_50 = v0->f64;
int64_t t_51 = f_yes_gpu((t_50 != INT64_C(0)));
return ((t_47 + (INT64_C(2) * t_49)) + (INT64_C(4) * t_51));
}
static inline int32_t f__find_flat_window(S_flat_window_FlatWindows * v0, int64_t v1) {
int32_t v2;
int32_t t_1 = v0->f18;
int32_t t_2 = t_1;
tn_arr *r_3 = v0->f17; int64_t l_3 = r_3 ? r_3->len : 0; void *d_3 = r_3 ? r_3->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) {
int64_t t_4 = (int64_t)v2;
int64_t t_5 = ((S_flat_window__Window *)d_3)[t_4].f0;
if ((t_5 == v1)) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) {
tn_arr * t_6 = v0->f17;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16122904833, t_7, t_6->len);
int64_t t_8 = ((S_flat_window__Window *)t_6->p)[t_7].f0;
if ((t_8 == v1)) {
return v2;
}
}

}

return (-1);
}
static inline float f__most_high(S_flat_window_FlatWindows * v0, S_flat_window__Window v1, float v2) {
float t_1;
int32_t t_2 = v1.f9;
uint8_t t_3 = ((t_2 & 32) != 0);
switch (t_3) {
case INT64_C(1):
{
S_flat_draw_FlatDraw * t_4 = v0->f0;
float t_5 = t_4->f3;
t_1 = t_5;
break;
}
default: {
S_flat_draw_FlatDraw * t_6 = v0->f0;
float t_7 = t_6->f3;
float t_8 = v1.f2;
float t_9 = tn_max_f32((t_7 - t_8), ((2.0f) * v2));
t_1 = t_9;
break;
}
}
return t_1;
}
static inline uint8_t f_open_window(S_flat_window_FlatWindows * v0, tn_arr * v1, int32_t v2) {
S_flat_draw_FlatDraw * v3;
int64_t v4;
int32_t v5;
S_flat_window__Window v6;
uint8_t v7;
uint8_t v8;
int32_t v9;
float v10;
int64_t v11;
float v12;
uint8_t v13;
uint8_t v14;
float v15;
float v16;
tn_arr * v17;
float v18;
float v19;
float v20;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_flat_draw_FlatDraw * t_1 = v0->f0;
v3 = t_1;
v0->f19 = (-1);
int64_t t_2 = f__id_flat_window(v0, v1);
v4 = t_2;
int32_t t_3 = f__find_flat_window(v0, v4);
v5 = t_3;
if ((v5 < 0)) {
int32_t t_4 = v0->f18;
v5 = t_4;
int32_t t_5 = v0->f18;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 16122904847, 0, 0);
v0->f18 = t_6;
tn_arr * t_7 = v0->f17;
int64_t t_8 = (int64_t)v5;
S_flat_window__Window t_9 = f__no_window_flat_window();
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16122904848, t_8, t_7->len);
((S_flat_window__Window *)t_7->p)[t_8] = t_9;
tn_arr * t_10 = v0->f17;
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16122904849, t_11, t_10->len);
((S_flat_window__Window *)t_10->p)[t_11].f0 = v4;
tn_arr * t_12 = v0->f17;
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16122904850, t_13, t_12->len);
((S_flat_window__Window *)t_12->p)[t_13].f1 = (60.0f);
tn_arr * t_14 = v0->f17;
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16122904851, t_15, t_14->len);
((S_flat_window__Window *)t_14->p)[t_15].f2 = (60.0f);
}
tn_arr * t_16 = v0->f17;
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16122904853, t_17, t_16->len);
S_flat_window__Window t_18 = ((S_flat_window__Window *)t_16->p)[t_17];
v6 = t_18;
float t_19 = v6.f3;
v7 = (t_19 == (0.0f));
int32_t t_20 = v0->f40;
uint8_t t_21 = (t_20 == 1);
if (!t_21) {
int32_t t_22 = v0->f40;
uint8_t t_23 = (t_22 == 2);
if (t_23) {
t_23 = v7;
}
t_21 = t_23;
}
if (t_21) {
tn_arr * t_24 = v0->f38;
int64_t t_25 = (int64_t)4;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16122904856, t_25, t_24->len);
float t_26 = ((float *)t_24->p)[t_25];
v6.f3 = t_26;
tn_arr * t_27 = v0->f38;
int64_t t_28 = (int64_t)5;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16122904857, t_28, t_27->len);
float t_29 = ((float *)t_27->p)[t_28];
v6.f4 = t_29;
int32_t t_30;
float t_31 = v6.f3;
uint8_t t_32 = (t_31 <= (0.0f));
switch (t_32) {
case INT64_C(1):
{
t_30 = 1;
break;
}
default: {
t_30 = 0;
break;
}
}
v6.f11 = t_30;
int32_t t_33;
float t_34 = v6.f4;
uint8_t t_35 = (t_34 <= (0.0f));
switch (t_35) {
case INT64_C(1):
{
t_33 = 1;
break;
}
default: {
t_33 = 0;
break;
}
}
v6.f12 = t_33;
} else {
int32_t t_36 = v0->f40;
uint8_t t_37 = (t_36 == 0);
if (t_37) {
t_37 = v7;
}
if (t_37) {
v6.f11 = 1;
v6.f12 = 1;
}
}
if (((v2 & 1) != 0)) {
v6.f12 = 1;
}
uint8_t t_38 = ((v2 & 1) != 0);
if (t_38) {
int32_t t_39 = v0->f40;
t_38 = (t_39 == 0);
}
if (t_38) {
v6.f11 = 1;
}
int32_t t_40 = v0->f39;
uint8_t t_41 = (t_40 == 1);
if (!t_41) {
int32_t t_42 = v0->f39;
uint8_t t_43 = (t_42 == 2);
if (t_43) {
t_43 = v7;
}
t_41 = t_43;
}
if (t_41) {
tn_arr * t_44 = v0->f38;
int64_t t_45 = (int64_t)0;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_44->len, 0)) tn_panic(1, 16122904867, t_45, t_44->len);
float t_46 = ((float *)t_44->p)[t_45];
tn_arr * t_47 = v0->f38;
int64_t t_48 = (int64_t)2;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16122904867, t_48, t_47->len);
float t_49 = ((float *)t_47->p)[t_48];
float t_50 = v6.f3;
float t_51 = floorf((t_46 - (t_49 * t_50)));
v6.f1 = t_51;
tn_arr * t_52 = v0->f38;
int64_t t_53 = (int64_t)1;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 16122904868, t_53, t_52->len);
float t_54 = ((float *)t_52->p)[t_53];
tn_arr * t_55 = v0->f38;
int64_t t_56 = (int64_t)3;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16122904868, t_56, t_55->len);
float t_57 = ((float *)t_55->p)[t_56];
float t_58 = v6.f4;
float t_59 = floorf((t_54 - (t_57 * t_58)));
v6.f2 = t_59;
tn_arr * t_60 = v0->f38;
int64_t t_61 = (int64_t)3;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 16122904869, t_61, t_60->len);
float t_62 = ((float *)t_60->p)[t_61];
if (((uint8_t)tn_lt_f32((0.0f), t_62))) {
float t_63 = v6.f2;
float t_64 = tn_max_f32(t_63, (0.0f));
v6.f2 = t_64;
}
}
uint8_t t_65 = v7;
if (t_65) {
tn_arr * t_66 = v0->f38;
int64_t t_67 = (int64_t)2;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)t_66->len, 0)) tn_panic(1, 16122904872, t_67, t_66->len);
float t_68 = ((float *)t_66->p)[t_67];
uint8_t t_69 = ((uint8_t)tn_lt_f32((0.0f), t_68));
if (!t_69) {
tn_arr * t_70 = v0->f38;
int64_t t_71 = (int64_t)3;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)t_70->len, 0)) tn_panic(1, 16122904872, t_71, t_70->len);
float t_72 = ((float *)t_70->p)[t_71];
t_69 = ((uint8_t)tn_lt_f32((0.0f), t_72));
}
t_65 = t_69;
}
uint8_t t_73 = t_65;
if (t_73) {
int32_t t_74 = v0->f39;
t_73 = (t_74 != 0);
}
v8 = t_73;
int32_t t_75;
int32_t t_76 = v0->f39;
uint8_t t_77 = (t_76 != 0);
if (t_77) {
tn_arr * t_78 = v0->f38;
int64_t t_79 = (int64_t)3;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)t_78->len, 0)) tn_panic(1, 16122904873, t_79, t_78->len);
float t_80 = ((float *)t_78->p)[t_79];
t_77 = ((uint8_t)tn_lt_f32((0.0f), t_80));
}
uint8_t t_81 = t_77;
switch (t_81) {
case INT64_C(1):
{
t_75 = 32;
break;
}
default: {
t_75 = 0;
break;
}
}
v9 = t_75;
v0->f39 = 0;
v0->f40 = 0;
tn_arr * t_82 = v0->f38;
int64_t t_83 = (int64_t)7;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)t_82->len, 0)) tn_panic(1, 16122904876, t_83, t_82->len);
float t_84 = ((float *)t_82->p)[t_83];
v10 = t_84;
tn_arr * t_85 = v0->f38;
int64_t t_86 = (int64_t)7;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16122904877, t_86, t_85->len);
((float *)t_85->p)[t_86] = (1.0f);
int64_t t_87;
int64_t t_88 = v0->f42;
uint8_t t_89 = (t_88 == INT64_C(0));
switch (t_89) {
case INT64_C(1):
{
t_87 = INT64_C(2500134);
break;
}
default: {
int64_t t_90 = v0->f42;
t_87 = t_90;
break;
}
}
v11 = t_87;
v0->f42 = INT64_C(0);
int32_t t_91 = v0->f21;
v6.f7 = t_91;
int32_t t_92 = v0->f20;
v6.f8 = t_92;
v6.f9 = (v2 | v9);
int32_t t_93 = v0->f20;
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(t_93, 1, &t_94), 0)) tn_panic(217, 16122904883, 0, 0);
v0->f20 = t_94;
float t_95;
uint8_t t_96 = ((v2 & 2) != 0);
switch (t_96) {
case INT64_C(1):
{
t_95 = (0.0f);
break;
}
default: {
float t_97 = f__high_flat_window(v0);
t_95 = t_97;
break;
}
}
v12 = t_95;
int32_t t_98 = v0->f13;
uint8_t t_99 = (t_98 == v5);
if (t_99) {
t_99 = ((v2 & 8) == 0);
}
v13 = t_99;
uint8_t t_100 = v13;
if (t_100) {
uint8_t t_101 = v0->f6;
t_100 = t_101;
}
uint8_t t_102 = t_100;
if (t_102) {
int64_t t_103 = v0->f14;
t_102 = (t_103 == INT64_C(0));
}
if (t_102) {
uint8_t t_104 = ((uint8_t)tn_lt_f32((0.0f), v12));
if (t_104) {
float t_105 = v0->f3;
float t_106 = v6.f2;
t_104 = ((uint8_t)tn_lt_f32(t_105, (t_106 + v12)));
}
if (t_104) {
float t_107 = v0->f2;
float t_108 = v6.f1;
if (((uint8_t)tn_lt_f32(t_107, (t_108 + v12)))) {
int32_t t_109 = v6.f10;
int32_t t_110; if (__builtin_expect(__builtin_sub_overflow(1, t_109, &t_110), 0)) tn_panic(217, 16122904888, 0, 0);
v6.f10 = t_110;
} else {
uint8_t t_111 = ((v2 & 4) == 0);
if (t_111) {
uint8_t t_112 = ((v2 & 16) == 0);
if (!t_112) {
float t_113 = v0->f2;
float t_114 = v6.f1;
float t_115 = v6.f3;
t_112 = ((uint8_t)tn_lt_f32(t_113, ((t_114 + t_115) - v12)));
}
t_111 = t_112;
}
if (t_111) {
v0->f14 = v4;
float t_116 = v0->f2;
float t_117 = v6.f1;
v0->f15 = (t_116 - t_117);
float t_118 = v0->f3;
float t_119 = v6.f2;
v0->f16 = (t_118 - t_119);
}
}
} else {
uint8_t t_120 = ((v2 & 2) == 0);
if (t_120) {
int32_t t_121 = v6.f11;
t_120 = (t_121 == 0);
}
uint8_t t_122 = t_120;
if (t_122) {
float t_123 = v0->f2;
float t_124 = v6.f1;
float t_125 = v6.f3;
t_122 = ((uint8_t)tn_lt_f32(((t_124 + t_125) - (v12 * (0.6f))), t_123));
}
uint8_t t_126 = t_122;
if (t_126) {
float t_127 = v0->f3;
float t_128 = v6.f2;
float t_129 = v6.f4;
t_126 = ((uint8_t)tn_lt_f32(((t_128 + t_129) - (v12 * (0.6f))), t_127));
}
if (t_126) {
int64_t t_130 = f__mix_flat_window(v4, INT64_C(1));
v0->f14 = t_130;
float t_131 = v6.f1;
float t_132 = v6.f3;
float t_133 = v0->f2;
v0->f15 = ((t_131 + t_132) - t_133);
float t_134 = v6.f2;
float t_135 = v6.f4;
float t_136 = v0->f3;
v0->f16 = ((t_134 + t_135) - t_136);
}
}
}
int64_t t_137 = v0->f14;
uint8_t t_138 = (t_137 == v4);
if (t_138) {
uint8_t t_139 = v0->f5;
t_138 = t_139;
}
if (t_138) {
float t_140 = v0->f2;
float t_141 = v0->f15;
float t_142 = floorf((t_140 - t_141));
v6.f1 = t_142;
float t_143 = v0->f3;
float t_144 = v0->f16;
float t_145 = tn_max_f32((t_143 - t_144), (0.0f));
float t_146 = floorf(t_145);
v6.f2 = t_146;
}
int64_t t_147 = v0->f14;
int64_t t_148 = f__mix_flat_window(v4, INT64_C(1));
uint8_t t_149 = (t_147 == t_148);
if (t_149) {
uint8_t t_150 = v0->f5;
t_149 = t_150;
}
if (t_149) {
float t_151 = v0->f2;
float t_152 = v0->f15;
float t_153 = v6.f1;
float t_154 = tn_max_f32(((t_151 + t_152) - t_153), ((4.0f) * v12));
v6.f3 = t_154;
int32_t t_155 = v6.f12;
if ((t_155 == 0)) {
float t_156 = v0->f3;
float t_157 = v0->f16;
float t_158 = v6.f2;
float t_159 = tn_max_f32(((t_156 + t_157) - t_158), ((2.0f) * v12));
v6.f4 = t_159;
}
}
int32_t t_160 = v6.f10;
uint8_t t_161 = (t_160 != 0);
if (t_161) {
t_161 = ((uint8_t)tn_lt_f32((0.0f), v12));
}
v14 = t_161;
float t_162;
uint8_t t_163 = v14;
switch (t_163) {
case INT64_C(1):
{
t_162 = v12;
break;
}
default: {
float t_164 = v6.f4;
t_162 = t_164;
break;
}
}
v15 = t_162;
float t_165 = f__most_high(v0, v6, v12);
v16 = t_165;
uint8_t t_166 = v13;
if (t_166) {
t_166 = (!v14);
}
if (t_166) {
float t_167 = v6.f6;
float t_168 = v0->f4;
float t_169 = v3->f1;
v6.f6 = (t_167 - ((t_168 * (5.0f)) * t_169));
}
float t_170 = v6.f6;
float t_171 = v6.f5;
float t_172 = f__pad_flat_window(v0);
float t_173 = tn_min_f32(v15, v16);
float t_174 = tn_max_f32((((t_171 + ((2.0f) * t_172)) + v12) - t_173), (0.0f));
float t_175 = tn_min_f32(t_170, t_174);
v6.f6 = t_175;
float t_176 = v6.f6;
float t_177 = tn_max_f32(t_176, (0.0f));
float t_178 = floorf(t_177);
v6.f6 = t_178;
tn_arr * t_179 = v0->f17;
int64_t t_180 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_180 >= (uint64_t)t_179->len, 0)) tn_panic(1, 16122904913, t_180, t_179->len);
((S_flat_window__Window *)t_179->p)[t_180] = v6;
v0->f19 = v5;
if (v8) {
f_clip_flat_draw(v3, (0.0f), (0.0f), (0.0f), (0.0f));
} else {
f_clip_flat_draw(v3, (-1000000.0f), (-1000000.0f), (1000000.0f), (1000000.0f));
}
int32_t t_181 = v3->f8;
v0->f26 = t_181;
float t_182 = v6.f1;
float t_183 = v6.f2;
float t_184 = v6.f1;
float t_185 = v6.f2;
float t_186 = f_clamp_f32_(v10, (0.0f), (1.0f));
int64_t t_187 = tn_f2i(((t_186 * (255.0f)) + (0.5f)));
float t_188;
float t_189 = v0->f47;
uint8_t t_190 = (t_189 >= (0.0f));
switch (t_190) {
case INT64_C(1):
{
float t_191 = v0->f47;
t_188 = t_191;
break;
}
default: {
float t_192 = v0->f1;
t_188 = ((6.0f) * t_192);
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(v3, t_182, t_183, (t_184 + (100.0f)), (t_185 + (100.0f)), (v11 | ((int64_t)((uint64_t)t_187 << (24 & 63)))), t_188);
int64_t t_193 = v0->f50;
if ((t_193 != INT64_C(0))) {
float t_194 = v6.f1;
float t_195 = v6.f2;
float t_196 = v6.f1;
float t_197 = v6.f2;
int64_t t_198 = v0->f50;
float t_199;
float t_200 = v0->f47;
uint8_t t_201 = (t_200 >= (0.0f));
switch (t_201) {
case INT64_C(1):
{
float t_202 = v0->f47;
t_199 = t_202;
break;
}
default: {
float t_203 = v0->f1;
t_199 = ((6.0f) * t_203);
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_frame_flat_draw(v3, t_194, t_195, (t_196 + (100.0f)), (t_197 + (100.0f)), t_198, t_199, (1.0f));
}
if (((uint8_t)tn_lt_f32((0.0f), v12))) {
float t_204 = v6.f1;
float t_205 = v6.f2;
float t_206 = v6.f1;
float t_207 = v6.f2;
float t_208 = v0->f1;
float t_209 = tn_min_f32(((6.0f) * t_208), ((0.45f) * v12));
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(v3, t_204, t_205, (t_206 + (100.0f)), (t_207 + v12), INT64_C(4286204457), t_209);
if ((!v14)) {
float t_210 = v6.f1;
float t_211 = v6.f2;
float t_212 = floorf(((0.5f) * v12));
float t_213 = v6.f1;
float t_214 = v6.f2;
float t_215 = floorf(v12);
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(v3, t_210, (t_211 + t_212), (t_213 + (100.0f)), (t_214 + t_215), INT64_C(4286204457), (0.0f));
}
}
int32_t t_216 = v3->f8;
v0->f27 = t_216;
v0->f36 = (0.0f);
v0->f37 = 0;
v0->f35 = (0.0f);
float t_217 = v6.f1;
float t_218 = f__pad_flat_window(v0);
v0->f28 = (t_217 + t_218);
float t_219 = v6.f1;
float t_220;
float t_221 = v6.f3;
uint8_t t_222 = ((uint8_t)tn_lt_f32((0.0f), t_221));
switch (t_222) {
case INT64_C(1):
{
float t_223 = v6.f3;
t_220 = t_223;
break;
}
default: {
float t_224 = v3->f1;
t_220 = ((24.0f) * t_224);
break;
}
}
float t_225 = f__pad_flat_window(v0);
v0->f29 = ((t_219 + t_220) - t_225);
float t_226 = v6.f2;
float t_227 = f__pad_flat_window(v0);
float t_228 = v6.f6;
v0->f30 = (((t_226 + v12) + t_227) - t_228);
v0->f31 = (0.0f);
float t_229 = v0->f28;
v0->f32 = t_229;
float t_230 = v0->f28;
v0->f33 = t_230;
float t_231 = v0->f30;
v0->f34 = t_231;
if (((uint8_t)tn_lt_f32((0.0f), v12))) {
tn_arr * t_232 = f__label_flat_window(v1);
v17 = t_232;
float t_233 = v6.f1;
float t_234 = v6.f2;
tn_ks = ks; tn_ksd = 0;
f__arrow_flat_window(v0, (t_233 + ((0.5f) * v12)), (t_234 + ((0.5f) * v12)), (!v14));
float t_235 = v6.f1;
float t_236 = v6.f2;
float t_237 = f__above_flat_window(v0);
tn_ks = ks; tn_ksd = 0;
f__letters_flat_window(v0, (t_235 + v12), (t_236 + t_237), INT64_C(4294967295), v17);
float t_238 = v0->f33;
float t_239 = v6.f1;
float t_240 = f__wide_flat_window(v0, v17);
float t_241;
uint8_t t_242 = ((v2 & 16) != 0);
switch (t_242) {
case INT64_C(1):
{
t_241 = v12;
break;
}
default: {
t_241 = (0.0f);
break;
}
}
float t_243 = tn_max_f32(t_238, (((t_239 + v12) + t_240) + t_241));
v0->f33 = t_243;
uint8_t t_244 = ((v2 & 16) != 0);
if (t_244) {
float t_245 = v6.f3;
t_244 = ((uint8_t)tn_lt_f32((0.0f), t_245));
}
if (t_244) {
float t_246 = v6.f1;
float t_247 = v6.f3;
v18 = ((t_246 + t_247) - ((0.5f) * v12));
float t_248 = v6.f2;
v19 = (t_248 + ((0.5f) * v12));
v20 = ((0.2f) * v12);
float t_249 = v0->f1;
tn_ks = ks; tn_ksd = 0;
f_line_flat_draw(v3, (v18 - v20), (v19 - v20), (v18 + v20), (v19 + v20), INT64_C(4294967295), t_249);
float t_250 = v0->f1;
tn_ks = ks; tn_ksd = 0;
f_line_flat_draw(v3, (v18 - v20), (v19 + v20), (v18 + v20), (v19 - v20), INT64_C(4294967295), t_250);
}
}
float t_251 = v6.f1;
v0->f22 = t_251;
float t_252 = v6.f2;
v0->f23 = (t_252 + v12);
float t_253;
uint8_t t_254 = v7;
if (!t_254) {
int32_t t_255 = v6.f11;
t_254 = (t_255 != 0);
}
uint8_t t_256 = t_254;
switch (t_256) {
case INT64_C(1):
{
t_253 = (1000000.0f);
break;
}
default: {
float t_257 = v6.f1;
float t_258 = v6.f3;
t_253 = (t_257 + t_258);
break;
}
}
v0->f24 = t_253;
float t_259;
uint8_t t_260 = v7;
if (!t_260) {
int32_t t_261 = v6.f12;
uint8_t t_262 = (t_261 != 0);
if (t_262) {
float t_263 = v6.f4;
t_262 = ((uint8_t)tn_lt_f32(t_263, v16));
}
t_260 = t_262;
}
uint8_t t_264 = t_260;
switch (t_264) {
case INT64_C(1):
{
t_259 = (1000000.0f);
break;
}
default: {
float t_265 = v6.f2;
float t_266 = tn_min_f32(v15, v16);
t_259 = (t_265 + t_266);
break;
}
}
v0->f25 = t_259;
if (v14) {
float t_267 = v0->f23;
v0->f25 = t_267;
}
float t_268 = v0->f22;
float t_269 = v0->f23;
float t_270 = v0->f24;
float t_271 = v0->f25;
f_clip_flat_draw(v3, t_268, t_269, t_270, t_271);
return (!v14);
}
static inline uint8_t f_close_window(S_flat_window_FlatWindows * v0) {
S_flat_draw_FlatDraw * v1;
int32_t v2;
S_flat_window__Window v3;
float v4;
uint8_t v5;
float v6;
float v7;
int32_t v8;
int32_t v9;
float v10;
float v11;
float v12;
float v13;
float v14;
int64_t v15;
float v16;
uint8_t v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f19;
if ((t_1 < 0)) {
return 0;
}
S_flat_draw_FlatDraw * t_2 = v0->f0;
v1 = t_2;
f_unclip(v1);
int32_t t_3 = v0->f19;
v2 = t_3;
tn_arr * t_4 = v0->f17;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16122904963, t_5, t_4->len);
S_flat_window__Window t_6 = ((S_flat_window__Window *)t_4->p)[t_5];
v3 = t_6;
float t_7;
int32_t t_8 = v3.f9;
uint8_t t_9 = ((t_8 & 2) != 0);
switch (t_9) {
case INT64_C(1):
{
t_7 = (0.0f);
break;
}
default: {
float t_10 = f__high_flat_window(v0);
t_7 = t_10;
break;
}
}
v4 = t_7;
int32_t t_11 = v3.f10;
uint8_t t_12 = (t_11 != 0);
if (t_12) {
t_12 = ((uint8_t)tn_lt_f32((0.0f), v4));
}
v5 = t_12;
float t_13 = f__most_high(v0, v3, v4);
v6 = t_13;
if ((!v5)) {
float t_14 = v0->f34;
float t_15 = v3.f2;
float t_16 = f__pad_flat_window(v0);
float t_17 = v3.f6;
float t_18 = tn_max_f32((t_14 - (((t_15 + v4) + t_16) - t_17)), (0.0f));
v3.f5 = t_18;
}
int32_t t_19 = v3.f11;
if ((t_19 != 0)) {
float t_20 = v0->f33;
float t_21 = v3.f1;
float t_22 = f__pad_flat_window(v0);
v3.f3 = (f_ceilf(((t_20 - t_21) + t_22)));
}
int32_t t_23 = v3.f12;
uint8_t t_24 = (t_23 != 0);
if (t_24) {
t_24 = (!v5);
}
if (t_24) {
float t_25 = v3.f5;
float t_26 = f__pad_flat_window(v0);
float t_27 = tn_min_f32((f_ceilf(((t_25 + v4) + ((2.0f) * t_26)))), v6);
v3.f4 = t_27;
}
float t_28;
uint8_t t_29 = v5;
switch (t_29) {
case INT64_C(1):
{
t_28 = v4;
break;
}
default: {
float t_30 = v3.f4;
t_28 = t_30;
break;
}
}
v7 = t_28;
int32_t t_31 = v0->f26;
int32_t t_32 = v0->f27;
int32_t t_33 = t_32;
{
for (v8 = t_31; v8 < t_33; v8++) {
int32_t t_34; if (__builtin_expect(__builtin_mul_overflow(5, v8, &t_34), 0)) tn_panic(217, 16122904972, 0, 0);
v9 = t_34;
tn_arr * t_35 = v1->f5;
int64_t t_36 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16122904973, t_36, t_35->len);
float t_37 = ((float *)t_35->p)[t_36];
float t_38 = v3.f1;
if (((uint8_t)tn_lt_f32((t_38 + ((0.5f) * (100.0f))), t_37))) {
tn_arr * t_39 = v1->f5;
int64_t t_40 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16122904973, t_40, t_39->len);
float t_41 = ((float *)t_39->p)[t_40];
float t_42 = v3.f3;
((float *)t_39->p)[t_40] = (t_41 + (t_42 - (100.0f)));
}
tn_arr * t_43 = v1->f5;
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_44), 0)) tn_panic(217, 16122904974, 0, 0);
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16122904974, t_45, t_43->len);
float t_46 = ((float *)t_43->p)[t_45];
float t_47 = v3.f2;
float t_48 = tn_max_f32(((0.5f) * (100.0f)), (v4 + (1.0f)));
if (((uint8_t)tn_lt_f32((t_47 + t_48), t_46))) {
tn_arr * t_49 = v1->f5;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_50), 0)) tn_panic(217, 16122904974, 0, 0);
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16122904974, t_51, t_49->len);
float t_52 = ((float *)t_49->p)[t_51];
((float *)t_49->p)[t_51] = (t_52 + (v7 - (100.0f)));
}
}

}

float t_53 = v3.f5;
float t_54 = f__pad_flat_window(v0);
v10 = (t_53 + ((2.0f) * t_54));
v11 = (v7 - v4);
uint8_t t_55 = (!v5);
if (t_55) {
int32_t t_56 = v3.f9;
t_55 = ((t_56 & 2) == 0);
}
uint8_t t_57 = t_55;
if (t_57) {
t_57 = ((uint8_t)tn_lt_f32((v11 + (1.0f)), v10));
}
if (t_57) {
S_flat_draw_FlatDraw * t_58 = v0->f0;
float t_59 = t_58->f1;
float t_60 = tn_max_f32(((v11 * v11) / v10), ((2.0f) * t_59));
v12 = t_60;
float t_61 = v3.f2;
float t_62 = v3.f6;
float t_63 = tn_max_f32((v10 - v11), (1.0f));
v13 = ((t_61 + v4) + (((v11 - v12) * t_62) / t_63));
float t_64 = v3.f1;
float t_65 = v3.f3;
float t_66 = f__pad_flat_window(v0);
v14 = ((t_64 + t_65) - ((0.7f) * t_66));
int64_t t_67 = v3.f0;
int64_t t_68 = f__mix_flat_window(t_67, INT64_C(2));
v15 = t_68;
int32_t t_69 = v0->f13;
uint8_t t_70 = (t_69 == v2);
if (t_70) {
uint8_t t_71 = v0->f6;
t_70 = t_71;
}
uint8_t t_72 = t_70;
if (t_72) {
int64_t t_73 = v0->f14;
t_72 = (t_73 == INT64_C(0));
}
uint8_t t_74 = t_72;
if (t_74) {
float t_75 = v0->f2;
t_74 = (t_75 >= v14);
}
if (t_74) {
v0->f14 = v15;
float t_76 = v0->f3;
v0->f16 = (t_76 - v13);
}
int64_t t_77 = v0->f14;
if ((t_77 == v15)) {
float t_78 = v0->f3;
float t_79 = v0->f16;
float t_80 = v3.f2;
float t_81 = tn_max_f32((v11 - v12), (1.0f));
float t_82 = f_clamp_f32_(((((t_78 - t_79) - t_80) - v4) / t_81), (0.0f), (1.0f));
v3.f6 = (t_82 * (v10 - v11));
}
float t_83 = f__pad_flat_window(v0);
float t_84 = f__pad_flat_window(v0);
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(v1, v14, v13, (v14 + ((0.5f) * t_83)), (v13 + v12), INT64_C(4283387727), ((0.25f) * t_84));
}
uint8_t t_85 = ((uint8_t)tn_lt_f32((0.0f), v4));
if (t_85) {
t_85 = (!v5);
}
uint8_t t_86 = t_85;
if (t_86) {
int32_t t_87 = v3.f11;
t_86 = (t_87 == 0);
}
if (t_86) {
v16 = ((0.6f) * v4);
float t_88 = v3.f1;
float t_89 = v3.f3;
float t_90 = v3.f2;
f_path_point(v1, (t_88 + t_89), ((t_90 + v7) - v16));
float t_91 = v3.f1;
float t_92 = v3.f3;
float t_93 = v3.f2;
f_path_point(v1, (t_91 + t_92), (t_93 + v7));
float t_94 = v3.f1;
float t_95 = v3.f3;
float t_96 = v3.f2;
f_path_point(v1, ((t_94 + t_95) - v16), (t_96 + v7));
tn_ks = ks; tn_ksd = 0;
f_fill_flat_draw(v1, INT64_C(1341822530));
}
f_unclip(v1);
int32_t t_97 = v3.f9;
uint8_t t_98 = ((t_97 & 16) != 0);
if (t_98) {
int32_t t_99 = v0->f13;
t_98 = (t_99 == v2);
}
uint8_t t_100 = t_98;
if (t_100) {
uint8_t t_101 = v0->f6;
t_100 = t_101;
}
uint8_t t_102 = t_100;
if (t_102) {
int64_t t_103 = v0->f14;
t_102 = (t_103 == INT64_C(0));
}
uint8_t t_104 = t_102;
if (t_104) {
float t_105 = v0->f3;
float t_106 = v3.f2;
t_104 = ((uint8_t)tn_lt_f32(t_105, (t_106 + v4)));
}
uint8_t t_107 = t_104;
if (t_107) {
float t_108 = v0->f2;
float t_109 = v3.f1;
float t_110 = v3.f3;
t_107 = (t_108 >= ((t_109 + t_110) - v4));
}
v17 = t_107;
int32_t t_111 = v0->f13;
uint8_t t_112 = (t_111 == v2);
if (t_112) {
uint8_t t_113 = v0->f6;
t_112 = t_113;
}
uint8_t t_114 = t_112;
if (t_114) {
int64_t t_115 = v0->f14;
t_114 = (t_115 == INT64_C(0));
}
if (t_114) {
int64_t t_116;
int32_t t_117 = v3.f9;
uint8_t t_118 = ((t_117 & 4) != 0);
if (!t_118) {
t_118 = v17;
}
uint8_t t_119 = t_118;
switch (t_119) {
case INT64_C(1):
{
int64_t t_120 = v3.f0;
int64_t t_121 = f__mix_flat_window(t_120, INT64_C(3));
t_116 = t_121;
break;
}
default: {
int64_t t_122 = v3.f0;
t_116 = t_122;
break;
}
}
v0->f14 = t_116;
float t_123 = v0->f2;
float t_124 = v3.f1;
v0->f15 = (t_123 - t_124);
float t_125 = v0->f3;
float t_126 = v3.f2;
v0->f16 = (t_125 - t_126);
f__leave_flat_window(v0);
v0->f64 = INT64_C(0);
}
tn_arr * t_127 = v0->f17;
int64_t t_128 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)t_127->len, 0)) tn_panic(1, 16122905007, t_128, t_127->len);
((S_flat_window__Window *)t_127->p)[t_128] = v3;
v0->f19 = (-1);
v0->f44 = 0;
return v17;
}
static void f__letters_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2, int64_t v3, tn_arr * v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_flat_draw_FlatDraw * t_1 = v0->f0;
S_flat_draw_FlatDraw * t_2 = v0->f0;
float t_3 = t_2->f1;
int64_t t_4;
int32_t t_5 = v0->f45;
uint8_t t_6 = (t_5 > 0);
switch (t_6) {
case INT64_C(1):
{
int64_t t_7 = tn_f2i(((0.6f) * ((float)((v3 >> (24 & 63)) & INT64_C(255)))));
t_4 = ((v3 & INT64_C(16777215)) | ((int64_t)((uint64_t)t_7 << (24 & 63))));
break;
}
default: {
t_4 = v3;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_letters_flat_draw(t_1, t_3, v1, v2, (0.0f), t_4, v4);
}
static inline float f__wide_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1) {
S_flat_draw_FlatDraw * t_1 = v0->f0;
S_flat_draw_FlatDraw * t_2 = v0->f0;
float t_3 = t_2->f1;
S_flat_draw_TextSize t_4 = f_text_size(t_1, t_3, (0.0f), v1);
float t_5 = t_4.f0;
return t_5;
}
static void f__put_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2) {
uint8_t t_1 = v0->f37;
if (t_1) {
float t_2 = v0->f32;
float t_3 = v0->f36;
v0->f54 = (t_2 + t_3);
float t_4 = v0->f31;
float t_5 = tn_max_f32(t_4, v2);
v0->f31 = t_5;
} else {
float t_6;
float t_7 = v0->f34;
float t_8 = v0->f30;
uint8_t t_9 = ((uint8_t)tn_lt_f32(t_8, t_7));
switch (t_9) {
case INT64_C(1):
{
float t_10 = v0->f34;
float t_11 = f__between_flat_window(v0);
t_6 = (t_10 + t_11);
break;
}
default: {
float t_12 = v0->f30;
t_6 = t_12;
break;
}
}
v0->f30 = t_6;
float t_13 = v0->f28;
float t_14 = v0->f35;
v0->f54 = (t_13 + t_14);
v0->f31 = v2;
}
v0->f37 = 0;
float t_15 = v0->f54;
float t_16 = floorf(t_15);
v0->f54 = t_16;
float t_17 = v0->f30;
float t_18 = v0->f46;
float t_19 = floorf((t_17 + t_18));
v0->f55 = t_19;
v0->f46 = (0.0f);
v0->f56 = v1;
v0->f57 = v2;
float t_20 = v0->f54;
v0->f32 = (t_20 + v1);
float t_21 = v0->f33;
float t_22 = v0->f32;
float t_23 = tn_max_f32(t_21, t_22);
v0->f33 = t_23;
float t_24 = v0->f34;
float t_25 = v0->f30;
float t_26 = v0->f31;
float t_27 = tn_max_f32(t_24, (t_25 + t_26));
v0->f34 = t_27;
v0->f58 = 0;
v0->f59 = 0;
v0->f60 = 0;
}
static inline void f__more_flat_window(S_flat_window_FlatWindows * v0, float v1) {
float t_1 = v0->f32;
v0->f32 = (t_1 + v1);
float t_2 = v0->f33;
float t_3 = v0->f32;
float t_4 = tn_max_f32(t_2, t_3);
v0->f33 = t_4;
}
static inline uint8_t f__pointed_flat_window(S_flat_window_FlatWindows * v0) {
int32_t t_1 = v0->f13;
int32_t t_2 = v0->f19;
uint8_t t_3 = (t_1 == t_2);
if (t_3) {
int32_t t_4 = v0->f45;
t_3 = (t_4 == 0);
}
uint8_t t_5 = t_3;
if (t_5) {
float t_6 = v0->f2;
float t_7 = v0->f54;
t_5 = (t_6 >= t_7);
}
uint8_t t_8 = t_5;
if (t_8) {
float t_9 = v0->f2;
float t_10 = v0->f54;
float t_11 = v0->f56;
t_8 = ((uint8_t)tn_lt_f32(t_9, (t_10 + t_11)));
}
uint8_t t_12 = t_8;
if (t_12) {
float t_13 = v0->f3;
float t_14 = v0->f55;
t_12 = (t_13 >= t_14);
}
uint8_t t_15 = t_12;
if (t_15) {
float t_16 = v0->f3;
float t_17 = v0->f55;
float t_18 = v0->f57;
t_15 = ((uint8_t)tn_lt_f32(t_16, (t_17 + t_18)));
}
uint8_t t_19 = t_15;
if (t_19) {
float t_20 = v0->f2;
float t_21 = v0->f22;
t_19 = (t_20 >= t_21);
}
uint8_t t_22 = t_19;
if (t_22) {
float t_23 = v0->f2;
float t_24 = v0->f24;
t_22 = ((uint8_t)tn_lt_f32(t_23, t_24));
}
uint8_t t_25 = t_22;
if (t_25) {
float t_26 = v0->f3;
float t_27 = v0->f23;
t_25 = (t_26 >= t_27);
}
uint8_t t_28 = t_25;
if (t_28) {
float t_29 = v0->f3;
float t_30 = v0->f25;
t_28 = ((uint8_t)tn_lt_f32(t_29, t_30));
}
return t_28;
}
static inline void f__note_flat_window(S_flat_window_FlatWindows * v0, int64_t v1, uint8_t v2) {
if (v2) {
v0->f61 = v1;
}
uint8_t t_1 = v0->f59;
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = v0->f7;
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (t_4) {
int64_t t_5 = v0->f61;
t_4 = (t_5 == v1);
}
if (t_4) {
v0->f61 = INT64_C(0);
v0->f60 = 1;
}
}
static inline uint8_t f__press_flat_window(S_flat_window_FlatWindows * v0, int64_t v1) {
uint8_t t_1 = f__pointed_flat_window(v0);
uint8_t t_2 = t_1;
if (t_2) {
int64_t t_3 = v0->f14;
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
int64_t t_5 = v0->f14;
t_4 = (t_5 == v1);
}
t_2 = t_4;
}
v0->f58 = t_2;
uint8_t t_6 = v0->f58;
uint8_t t_7 = t_6;
if (t_7) {
uint8_t t_8 = v0->f6;
t_7 = t_8;
}
uint8_t t_9 = t_7;
if (t_9) {
int64_t t_10 = v0->f14;
t_9 = (t_10 == INT64_C(0));
}
if (t_9) {
v0->f14 = v1;
float t_11 = v0->f2;
float t_12 = v0->f54;
v0->f15 = (t_11 - t_12);
int64_t t_13 = v0->f65;
if ((t_13 != v1)) {
f__leave_flat_window(v0);
}
}
int64_t t_14 = v0->f14;
v0->f59 = (t_14 == v1);
uint8_t t_15 = v0->f59;
uint8_t t_16 = t_15;
if (t_16) {
uint8_t t_17 = v0->f6;
t_16 = t_17;
}
if (t_16) {
v0->f61 = INT64_C(0);
}
uint8_t t_18 = v0->f59;
uint8_t t_19 = t_18;
if (t_19) {
uint8_t t_20 = v0->f7;
t_19 = t_20;
}
uint8_t t_21 = t_19;
if (t_21) {
uint8_t t_22 = v0->f58;
t_21 = t_22;
}
return t_21;
}
static void f_text_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, int64_t v2, tn_arr * v3) {
int64_t v4;
float v5;
float v6;
S_flat_draw_TextSize v7;
uint8_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1;
uint8_t t_2 = ((v1 & 1) != 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = INT64_C(4287927444);
break;
}
default: {
int64_t t_3;
uint8_t t_4 = (v2 == INT64_C(0));
switch (t_4) {
case INT64_C(1):
{
int64_t t_5 = f__ink(v0);
t_3 = t_5;
break;
}
default: {
t_3 = v2;
break;
}
}
t_1 = t_3;
break;
}
}
v4 = t_1;
float t_6;
uint8_t t_7 = v0->f37;
uint8_t t_8 = t_7;
switch (t_8) {
case INT64_C(1):
{
float t_9 = v0->f32;
float t_10 = v0->f36;
t_6 = (t_9 + t_10);
break;
}
default: {
float t_11 = v0->f28;
float t_12 = v0->f35;
t_6 = (t_11 + t_12);
break;
}
}
v5 = t_6;
float t_13;
uint8_t t_14 = ((v1 & 2) == 0);
switch (t_14) {
case INT64_C(1):
{
t_13 = (0.0f);
break;
}
default: {
float t_15;
float t_16 = v0->f41;
uint8_t t_17 = ((uint8_t)tn_lt_f32((0.0f), t_16));
switch (t_17) {
case INT64_C(1):
{
float t_18 = v0->f41;
t_15 = t_18;
break;
}
default: {
float t_19 = v0->f29;
S_flat_draw_FlatDraw * t_20 = v0->f0;
float t_21 = t_20->f1;
float t_22 = tn_max_f32((t_19 - v5), ((4.0f) * t_21));
t_15 = t_22;
break;
}
}
t_13 = t_15;
break;
}
}
v6 = t_13;
v0->f41 = (0.0f);
S_flat_draw_FlatDraw * t_23 = v0->f0;
S_flat_draw_FlatDraw * t_24 = v0->f0;
float t_25 = t_24->f1;
S_flat_draw_TextSize t_26 = f_text_size(t_23, t_25, v6, v3);
v7 = t_26;
uint8_t t_27 = ((v1 & 4) != 0);
if (!t_27) {
uint8_t t_28 = v0->f37;
uint8_t t_29 = t_28;
if (t_29) {
float t_30 = v0->f31;
float t_31 = f__high_flat_window(v0);
t_29 = (t_30 >= t_31);
}
t_27 = t_29;
}
v8 = t_27;
float t_32 = v7.f0;
float t_33;
uint8_t t_34 = v8;
switch (t_34) {
case INT64_C(1):
{
float t_35 = v7.f1;
float t_36 = f__high_flat_window(v0);
float t_37 = tn_max_f32(t_35, t_36);
t_33 = t_37;
break;
}
default: {
float t_38 = v7.f1;
t_33 = t_38;
break;
}
}
f__put_flat_window(v0, t_32, t_33);
float t_39 = v0->f55;
float t_40 = v0->f25;
uint8_t t_41 = ((uint8_t)tn_lt_f32(t_40, t_39));
if (!t_41) {
float t_42 = v0->f55;
float t_43 = v0->f57;
float t_44 = v0->f23;
t_41 = ((uint8_t)tn_lt_f32((t_42 + t_43), t_44));
}
if (t_41) {
return;
}
uint8_t t_45 = f__pointed_flat_window(v0);
v0->f58 = t_45;
S_flat_draw_FlatDraw * t_46 = v0->f0;
S_flat_draw_FlatDraw * t_47 = v0->f0;
float t_48 = t_47->f1;
float t_49 = v0->f54;
float t_50 = v0->f55;
float t_51;
uint8_t t_52 = v8;
switch (t_52) {
case INT64_C(1):
{
float t_53 = f__above_flat_window(v0);
t_51 = t_53;
break;
}
default: {
t_51 = (0.0f);
break;
}
}
int64_t t_54;
int32_t t_55 = v0->f45;
uint8_t t_56 = (t_55 > 0);
switch (t_56) {
case INT64_C(1):
{
t_54 = INT64_C(4287927444);
break;
}
default: {
t_54 = v4;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_letters_flat_draw(t_46, t_48, t_49, (t_50 + t_51), v6, t_54, v3);
}
static inline float f__item_wide(S_flat_window_FlatWindows * v0) {
float v1;
S_flat_window__Window v2;
float v3;
float t_1 = v0->f29;
float t_2;
uint8_t t_3 = v0->f37;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
float t_5 = v0->f32;
float t_6 = v0->f36;
t_2 = (t_5 + t_6);
break;
}
default: {
float t_7 = v0->f28;
float t_8 = v0->f35;
t_2 = (t_7 + t_8);
break;
}
}
v1 = (t_1 - t_2);
tn_arr * t_9 = v0->f17;
int32_t t_10 = v0->f19;
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16122905090, t_11, t_9->len);
S_flat_window__Window t_12 = ((S_flat_window__Window *)t_9->p)[t_11];
v2 = t_12;
float t_13 = v0->f41;
v3 = t_13;
v0->f41 = (0.0f);
float t_14;
uint8_t t_15 = ((uint8_t)tn_lt_f32((0.0f), v3));
switch (t_15) {
case INT64_C(1):
{
t_14 = v3;
break;
}
default: {
float t_16;
uint8_t t_17 = ((uint8_t)tn_lt_f32(v3, (0.0f)));
switch (t_17) {
case INT64_C(1):
{
S_flat_draw_FlatDraw * t_18 = v0->f0;
float t_19 = t_18->f1;
float t_20 = tn_max_f32(((v1 + v3) + (1.0f)), ((4.0f) * t_19));
t_16 = t_20;
break;
}
default: {
float t_21;
int32_t t_22 = v2.f11;
uint8_t t_23 = (t_22 != 0);
switch (t_23) {
case INT64_C(1):
{
S_flat_draw_FlatDraw * t_24 = v0->f0;
float t_25 = t_24->f1;
t_21 = ((16.0f) * t_25);
break;
}
default: {
float t_26 = v0->f29;
float t_27 = v0->f28;
float t_28 = floorf(((0.65f) * (t_26 - t_27)));
t_21 = t_28;
break;
}
}
t_16 = t_21;
break;
}
}
t_14 = t_16;
break;
}
}
return t_14;
}
static inline uint8_t f_button_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, int64_t v2, float v3, float v4, int32_t v5) {
int64_t v6;
tn_arr * v7;
float v8;
float v9;
uint8_t v10;
uint8_t v11;
int64_t v12;
int64_t v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = f__id_flat_window(v0, v1);
v6 = t_1;
tn_arr * t_2 = f__label_flat_window(v1);
v7 = t_2;
float t_3 = f__wide_flat_window(v0, v7);
v8 = t_3;
float t_4 = f__across_flat_window(v0);
v9 = (v8 + ((2.0f) * t_4));
float t_5;
uint8_t t_6 = ((uint8_t)tn_lt_f32((0.0f), v3));
switch (t_6) {
case INT64_C(1):
{
t_5 = v3;
break;
}
default: {
float t_7;
uint8_t t_8 = ((uint8_t)tn_lt_f32(v3, (0.0f)));
switch (t_8) {
case INT64_C(1):
{
float t_9 = v0->f29;
float t_10;
uint8_t t_11 = v0->f37;
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
float t_13 = v0->f32;
float t_14 = v0->f36;
t_10 = (t_13 + t_14);
break;
}
default: {
float t_15 = v0->f28;
float t_16 = v0->f35;
t_10 = (t_15 + t_16);
break;
}
}
float t_17 = tn_max_f32((t_9 - t_10), v9);
t_7 = t_17;
break;
}
default: {
t_7 = v9;
break;
}
}
t_5 = t_7;
break;
}
}
float t_18;
uint8_t t_19 = ((uint8_t)tn_lt_f32((0.0f), v4));
switch (t_19) {
case INT64_C(1):
{
t_18 = v4;
break;
}
default: {
float t_20;
uint8_t t_21 = (v5 == 1);
switch (t_21) {
case INT64_C(1):
{
S_flat_draw_FlatDraw * t_22 = v0->f0;
float t_23 = t_22->f1;
t_20 = t_23;
break;
}
default: {
float t_24 = f__high_flat_window(v0);
t_20 = t_24;
break;
}
}
t_18 = t_20;
break;
}
}
f__put_flat_window(v0, t_5, t_18);
uint8_t t_25 = f__press_flat_window(v0, v6);
v10 = t_25;
if ((v5 == 2)) {
return v10;
}
uint8_t t_26 = (v2 == INT64_C(0));
if (t_26) {
int64_t t_27 = v0->f51;
t_26 = (t_27 != INT64_C(0));
}
v11 = t_26;
int64_t t_28;
uint8_t t_29 = (v2 != INT64_C(0));
switch (t_29) {
case INT64_C(1):
{
t_28 = v2;
break;
}
default: {
int64_t t_30;
uint8_t t_31 = v11;
switch (t_31) {
case INT64_C(1):
{
int64_t t_32 = v0->f51;
t_30 = t_32;
break;
}
default: {
t_30 = INT64_C(1727698498);
break;
}
}
t_28 = t_30;
break;
}
}
v12 = t_28;
int64_t t_33;
uint8_t t_34 = v11;
switch (t_34) {
case INT64_C(1):
{
int64_t t_35 = f__denser(v12, 2);
t_33 = t_35;
break;
}
default: {
int64_t t_36;
uint8_t t_37 = (v2 == INT64_C(0));
switch (t_37) {
case INT64_C(1):
{
t_36 = INT64_C(4294612546);
break;
}
default: {
int64_t t_38 = f__lighter(v2);
t_36 = t_38;
break;
}
}
t_33 = t_36;
break;
}
}
v13 = t_33;
S_flat_draw_FlatDraw * t_39 = v0->f0;
float t_40 = v0->f54;
float t_41 = v0->f55;
float t_42 = v0->f54;
float t_43 = v0->f56;
float t_44 = v0->f55;
float t_45 = v0->f57;
int64_t t_46;
uint8_t t_47 = v0->f59;
uint8_t t_48 = t_47;
if (t_48) {
uint8_t t_49 = v0->f58;
t_48 = t_49;
}
uint8_t t_50 = t_48;
switch (t_50) {
case INT64_C(1):
{
int64_t t_51;
uint8_t t_52 = v11;
switch (t_52) {
case INT64_C(1):
{
int64_t t_53 = f__denser(v12, 3);
t_51 = t_53;
break;
}
default: {
int64_t t_54;
uint8_t t_55 = (v2 == INT64_C(0));
switch (t_55) {
case INT64_C(1):
{
t_54 = INT64_C(4294608655);
break;
}
default: {
t_54 = v13;
break;
}
}
t_51 = t_54;
break;
}
}
t_46 = t_51;
break;
}
default: {
int64_t t_56;
uint8_t t_57 = v0->f58;
uint8_t t_58 = t_57;
switch (t_58) {
case INT64_C(1):
{
t_56 = v13;
break;
}
default: {
t_56 = v12;
break;
}
}
t_46 = t_56;
break;
}
}
float t_59 = f__soft_flat_window(v0);
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(t_39, t_40, t_41, (t_42 + t_43), (t_44 + t_45), t_46, t_59);
float t_60 = v0->f54;
float t_61 = v0->f56;
float t_62 = v0->f55;
float t_63 = v0->f57;
S_flat_draw_FlatDraw * t_64 = v0->f0;
float t_65 = t_64->f1;
int64_t t_66 = f__ink(v0);
tn_ks = ks; tn_ksd = 0;
f__letters_flat_window(v0, (t_60 + ((0.5f) * (t_61 - v8))), (t_62 + ((0.5f) * (t_63 - t_65))), t_66, v7);
return v10;
}
static inline int64_t f__denser(int64_t v0, int32_t v1) {
int64_t t_1 = (((v0 >> (24 & 63)) & INT64_C(255)) * ((int64_t)v1));
int64_t t_2 = INT64_C(255);
int64_t t_3 = t_2 < t_1 ? t_2 : t_1;
return ((v0 & INT64_C(16777215)) | ((int64_t)((uint64_t)t_3 << (24 & 63))));
}
static inline int64_t f__lighter(int64_t v0) {
int64_t v1;
int32_t v2;
v1 = (v0 & INT64_C(4278190080));
{
for (v2 = 0; v2 < 3; v2++) {
int64_t t_1 = (((v0 >> ((8 * v2) & 63)) & INT64_C(255)) * INT64_C(5));
int64_t t_2 = INT64_C(4);
int64_t t_3 = ((t_1 / t_2) + INT64_C(10));
int64_t t_4 = INT64_C(255);
int64_t t_5 = t_4 < t_3 ? t_4 : t_3;
v1 = (v1 | ((int64_t)((uint64_t)t_5 << ((8 * v2) & 63))));
}

}

return v1;
}
static void f__field_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2, float v3, float v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = v0->f52;
if ((t_1 != INT64_C(0))) {
S_flat_draw_FlatDraw * t_2 = v0->f0;
int64_t t_3 = v0->f52;
float t_4 = f__soft_flat_window(v0);
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(t_2, v1, v2, (v1 + v3), (v2 + v4), t_3, t_4);
return;
}
S_flat_draw_FlatDraw * t_5 = v0->f0;
int64_t t_6;
uint8_t t_7 = v0->f59;
uint8_t t_8 = t_7;
switch (t_8) {
case INT64_C(1):
{
t_6 = INT64_C(4286075958);
break;
}
default: {
int64_t t_9;
uint8_t t_10 = v0->f58;
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = INT64_C(4283383856);
break;
}
default: {
t_9 = INT64_C(4279900698);
break;
}
}
t_6 = t_9;
break;
}
}
float t_12 = f__soft_flat_window(v0);
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(t_5, v1, v2, (v1 + v3), (v2 + v4), t_6, t_12);
}
static void f__beside_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1) {
tn_arr * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = f__label_flat_window(v1);
v2 = t_1;
int32_t t_2 = v2->len;
if ((t_2 == 0)) {
return;
}
float t_3 = v0->f54;
float t_4 = v0->f56;
float t_5 = f__between_flat_window(v0);
float t_6 = v0->f55;
float t_7 = f__above_flat_window(v0);
int64_t t_8 = f__ink(v0);
tn_ks = ks; tn_ksd = 0;
f__letters_flat_window(v0, ((t_3 + t_4) + t_5), (t_6 + t_7), t_8, v2);
float t_9 = f__between_flat_window(v0);
float t_10 = f__wide_flat_window(v0, v2);
f__more_flat_window(v0, (t_9 + t_10));
}
static inline uint8_t f_check_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, uint8_t v2) {
int64_t v3;
float v4;
tn_arr * v5;
uint8_t v6;
float v7;
float v8;
float v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = f__id_flat_window(v0, v1);
v3 = t_1;
float t_2 = f__high_flat_window(v0);
v4 = t_2;
tn_arr * t_3 = f__label_flat_window(v1);
v5 = t_3;
float t_4;
int32_t t_5 = v5->len;
uint8_t t_6 = (t_5 > 0);
switch (t_6) {
case INT64_C(1):
{
float t_7 = f__between_flat_window(v0);
float t_8 = f__wide_flat_window(v0, v5);
t_4 = (t_7 + t_8);
break;
}
default: {
t_4 = (0.0f);
break;
}
}
f__put_flat_window(v0, (v4 + t_4), v4);
uint8_t t_9 = f__press_flat_window(v0, v3);
v6 = t_9;
float t_10 = v0->f54;
float t_11 = v0->f55;
tn_ks = ks; tn_ksd = 0;
f__field_flat_window(v0, t_10, t_11, v4, v4);
if ((v6 != v2)) {
float t_12 = v0->f54;
v7 = t_12;
float t_13 = v0->f55;
v8 = t_13;
float t_14 = v0->f1;
float t_15 = tn_max_f32((v4 * (0.1f)), t_14);
v9 = t_15;
S_flat_draw_FlatDraw * t_16 = v0->f0;
tn_ks = ks; tn_ksd = 0;
f_line_flat_draw(t_16, (v7 + (v4 * (0.22f))), (v8 + (v4 * (0.5f))), (v7 + (v4 * (0.42f))), (v8 + (v4 * (0.7f))), INT64_C(4294612546), v9);
S_flat_draw_FlatDraw * t_17 = v0->f0;
tn_ks = ks; tn_ksd = 0;
f_line_flat_draw(t_17, (v7 + (v4 * (0.42f))), (v8 + (v4 * (0.7f))), (v7 + (v4 * (0.78f))), (v8 + (v4 * (0.28f))), INT64_C(4294612546), v9);
}
float t_18 = v0->f54;
float t_19 = f__between_flat_window(v0);
float t_20 = v0->f55;
float t_21 = f__above_flat_window(v0);
int64_t t_22 = f__ink(v0);
tn_ks = ks; tn_ksd = 0;
f__letters_flat_window(v0, ((t_18 + v4) + t_19), (t_20 + t_21), t_22, v5);
return v6;
}
static inline int32_t f__split_flat_window(tn_arr * v0) {
int32_t v1;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v1 = 0; v1 < t_2; v1++) {
int32_t t_4 = ((tn_u8 *)d_3)[(int64_t)v1];
if ((t_4 == 0)) {
return v1;
}
}
} else {
for (v1 = 0; v1 < t_2; v1++) {
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 16122905156, t_5, l_3);
int32_t t_6 = ((tn_u8 *)d_3)[t_5];
if ((t_6 == 0)) {
return v1;
}
}

}

int32_t t_7 = v0->len;
return t_7;
}
static inline uint8_t f_slide_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, tn_arr * v2, uint8_t v3) {
int32_t v4;
tn_arr * v5;
int64_t v6;
float v7;
float v8;
float v9;
float v10;
float v11;
float v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__split_flat_window(v1);
v4 = t_1;
tn_arr * t_2 = tn_arr_slice(v1, 0, (int64_t)v4, 1, 5151, 16122905163);
v5 = t_2;
int64_t t_3 = f__id_flat_window(v0, v5);
v6 = t_3;
float t_4 = f__item_wide(v0);
float t_5 = f__high_flat_window(v0);
f__put_flat_window(v0, t_4, t_5);
uint8_t t_6 = f__press_flat_window(v0, v6);
float t_7 = v0->f1;
float t_8 = v0->f56;
float t_9 = tn_min_f32(((12.0f) * t_7), t_8);
v7 = t_9;
float t_10 = v0->f56;
v8 = ((t_10 - v7) - (4.0f));
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905169, t_11, v2->len);
float t_12 = ((float *)v2->p)[t_11];
v9 = t_12;
uint8_t t_13 = v0->f59;
uint8_t t_14 = t_13;
if (t_14) {
uint8_t t_15 = v0->f5;
uint8_t t_16 = t_15;
if (!t_16) {
uint8_t t_17 = v0->f7;
t_16 = t_17;
}
t_14 = t_16;
}
if (t_14) {
float t_18 = v0->f2;
float t_19 = v0->f54;
float t_20 = tn_max_f32(v8, (1.0f));
float t_21 = f_clamp_f32_(((((t_18 - t_19) - (2.0f)) - ((0.5f) * v7)) / t_20), (0.0f), (1.0f));
v10 = t_21;
int64_t t_22 = (int64_t)0;
int64_t t_23 = (int64_t)1;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905172, t_23, v2->len);
float t_24 = ((float *)v2->p)[t_23];
int64_t t_25 = (int64_t)2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905172, t_25, v2->len);
float t_26 = ((float *)v2->p)[t_25];
int64_t t_27 = (int64_t)1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905172, t_27, v2->len);
float t_28 = ((float *)v2->p)[t_27];
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905172, t_22, v2->len);
((float *)v2->p)[t_22] = (t_24 + ((t_26 - t_28) * v10));
if (v3) {
int64_t t_29 = (int64_t)0;
int64_t t_30 = (int64_t)0;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905173, t_30, v2->len);
float t_31 = ((float *)v2->p)[t_30];
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905173, t_29, v2->len);
((float *)v2->p)[t_29] = (f_roundf_math(t_31));
}
}
float t_32 = v0->f54;
float t_33 = v0->f55;
float t_34 = v0->f56;
float t_35 = v0->f57;
tn_ks = ks; tn_ksd = 0;
f__field_flat_window(v0, t_32, t_33, t_34, t_35);
float t_36;
int64_t t_37 = (int64_t)2;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905176, t_37, v2->len);
float t_38 = ((float *)v2->p)[t_37];
int64_t t_39 = (int64_t)1;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905176, t_39, v2->len);
float t_40 = ((float *)v2->p)[t_39];
uint8_t t_41 = (t_38 != t_40);
switch (t_41) {
case INT64_C(1):
{
int64_t t_42 = (int64_t)0;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905176, t_42, v2->len);
float t_43 = ((float *)v2->p)[t_42];
int64_t t_44 = (int64_t)1;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905176, t_44, v2->len);
float t_45 = ((float *)v2->p)[t_44];
int64_t t_46 = (int64_t)2;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905176, t_46, v2->len);
float t_47 = ((float *)v2->p)[t_46];
int64_t t_48 = (int64_t)1;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905176, t_48, v2->len);
float t_49 = ((float *)v2->p)[t_48];
float t_50 = f_clamp_f32_(((t_43 - t_45) / (t_47 - t_49)), (0.0f), (1.0f));
t_36 = t_50;
break;
}
default: {
t_36 = (0.0f);
break;
}
}
v11 = t_36;
float t_51 = v0->f54;
v12 = ((t_51 + (2.0f)) + (v8 * v11));
S_flat_draw_FlatDraw * t_52 = v0->f0;
float t_53 = v0->f55;
float t_54 = v0->f55;
float t_55 = v0->f57;
int64_t t_56;
uint8_t t_57 = v0->f59;
uint8_t t_58 = t_57;
switch (t_58) {
case INT64_C(1):
{
t_56 = INT64_C(4294612546);
break;
}
default: {
t_56 = INT64_C(4292904253);
break;
}
}
float t_59 = v0->f1;
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(t_52, v12, (t_53 + (2.0f)), (v12 + v7), ((t_54 + t_55) - (2.0f)), t_56, ((4.0f) * t_59));
tn_ks = ks; tn_ksd = 0;
f__value_flat_window(v0, v1, v4);
tn_ks = ks; tn_ksd = 0;
f__beside_flat_window(v0, v5);
int64_t t_60 = (int64_t)0;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905181, t_60, v2->len);
float t_61 = ((float *)v2->p)[t_60];
f__note_flat_window(v0, v6, (t_61 != v9));
int64_t t_62 = (int64_t)0;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905182, t_62, v2->len);
float t_63 = ((float *)v2->p)[t_62];
return (t_63 != v9);
}
static void f__value_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, int32_t v2) {
tn_arr * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_1), 0)) tn_panic(217, 16122905186, 0, 0);
int32_t t_2 = v1->len;
if ((t_1 >= t_2)) {
return;
}
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_3), 0)) tn_panic(217, 16122905187, 0, 0);
int32_t t_4 = v1->len;
tn_arr * t_5 = tn_arr_slice(v1, t_3, (int64_t)t_4, 1, 5151, 16122905187);
v3 = t_5;
float t_6 = v0->f54;
float t_7 = v0->f56;
float t_8 = f__wide_flat_window(v0, v3);
float t_9 = v0->f55;
float t_10 = f__above_flat_window(v0);
int64_t t_11 = f__ink(v0);
tn_ks = ks; tn_ksd = 0;
f__letters_flat_window(v0, (t_6 + ((0.5f) * (t_7 - t_8))), (t_9 + t_10), t_11, v3);
}
static inline uint8_t f_drag_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
int64_t v5;
float v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__split_flat_window(v1);
v3 = t_1;
tn_arr * t_2 = tn_arr_slice(v1, 0, (int64_t)v3, 1, 5151, 16122905194);
v4 = t_2;
int64_t t_3 = f__id_flat_window(v0, v4);
v5 = t_3;
float t_4 = f__item_wide(v0);
float t_5 = f__high_flat_window(v0);
f__put_flat_window(v0, t_4, t_5);
uint8_t t_6 = f__press_flat_window(v0, v5);
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905198, t_7, v2->len);
float t_8 = ((float *)v2->p)[t_7];
v6 = t_8;
uint8_t t_9 = v0->f59;
uint8_t t_10 = t_9;
if (t_10) {
uint8_t t_11 = v0->f6;
t_10 = (!t_11);
}
if (t_10) {
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905200, t_12, v2->len);
float t_13 = ((float *)v2->p)[t_12];
float t_14 = v0->f10;
int64_t t_15 = (int64_t)3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905200, t_15, v2->len);
float t_16 = ((float *)v2->p)[t_15];
((float *)v2->p)[t_12] = (t_13 + (t_14 * t_16));
int64_t t_17 = (int64_t)1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905201, t_17, v2->len);
float t_18 = ((float *)v2->p)[t_17];
int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905201, t_19, v2->len);
float t_20 = ((float *)v2->p)[t_19];
if (((uint8_t)tn_lt_f32(t_18, t_20))) {
int64_t t_21 = (int64_t)0;
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905201, t_22, v2->len);
float t_23 = ((float *)v2->p)[t_22];
int64_t t_24 = (int64_t)1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905201, t_24, v2->len);
float t_25 = ((float *)v2->p)[t_24];
int64_t t_26 = (int64_t)2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905201, t_26, v2->len);
float t_27 = ((float *)v2->p)[t_26];
float t_28 = f_clamp_f32_(t_23, t_25, t_27);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905201, t_21, v2->len);
((float *)v2->p)[t_21] = t_28;
}
}
float t_29 = v0->f54;
float t_30 = v0->f55;
float t_31 = v0->f56;
float t_32 = v0->f57;
tn_ks = ks; tn_ksd = 0;
f__field_flat_window(v0, t_29, t_30, t_31, t_32);
tn_ks = ks; tn_ksd = 0;
f__value_flat_window(v0, v1, v3);
tn_ks = ks; tn_ksd = 0;
f__beside_flat_window(v0, v4);
int64_t t_33 = (int64_t)0;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905206, t_33, v2->len);
float t_34 = ((float *)v2->p)[t_33];
f__note_flat_window(v0, v5, (t_34 != v6));
int64_t t_35 = (int64_t)0;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905207, t_35, v2->len);
float t_36 = ((float *)v2->p)[t_35];
return (t_36 != v6);
}
static void f__arrow_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2, uint8_t v3) {
float v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_flat_draw_FlatDraw * t_1 = v0->f0;
float t_2 = t_1->f1;
v4 = ((0.3f) * t_2);
if (v3) {
S_flat_draw_FlatDraw * t_3 = v0->f0;
f_path_point(t_3, (v1 - v4), (v2 - ((0.5f) * v4)));
S_flat_draw_FlatDraw * t_4 = v0->f0;
f_path_point(t_4, (v1 + v4), (v2 - ((0.5f) * v4)));
S_flat_draw_FlatDraw * t_5 = v0->f0;
f_path_point(t_5, v1, (v2 + ((0.8f) * v4)));
} else {
S_flat_draw_FlatDraw * t_6 = v0->f0;
f_path_point(t_6, (v1 - ((0.5f) * v4)), (v2 - v4));
S_flat_draw_FlatDraw * t_7 = v0->f0;
f_path_point(t_7, (v1 + ((0.8f) * v4)), v2);
S_flat_draw_FlatDraw * t_8 = v0->f0;
f_path_point(t_8, (v1 - ((0.5f) * v4)), (v2 + v4));
}
S_flat_draw_FlatDraw * t_9 = v0->f0;
tn_ks = ks; tn_ksd = 0;
f_fill_flat_draw(t_9, INT64_C(4294967295));
}
static inline uint8_t f_header_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, uint8_t v2, uint8_t v3) {
int64_t v4;
tn_arr * v5;
float v6;
float v7;
float v8;
uint8_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = f__id_flat_window(v0, v1);
v4 = t_1;
tn_arr * t_2 = f__label_flat_window(v1);
v5 = t_2;
float t_3;
uint8_t t_4 = v3;
switch (t_4) {
case INT64_C(1):
{
S_flat_draw_FlatDraw * t_5 = v0->f0;
float t_6 = t_5->f1;
float t_7 = v0->f1;
t_3 = (t_6 + ((2.0f) * t_7));
break;
}
default: {
float t_8 = f__high_flat_window(v0);
t_3 = t_8;
break;
}
}
v6 = t_3;
float t_9;
uint8_t t_10 = v0->f37;
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
float t_12 = v0->f32;
float t_13 = v0->f36;
t_9 = (t_12 + t_13);
break;
}
default: {
float t_14 = v0->f28;
float t_15 = v0->f35;
t_9 = (t_14 + t_15);
break;
}
}
v7 = t_9;
S_flat_draw_FlatDraw * t_16 = v0->f0;
float t_17 = t_16->f1;
float t_18 = f__wide_flat_window(v0, v5);
float t_19 = f__across_flat_window(v0);
v8 = ((((1.4f) * t_17) + t_18) + t_19);
f__put_flat_window(v0, v8, v6);
uint8_t t_20 = (!v3);
if (!t_20) {
tn_arr * t_21 = v0->f17;
int32_t t_22 = v0->f19;
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16122905232, t_23, t_21->len);
int32_t t_24 = ((S_flat_window__Window *)t_21->p)[t_23].f11;
t_20 = (t_24 == 0);
}
if (t_20) {
float t_25 = v0->f29;
float t_26 = tn_max_f32((t_25 - v7), v8);
v0->f56 = t_26;
}
uint8_t t_27 = f__press_flat_window(v0, v4);
if (t_27) {
f__turn_flat_window(v0, v4);
}
int32_t t_28 = f__is_turned(v0, v4);
v9 = (v2 != (t_28 >= 0));
uint8_t t_29 = (!v3);
if (!t_29) {
uint8_t t_30 = v0->f58;
t_29 = t_30;
}
if (t_29) {
S_flat_draw_FlatDraw * t_31 = v0->f0;
float t_32 = v0->f54;
float t_33 = v0->f55;
float t_34 = v0->f54;
float t_35 = v0->f56;
float t_36 = v0->f55;
float t_37 = v0->f57;
int64_t t_38;
uint8_t t_39 = v0->f59;
uint8_t t_40 = t_39;
switch (t_40) {
case INT64_C(1):
{
t_38 = INT64_C(4294612546);
break;
}
default: {
int64_t t_41;
uint8_t t_42 = v0->f58;
uint8_t t_43 = t_42;
switch (t_43) {
case INT64_C(1):
{
t_41 = INT64_C(3438974530);
break;
}
default: {
t_41 = INT64_C(1341822530);
break;
}
}
t_38 = t_41;
break;
}
}
float t_44 = v0->f1;
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(t_31, t_32, t_33, (t_34 + t_35), (t_36 + t_37), t_38, ((4.0f) * t_44));
}
float t_45 = v0->f54;
S_flat_draw_FlatDraw * t_46 = v0->f0;
float t_47 = t_46->f1;
float t_48 = v0->f55;
float t_49 = v0->f57;
tn_ks = ks; tn_ksd = 0;
f__arrow_flat_window(v0, (t_45 + ((0.6f) * t_47)), (t_48 + ((0.5f) * t_49)), v9);
float t_50 = v0->f54;
S_flat_draw_FlatDraw * t_51 = v0->f0;
float t_52 = t_51->f1;
float t_53 = v0->f55;
float t_54 = v0->f57;
S_flat_draw_FlatDraw * t_55 = v0->f0;
float t_56 = t_55->f1;
int64_t t_57 = f__ink(v0);
tn_ks = ks; tn_ksd = 0;
f__letters_flat_window(v0, (t_50 + ((1.4f) * t_52)), (t_53 + ((0.5f) * (t_54 - t_56))), t_57, v5);
uint8_t t_58 = v3;
if (t_58) {
t_58 = v9;
}
if (t_58) {
float t_59 = v0->f35;
float t_60 = f__step_flat_window(v0);
v0->f35 = (t_59 + t_60);
}
return v9;
}
static inline float f__step_flat_window(S_flat_window_FlatWindows * v0) {
S_flat_draw_FlatDraw * t_1 = v0->f0;
float t_2 = t_1->f1;
return ((1.25f) * t_2);
}
static inline uint8_t f_choice_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, uint8_t v2, float v3) {
int64_t v4;
tn_arr * v5;
float v6;
uint8_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = f__id_flat_window(v0, v1);
v4 = t_1;
tn_arr * t_2 = f__label_flat_window(v1);
v5 = t_2;
float t_3 = f__wide_flat_window(v0, v5);
v6 = t_3;
float t_4;
uint8_t t_5 = ((uint8_t)tn_lt_f32((0.0f), v3));
switch (t_5) {
case INT64_C(1):
{
t_4 = v3;
break;
}
default: {
t_4 = v6;
break;
}
}
S_flat_draw_FlatDraw * t_6 = v0->f0;
float t_7 = t_6->f1;
f__put_flat_window(v0, t_4, t_7);
if ((v3 <= (0.0f))) {
float t_8 = v0->f29;
float t_9 = v0->f54;
float t_10 = tn_max_f32((t_8 - t_9), v6);
v0->f56 = t_10;
}
uint8_t t_11 = f__press_flat_window(v0, v4);
v7 = t_11;
uint8_t t_12 = v2;
if (!t_12) {
uint8_t t_13 = v0->f58;
t_12 = t_13;
}
if (t_12) {
S_flat_draw_FlatDraw * t_14 = v0->f0;
float t_15 = v0->f54;
float t_16 = v0->f55;
float t_17 = v0->f54;
float t_18 = v0->f56;
float t_19 = v0->f55;
float t_20 = v0->f57;
int64_t t_21;
uint8_t t_22 = v0->f59;
uint8_t t_23 = t_22;
switch (t_23) {
case INT64_C(1):
{
t_21 = INT64_C(4294612546);
break;
}
default: {
int64_t t_24;
uint8_t t_25 = v0->f58;
uint8_t t_26 = t_25;
switch (t_26) {
case INT64_C(1):
{
t_24 = INT64_C(3438974530);
break;
}
default: {
t_24 = INT64_C(1341822530);
break;
}
}
t_21 = t_24;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(t_14, (t_15 - (2.0f)), (t_16 - (2.0f)), ((t_17 + t_18) + (2.0f)), ((t_19 + t_20) + (2.0f)), t_21, (0.0f));
}
float t_27 = v0->f54;
float t_28 = v0->f55;
int64_t t_29 = f__ink(v0);
tn_ks = ks; tn_ksd = 0;
f__letters_flat_window(v0, t_27, t_28, t_29, v5);
if (v7) {
v0->f64 = INT64_C(0);
}
return v7;
}
static inline uint8_t f_list_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1) {
int32_t v2;
tn_arr * v3;
int64_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__split_flat_window(v1);
v2 = t_1;
tn_arr * t_2 = tn_arr_slice(v1, 0, (int64_t)v2, 1, 5151, 16122905261);
v3 = t_2;
int64_t t_3 = f__id_flat_window(v0, v3);
v4 = t_3;
float t_4 = f__item_wide(v0);
float t_5 = f__high_flat_window(v0);
f__put_flat_window(v0, t_4, t_5);
uint8_t t_6 = f__press_flat_window(v0, v4);
if (t_6) {
int64_t t_7;
int64_t t_8 = v0->f64;
uint8_t t_9 = (t_8 == v4);
switch (t_9) {
case INT64_C(1):
{
t_7 = INT64_C(0);
break;
}
default: {
t_7 = v4;
break;
}
}
v0->f64 = t_7;
}
float t_10 = v0->f54;
float t_11 = v0->f55;
float t_12 = v0->f56;
float t_13 = v0->f57;
tn_ks = ks; tn_ksd = 0;
f__field_flat_window(v0, t_10, t_11, t_12, t_13);
S_flat_draw_FlatDraw * t_14 = v0->f0;
float t_15 = v0->f54;
float t_16 = v0->f55;
float t_17 = v0->f54;
float t_18 = v0->f56;
float t_19 = v0->f57;
float t_20 = v0->f55;
float t_21 = v0->f57;
f_clip_flat_draw(t_14, t_15, t_16, ((t_17 + t_18) - t_19), (t_20 + t_21));
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_22), 0)) tn_panic(217, 16122905267, 0, 0);
int32_t t_23 = v1->len;
if ((t_22 < t_23)) {
float t_24 = v0->f54;
float t_25 = f__across_flat_window(v0);
float t_26 = v0->f55;
float t_27 = f__above_flat_window(v0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_28), 0)) tn_panic(217, 16122905267, 0, 0);
int32_t t_29 = v1->len;
tn_arr * t_30 = tn_arr_slice(v1, t_28, (int64_t)t_29, 1, 5151, 16122905267);
tn_ks = ks; tn_ksd = 0;
f__letters_flat_window(v0, (t_24 + t_25), (t_26 + t_27), INT64_C(4294967295), t_30);
}
S_flat_draw_FlatDraw * t_31 = v0->f0;
f_unclip(t_31);
float t_32 = v0->f54;
float t_33 = v0->f56;
float t_34 = v0->f57;
float t_35 = v0->f55;
float t_36 = v0->f57;
tn_ks = ks; tn_ksd = 0;
f__arrow_flat_window(v0, ((t_32 + t_33) - ((0.5f) * t_34)), (t_35 + ((0.5f) * t_36)), 1);
tn_ks = ks; tn_ksd = 0;
f__beside_flat_window(v0, v3);
int64_t t_37 = v0->f64;
if ((t_37 != v4)) {
return 0;
}
float t_38 = v0->f35;
float t_39 = f__step_flat_window(v0);
v0->f35 = (t_38 + t_39);
return 1;
}
static void f_separator(S_flat_window_FlatWindows * v0) {
uint8_t v1;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f17;
int32_t t_2 = v0->f19;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16122905277, t_3, t_1->len);
int32_t t_4 = ((S_flat_window__Window *)t_1->p)[t_3].f11;
v1 = (t_4 != 0);
v0->f37 = 0;
f__put_flat_window(v0, (0.0f), (1.0f));
float t_5 = v0->f29;
float t_6;
uint8_t t_7 = v1;
switch (t_7) {
case INT64_C(1):
{
float t_8 = v0->f33;
t_6 = t_8;
break;
}
default: {
float t_9 = v0->f29;
t_6 = t_9;
break;
}
}
float t_10 = tn_max_f32(t_5, t_6);
float t_11 = v0->f54;
v0->f56 = (t_10 - t_11);
S_flat_draw_FlatDraw * t_12 = v0->f0;
float t_13 = v0->f54;
float t_14 = v0->f55;
float t_15 = v0->f54;
float t_16 = v0->f56;
float t_17 = v0->f55;
tn_ks = ks; tn_ksd = 0;
f_rect_flat_draw(t_12, t_13, t_14, (t_15 + t_16), (t_17 + (1.0f)), INT64_C(2155900526), (0.0f));
}
static void f_image_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905285, t_1, v2->len);
float t_2 = ((float *)v2->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905285, t_3, v2->len);
float t_4 = ((float *)v2->p)[t_3];
f__put_flat_window(v0, t_2, t_4);
uint8_t t_5 = f__pointed_flat_window(v0);
v0->f58 = t_5;
S_flat_draw_FlatDraw * t_6 = v0->f0;
float t_7 = v0->f54;
float t_8 = v0->f55;
float t_9 = v0->f54;
float t_10 = v0->f56;
float t_11 = v0->f55;
float t_12 = v0->f57;
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905287, t_13, v2->len);
float t_14 = ((float *)v2->p)[t_13];
int64_t t_15 = (int64_t)3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905287, t_15, v2->len);
float t_16 = ((float *)v2->p)[t_15];
int64_t t_17 = (int64_t)4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905287, t_17, v2->len);
float t_18 = ((float *)v2->p)[t_17];
int64_t t_19 = (int64_t)5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122905287, t_19, v2->len);
float t_20 = ((float *)v2->p)[t_19];
tn_ks = ks; tn_ksd = 0;
f_image_flat_draw(t_6, v1, t_7, t_8, (t_9 + t_10), (t_11 + t_12), t_14, t_16, t_18, t_20, INT64_C(4294967295));
}
static inline uint8_t f__drop_marked(S_flat_window_FlatWindows * v0) {
int32_t v1;
int32_t v2;
int32_t t_1 = v0->f69;
int32_t t_2 = v0->f70;
int32_t t_3 = t_2 < t_1 ? t_2 : t_1;
v1 = t_3;
int32_t t_4 = v0->f69;
int32_t t_5 = v0->f70;
int32_t t_6 = t_5 > t_4 ? t_5 : t_4;
v2 = t_6;
if ((v1 == v2)) {
return 0;
}
f__cut_flat_window(v0, v1, v2);
return 1;
}
static void f__cut_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1 = v0->f68;
int32_t t_2 = t_1;
int64_t t_3 = v2;
int64_t t_4 = v1;
int64_t t_5 = t_3 - t_4;
int64_t t_6 = INT64_C(0) - t_5;
tn_arr *r_7 = v0->f67; int64_t l_7 = r_7 ? r_7->len : 0; void *d_7 = r_7 ? r_7->p : 0;
tn_arr *r_8 = v0->f67; int64_t l_8 = r_8 ? r_8->len : 0; void *d_8 = r_8 ? r_8->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_5 == (int32_t)t_5 && tn_fits_int(t_6, v2, t_2) && tn_fits(t_6, v2, t_2, l_7) && tn_fits(INT64_C(0), v2, t_2, l_8), 1), 1, 1.0)) {
for (v3 = v2; v3 < t_2; v3++) {
int64_t t_9 = ((int64_t)v3 - ((int64_t)v2 - (int64_t)v1));
int32_t t_10 = ((int32_t *)d_8)[(int64_t)v3];
((int32_t *)d_7)[t_9] = t_10;
}
} else {
for (v3 = v2; v3 < t_2; v3++) {
tn_arr * t_11 = v0->f67;
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_12), 0)) tn_panic(217, 16122905301, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(v3, t_12, &t_13), 0)) tn_panic(217, 16122905301, 0, 0);
int64_t t_14 = (int64_t)t_13;
tn_arr * t_15 = v0->f67;
int64_t t_16 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16122905301, t_16, t_15->len);
int32_t t_17 = ((int32_t *)t_15->p)[t_16];
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16122905301, t_14, t_11->len);
((int32_t *)t_11->p)[t_14] = t_17;
}

}

int32_t t_18 = v0->f68;
int32_t t_19; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_19), 0)) tn_panic(217, 16122905302, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(t_18, t_19, &t_20), 0)) tn_panic(217, 16122905302, 0, 0);
v0->f68 = t_20;
v0->f69 = v1;
v0->f70 = v1;
v0->f71 = 1;
}
static inline int32_t f__line_start(S_flat_window_FlatWindows * v0, int32_t v1) {
int32_t v2;
v2 = v1;
for (;;) {
uint8_t t_1 = (v2 > 0);
if (t_1) {
tn_arr * t_2 = v0->f67;
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_3), 0)) tn_panic(217, 16122905310, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16122905310, t_4, t_2->len);
int32_t t_5 = ((int32_t *)t_2->p)[t_4];
t_1 = (t_5 != 10);
}
if (!t_1) break;
v2 = (v2 - 1);
}


return v2;
}
static inline int32_t f__line_end_flat_window(S_flat_window_FlatWindows * v0, int32_t v1) {
int32_t v2;
v2 = v1;
for (;;) {
int32_t t_1 = v0->f68;
uint8_t t_2 = (v2 < t_1);
if (t_2) {
tn_arr * t_3 = v0->f67;
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16122905316, t_4, t_3->len);
int32_t t_5 = ((int32_t *)t_3->p)[t_4];
t_2 = (t_5 != 10);
}
if (!t_2) break;
v2 = (v2 + 1);
}


return v2;
}
static inline int32_t f__moved_flat_window(S_flat_window_FlatWindows * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t t_1 = v0->f69;
v2 = t_1;
int32_t t_2 = f__line_start(v0, v2);
v3 = t_2;
int32_t t_3 = v1;
switch (t_3) {
case INT64_C(-1):
{
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_4), 0)) tn_panic(217, 16122905325, 0, 0);
int32_t t_5 = 0 > t_4 ? 0 : t_4;
return t_5;
break;
}
case INT64_C(-2):
{
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_6), 0)) tn_panic(217, 16122905326, 0, 0);
int32_t t_7 = v0->f68;
int32_t t_8 = t_7 < t_6 ? t_7 : t_6;
return t_8;
break;
}
case INT64_C(-5):
{
return v3;
break;
}
case INT64_C(-6):
{
int32_t t_9 = f__line_end_flat_window(v0, v2);
return t_9;
break;
}
case INT64_C(-3):
{
int32_t t_10;
uint8_t t_11 = (v3 == 0);
switch (t_11) {
case INT64_C(1):
{
t_10 = 0;
break;
}
default: {
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_12), 0)) tn_panic(217, 16122905329, 0, 0);
int32_t t_13 = f__line_start(v0, t_12);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, v2, &t_14), 0)) tn_panic(217, 16122905329, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(t_14, v3, &t_15), 0)) tn_panic(217, 16122905329, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_16), 0)) tn_panic(217, 16122905329, 0, 0);
int32_t t_17 = t_16 < t_15 ? t_16 : t_15;
t_10 = t_17;
break;
}
}
return t_10;
break;
}
default: {
break;
}
}
int32_t t_18 = f__line_end_flat_window(v0, v2);
v4 = t_18;
int32_t t_19;
int32_t t_20 = v0->f68;
uint8_t t_21 = (v4 == t_20);
switch (t_21) {
case INT64_C(1):
{
t_19 = v4;
break;
}
default: {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_22), 0)) tn_panic(217, 16122905333, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v2, &t_23), 0)) tn_panic(217, 16122905333, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(t_23, v3, &t_24), 0)) tn_panic(217, 16122905333, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_25), 0)) tn_panic(217, 16122905333, 0, 0);
int32_t t_26 = f__line_end_flat_window(v0, t_25);
int32_t t_27 = t_26 < t_24 ? t_26 : t_24;
t_19 = t_27;
break;
}
}
return t_19;
}
static inline int32_t f__type_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, uint8_t v2) {
int32_t v3;
uint8_t t_1 = (v1 >= 32);
if (!t_1) {
uint8_t t_2 = (v1 == (-9));
if (t_2) {
t_2 = v2;
}
t_1 = t_2;
}
if (t_1) {
uint8_t t_3 = f__drop_marked(v0);
int32_t t_4 = v0->f68;
v3 = t_4;
for (;;) {
int32_t t_5 = v0->f69;
if (!(v3 > t_5)) break;
tn_arr * t_6 = v0->f67;
int64_t t_7 = (int64_t)v3;
tn_arr * t_8 = v0->f67;
int64_t t_9 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16122905341, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16122905341, t_7, t_6->len);
((int32_t *)t_6->p)[t_7] = t_10;
v3 = (v3 - 1);
}


tn_arr * t_11 = v0->f67;
int32_t t_12 = v0->f69;
int64_t t_13 = (int64_t)t_12;
int32_t t_14;
uint8_t t_15 = (v1 == (-9));
switch (t_15) {
case INT64_C(1):
{
t_14 = 10;
break;
}
default: {
t_14 = v1;
break;
}
}
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16122905344, t_13, t_11->len);
((int32_t *)t_11->p)[t_13] = t_14;
int32_t t_16 = v0->f68;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 16122905345, 0, 0);
v0->f68 = t_17;
int32_t t_18 = v0->f69;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 16122905346, 0, 0);
v0->f69 = t_19;
int32_t t_20 = v0->f69;
v0->f70 = t_20;
v0->f71 = 1;
return 0;
}
if ((v1 == (-7))) {
uint8_t t_21 = f__drop_marked(v0);
uint8_t t_22 = (!t_21);
if (t_22) {
int32_t t_23 = v0->f69;
t_22 = (t_23 > 0);
}
if (t_22) {
int32_t t_24 = v0->f69;
int32_t t_25; if (__builtin_expect(__builtin_sub_overflow(t_24, 1, &t_25), 0)) tn_panic(217, 16122905351, 0, 0);
int32_t t_26 = v0->f69;
f__cut_flat_window(v0, t_25, t_26);
}
}
if ((v1 == (-8))) {
uint8_t t_27 = f__drop_marked(v0);
uint8_t t_28 = (!t_27);
if (t_28) {
int32_t t_29 = v0->f69;
int32_t t_30 = v0->f68;
t_28 = (t_29 < t_30);
}
if (t_28) {
int32_t t_31 = v0->f69;
int32_t t_32 = v0->f69;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 16122905352, 0, 0);
f__cut_flat_window(v0, t_31, t_33);
}
}
if ((v1 == (-11))) {
v0->f70 = 0;
int32_t t_34 = v0->f68;
v0->f69 = t_34;
}
uint8_t t_35 = (v1 <= (-1));
if (t_35) {
t_35 = (v1 >= (-6));
}
uint8_t t_36 = t_35;
if (!t_36) {
uint8_t t_37 = (v1 <= ((-1) + (-32)));
if (t_37) {
t_37 = (v1 >= ((-6) + (-32)));
}
t_36 = t_37;
}
if (t_36) {
int32_t t_38;
uint8_t t_39 = (v1 < (-32));
switch (t_39) {
case INT64_C(1):
{
t_38 = (v1 - (-32));
break;
}
default: {
t_38 = v1;
break;
}
}
int32_t t_40 = f__moved_flat_window(v0, t_38);
v0->f69 = t_40;
if ((v1 > (-32))) {
int32_t t_41 = v0->f69;
v0->f70 = t_41;
}
}
int32_t t_42;
uint8_t t_43 = (v1 == (-9));
if (!t_43) {
t_43 = (v1 == (-10));
}
uint8_t t_44 = t_43;
switch (t_44) {
case INT64_C(1):
{
t_42 = v1;
break;
}
default: {
t_42 = 0;
break;
}
}
return t_42;
}
static tn_arr * f__part_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_1), 0)) tn_panic(217, 16122905365, 0, 0);
tn_arr * t_2 = tn_del_arr_fill(t_1, &(int32_t){ 0 }, 4, 5156, 16122905365);
v3 = t_2;
int32_t t_3 = v2;
int64_t l_4 = v3->len; void *d_4 = (void *)v3->p;
int64_t t_5 = v1;
int64_t t_6 = INT64_C(0) - t_5;
tn_arr *r_7 = v0->f67; int64_t l_7 = r_7 ? r_7->len : 0; void *d_7 = r_7 ? r_7->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_6, v1, t_3) && tn_fits(t_6, v1, t_3, l_4) && tn_fits(INT64_C(0), v1, t_3, l_7), 1), 1, 1.0)) {
for (v4 = v1; v4 < t_3; v4++) {
int64_t t_8 = ((int64_t)v4 - (int64_t)v1);
int32_t t_9 = ((int32_t *)d_7)[(int64_t)v4];
((int32_t *)d_4)[t_8] = t_9;
}
} else {
for (v4 = v1; v4 < t_3; v4++) {
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(v4, v1, &t_10), 0)) tn_panic(217, 16122905366, 0, 0);
int64_t t_11 = (int64_t)t_10;
tn_arr * t_12 = v0->f67;
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16122905366, t_13, t_12->len);
int32_t t_14 = ((int32_t *)t_12->p)[t_13];
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 16122905366, t_11, l_4);
((int32_t *)d_4)[t_11] = t_14;
}

}

tn_arr * t_15 = f_encode_text_direction(v3);
return t_15;
}
static inline int32_t f__nearest_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
float v7;
int32_t v8;
float v9;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v3 = 0;
float t_2 = v0->f3;
S_flat_draw_FlatDraw * t_3 = v0->f0;
float t_4 = t_3->f1;
float t_5 = tn_max_f32(((t_2 - v2) / t_4), (0.0f));
int32_t t_6 = tn_f2i32(t_5);
v4 = t_6;
for (;;) {
uint8_t t_7 = (v4 > 0);
if (t_7) {
int32_t t_8 = f__line_end_flat_window(v0, v3);
int32_t t_9 = v0->f68;
t_7 = (t_8 < t_9);
}
if (!t_7) break;
int32_t t_10 = f__line_end_flat_window(v0, v3);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 16122905375, 0, 0);
v3 = t_11;
v4 = (v4 - 1);
}


int32_t t_12 = f__line_end_flat_window(v0, v3);
v5 = t_12;
v6 = v3;
v7 = (1000000000.0f);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_13), 0)) tn_panic(217, 16122905381, 0, 0);
int32_t t_14 = t_13;
char *m_15 = tn_mark();
int64_t dr_16 = tn_del_in();
{
for (v8 = v3; v8 < t_14; v8++) { tn_release(m_15); tn_del_round(dr_16);
tn_arr * t_17 = f__part_flat_window(v0, v3, v8);
float t_18 = f__wide_flat_window(v0, t_17);
float t_19 = v0->f2;
float t_20 = ((v1 + t_18) - t_19);
float t_21 = fabsf(t_20);
v9 = t_21;
if (((uint8_t)tn_lt_f32(v9, v7))) {
v7 = v9;
v6 = v8;
}
}
tn_release(m_15); tn_del_round(dr_16);
}
 tn_del_out(dr_16);
int32_t t_22 = v6;
tn_release(mark); tn_del_out(dr_1); return t_22;
}
static inline int32_t f_edit_flat_window(S_flat_window_FlatWindows * v0, tn_arr * v1, int32_t v2, float v3) {
int32_t v4;
tn_arr * v5;
int64_t v6;
tn_arr * v7;
int32_t v8;
uint8_t v9;
float v10;
float v11;
int32_t v12;
tn_arr * v13;
int32_t v14;
uint8_t v15;
float v16;
int32_t v17;
uint8_t v18;
int32_t v19;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__split_flat_window(v1);
v4 = t_1;
tn_arr * t_2 = tn_arr_slice(v1, 0, (int64_t)v4, 1, 5151, 16122905395);
v5 = t_2;
int64_t t_3 = f__id_flat_window(v0, v5);
v6 = t_3;
tn_arr * t_4;
int32_t t_5 = v1->len;
uint8_t t_6 = (v4 < t_5);
switch (t_6) {
case INT64_C(1):
{
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_7), 0)) tn_panic(217, 16122905397, 0, 0);
int32_t t_8 = v1->len;
tn_arr * t_9 = tn_arr_slice(v1, t_7, (int64_t)t_8, 1, 5151, 16122905397);
t_4 = t_9;
break;
}
default: {
tn_arr * t_10 = tn_arr_slice(v1, v4, (int64_t)v4, 1, 5151, 16122905397);
t_4 = t_10;
break;
}
}
v7 = t_4;
int32_t t_11 = f__split_flat_window(v7);
v8 = t_11;
v9 = ((v2 & 1) != 0);
float t_12 = f__item_wide(v0);
float t_13;
uint8_t t_14 = ((uint8_t)tn_lt_f32((0.0f), v3));
switch (t_14) {
case INT64_C(1):
{
t_13 = v3;
break;
}
default: {
float t_15 = f__high_flat_window(v0);
t_13 = t_15;
break;
}
}
f__put_flat_window(v0, t_12, t_13);
uint8_t t_16 = f__press_flat_window(v0, v6);
float t_17 = v0->f54;
float t_18 = f__across_flat_window(v0);
v10 = (t_17 + t_18);
float t_19 = v0->f55;
float t_20 = f__above_flat_window(v0);
v11 = (t_19 + t_20);
v12 = 0;
int64_t t_21 = v0->f66;
if ((t_21 == v6)) {
v0->f66 = INT64_C(0);
v12 = 2;
}
uint8_t t_22 = v0->f59;
uint8_t t_23 = t_22;
if (t_23) {
uint8_t t_24 = v0->f6;
t_23 = t_24;
}
uint8_t t_25 = t_23;
if (t_25) {
int64_t t_26 = v0->f65;
t_25 = (t_26 != v6);
}
if (t_25) {
v0->f65 = v6;
v0->f71 = 0;
tn_arr * t_27 = tn_arr_slice(v7, 0, (int64_t)v8, 1, 5151, 16122905412);
tn_arr * t_28 = f_decode_text_direction(t_27);
v13 = t_28;
int32_t t_29 = v13->len;
v0->f68 = t_29;
int32_t t_30 = v13->len;
int32_t t_31 = t_30;
int64_t l_32 = v13->len; void *d_32 = (void *)v13->p;
tn_arr *r_33 = v0->f67; int64_t l_33 = r_33 ? r_33->len : 0; void *d_33 = r_33 ? r_33->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_31, l_33) && tn_fits(INT64_C(0), 0, t_31, l_32), 1), 1, 1.0)) {
for (v14 = 0; v14 < t_31; v14++) {
int64_t t_34 = (int64_t)v14;
int32_t t_35 = ((int32_t *)d_32)[(int64_t)v14];
((int32_t *)d_33)[t_34] = t_35;
}
} else {
for (v14 = 0; v14 < t_31; v14++) {
tn_arr * t_36 = v0->f67;
int64_t t_37 = (int64_t)v14;
int64_t t_38 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_32, 0)) tn_panic(1, 16122905414, t_38, l_32);
int32_t t_39 = ((int32_t *)d_32)[t_38];
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16122905414, t_37, t_36->len);
((int32_t *)t_36->p)[t_37] = t_39;
}

}

v0->f69 = 0;
v0->f70 = 0;
}
int64_t t_40 = v0->f65;
v15 = (t_40 == v6);
v16 = (0.0f);
if (v15) {
if ((!v9)) {
int32_t t_41 = v0->f69;
tn_arr * t_42 = f__part_flat_window(v0, 0, t_41);
float t_43 = f__wide_flat_window(v0, t_42);
float t_44 = v0->f56;
float t_45 = f__across_flat_window(v0);
float t_46 = tn_max_f32((t_43 - (t_44 - ((2.0f) * t_45))), (0.0f));
v16 = t_46;
}
uint8_t t_47 = v0->f59;
uint8_t t_48 = t_47;
if (t_48) {
uint8_t t_49 = v0->f5;
uint8_t t_50 = t_49;
if (!t_50) {
uint8_t t_51 = v0->f7;
t_50 = t_51;
}
t_48 = t_50;
}
if (t_48) {
int32_t t_52 = f__nearest_flat_window(v0, (v10 - v16), v11);
v0->f69 = t_52;
uint8_t t_53 = v0->f6;
if (t_53) {
int32_t t_54 = v0->f69;
v0->f70 = t_54;
}
}
int32_t t_55 = v0->f12;
int32_t t_56 = t_55;
{
for (v17 = 0; v17 < t_56; v17++) {
uint8_t t_57 = v0->f71;
v18 = t_57;
v0->f71 = 0;
tn_arr * t_58 = v0->f11;
int64_t t_59 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16122905429, t_59, t_58->len);
int32_t t_60 = ((int32_t *)t_58->p)[t_59];
int32_t t_61 = f__type_flat_window(v0, t_60, v9);
v19 = t_61;
uint8_t t_62 = v0->f71;
if (t_62) {
v12 = (v12 | 1);
}
uint8_t t_63 = v0->f71;
uint8_t t_64 = t_63;
if (!t_64) {
t_64 = v18;
}
v0->f71 = t_64;
if ((v19 != 0)) {
v0->f65 = INT64_C(0);
int32_t t_65;
uint8_t t_66 = (v19 == (-9));
switch (t_66) {
case INT64_C(1):
{
t_65 = 4;
break;
}
default: {
t_65 = 0;
break;
}
}
int32_t t_67;
uint8_t t_68 = v0->f71;
uint8_t t_69 = t_68;
switch (t_69) {
case INT64_C(1):
{
t_67 = 2;
break;
}
default: {
t_67 = 0;
break;
}
}
v12 = ((v12 | t_65) | t_67);
v0->f71 = 0;
break;
}
}

}

}
float t_70 = v0->f54;
float t_71 = v0->f55;
float t_72 = v0->f56;
float t_73 = v0->f57;
tn_ks = ks; tn_ksd = 0;
f__field_flat_window(v0, t_70, t_71, t_72, t_73);
S_flat_draw_FlatDraw * t_74 = v0->f0;
float t_75 = v0->f54;
float t_76 = v0->f55;
float t_77 = v0->f54;
float t_78 = v0->f56;
float t_79 = v0->f55;
float t_80 = v0->f57;
f_clip_flat_draw(t_74, t_75, t_76, (t_77 + t_78), (t_79 + t_80));
if (v15) {
tn_ks = ks; tn_ksd = 0;
f__written_flat_window(v0, (v10 - v16), v11);
} else {
if ((v8 > 0)) {
int64_t t_81 = f__ink(v0);
tn_arr * t_82 = tn_arr_slice(v7, 0, (int64_t)v8, 1, 5151, 16122905442);
tn_ks = ks; tn_ksd = 0;
f__letters_flat_window(v0, v10, v11, t_81, t_82);
} else {
int32_t t_83 = v7->len;
if (((v8 + 1) < t_83)) {
int32_t t_84 = v7->len;
tn_arr * t_85 = tn_arr_slice(v7, (v8 + 1), (int64_t)t_84, 1, 5151, 16122905442);
tn_ks = ks; tn_ksd = 0;
f__letters_flat_window(v0, v10, v11, INT64_C(4287927444), t_85);
}
}
}
S_flat_draw_FlatDraw * t_86 = v0->f0;
f_unclip(t_86);
tn_ks = ks; tn_ksd = 0;
f__beside_flat_window(v0, v5);
v0->f60 = ((v12 & 2) != 0);
uint8_t t_87 = v0->f59;
uint8_t t_88 = t_87;
if (!t_88) {
int64_t t_89 = v0->f65;
t_88 = (t_89 == v6);
}
v0->f59 = t_88;
return v12;
}
static void f__written_flat_window(S_flat_window_FlatWindows * v0, float v1, float v2) {
int32_t v3;
int32_t v4;
int32_t v5;
float v6;
int32_t v7;
int32_t v8;
int32_t v9;
float v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f69;
int32_t t_2 = v0->f70;
int32_t t_3 = t_2 < t_1 ? t_2 : t_1;
v3 = t_3;
int32_t t_4 = v0->f69;
int32_t t_5 = v0->f70;
int32_t t_6 = t_5 > t_4 ? t_5 : t_4;
v4 = t_6;
v5 = 0;
v6 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
for (;;) { tn_release(m_7); tn_del_round(dr_8);
int32_t t_9 = v0->f68;
if (!(v5 <= t_9)) break;
int32_t t_10 = f__line_end_flat_window(v0, v5);
v7 = t_10;
int32_t t_11 = v5 > v3 ? v5 : v3;
v8 = t_11;
int32_t t_12 = v7 < v4 ? v7 : v4;
v9 = t_12;
if ((v8 < v9)) {
S_flat_draw_FlatDraw * t_13 = v0->f0;
tn_arr * t_14 = f__part_flat_window(v0, v5, v8);
float t_15 = f__wide_flat_window(v0, t_14);
tn_arr * t_16 = f__part_flat_window(v0, v5, v9);
float t_17 = f__wide_flat_window(v0, t_16);
S_flat_draw_FlatDraw * t_18 = v0->f0;
float t_19 = t_18->f1;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rect_flat_draw(t_13, (v1 + t_15), v6, (v1 + t_17), (v6 + t_19), INT64_C(1509594690), (0.0f));
}
int64_t t_20 = f__ink(v0);
tn_arr * t_21 = f__part_flat_window(v0, v5, v7);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__letters_flat_window(v0, v1, v6, t_20, t_21);
int32_t t_22 = v0->f69;
uint8_t t_23 = (t_22 >= v5);
if (t_23) {
int32_t t_24 = v0->f69;
t_23 = (t_24 <= v7);
}
uint8_t t_25 = t_23;
if (t_25) {
int64_t t_26 = v0->f65;
t_25 = (t_26 != INT64_C(0));
}
if (t_25) {
int32_t t_27 = v0->f69;
tn_arr * t_28 = f__part_flat_window(v0, v5, t_27);
float t_29 = f__wide_flat_window(v0, t_28);
v10 = (v1 + t_29);
S_flat_draw_FlatDraw * t_30 = v0->f0;
float t_31 = v0->f1;
float t_32 = tn_max_f32(t_31, (1.0f));
S_flat_draw_FlatDraw * t_33 = v0->f0;
float t_34 = t_33->f1;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f_rect_flat_draw(t_30, v10, v6, (v10 + t_32), (v6 + t_34), INT64_C(4294967295), (0.0f));
}
S_flat_draw_FlatDraw * t_35 = v0->f0;
float t_36 = t_35->f1;
v6 = (v6 + t_36);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_37), 0)) tn_panic(217, 16122905466, 0, 0);
v5 = t_37;
}
tn_release(m_7); tn_del_round(dr_8);
tn_side_exit(&sv0); tn_del_out(dr_8);
}
static void f__make_room_flat_window(S_flat_window_FlatWindows * v0, uint8_t v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
tn_arr * v5;
int32_t v6;
tn_arr * v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f18;
tn_arr * t_2 = v0->f17;
int32_t t_3 = t_2->len;
if ((t_1 == t_3)) {
int32_t t_4 = v0->f18;
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(2, t_4, &t_5), 0)) tn_panic(217, 16122905480, 0, 0);
S_flat_window__Window t_6 = f__no_window_flat_window();
tn_arr * t_7 = tn_arr_fill(t_5, (S_flat_window__Window[]){ t_6 }, sizeof(S_flat_window__Window), 16122905480);
static const int32_t D_8[] = { 0, 2, 56, 0, -1 };
tn_arr * t_9 = tn_keep_made(t_7, ks, D_8);
v3 = t_9;
int32_t t_10 = v0->f18;
int32_t t_11 = t_10;
int64_t l_12 = v3->len; void *d_12 = (void *)v3->p;
tn_arr *r_13 = v0->f17; int64_t l_13 = r_13 ? r_13->len : 0; void *d_13 = r_13 ? r_13->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_11, l_12) && tn_fits(INT64_C(0), 0, t_11, l_13), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_11; v4++) {
int64_t t_14 = (int64_t)v4;
S_flat_window__Window t_15 = ((S_flat_window__Window *)d_13)[(int64_t)v4];
((S_flat_window__Window *)d_12)[t_14] = t_15;
}
} else {
for (v4 = 0; v4 < t_11; v4++) {
int64_t t_16 = (int64_t)v4;
tn_arr * t_17 = v0->f17;
int64_t t_18 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16122905481, t_18, t_17->len);
S_flat_window__Window t_19 = ((S_flat_window__Window *)t_17->p)[t_18];
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_12, 0)) tn_panic(1, 16122905481, t_16, l_12);
((S_flat_window__Window *)d_12)[t_16] = t_19;
}

}

{ static const int32_t D[] = { 0, 2, 56, 0, -1 }; tn_drop_ks(ks, ksd, (void *)(v0->f17), D); }
v0->f17 = v3;
}
int32_t t_20 = v0->f63;
tn_arr * t_21 = v0->f62;
int32_t t_22 = t_21->len;
if ((t_20 == t_22)) {
int32_t t_23 = v0->f63;
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(2, t_23, &t_24), 0)) tn_panic(217, 16122905485, 0, 0);
tn_arr * t_25 = tn_del_arr_fill(t_24, &(int64_t){ INT64_C(0) }, 8, 5160, 16122905485);
static const int32_t D_26[] = { 0, 2, 8, 0, 5160 };
tn_arr * t_27 = tn_keep_made(t_25, ks, D_26);
v5 = t_27;
int32_t t_28 = v0->f63;
int32_t t_29 = t_28;
int64_t l_30 = v5->len; void *d_30 = (void *)v5->p;
tn_arr *r_31 = v0->f62; int64_t l_31 = r_31 ? r_31->len : 0; void *d_31 = r_31 ? r_31->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_29, l_30) && tn_fits(INT64_C(0), 0, t_29, l_31), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_29; v6++) {
int64_t t_32 = (int64_t)v6;
int64_t t_33 = ((int64_t *)d_31)[(int64_t)v6];
((int64_t *)d_30)[t_32] = t_33;
}
} else {
for (v6 = 0; v6 < t_29; v6++) {
int64_t t_34 = (int64_t)v6;
tn_arr * t_35 = v0->f62;
int64_t t_36 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16122905486, t_36, t_35->len);
int64_t t_37 = ((int64_t *)t_35->p)[t_36];
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_30, 0)) tn_panic(1, 16122905486, t_34, l_30);
((int64_t *)d_30)[t_34] = t_37;
}

}

v0->f62 = v5;
}
uint8_t t_38 = (v1 == 24);
if (t_38) {
int32_t t_39 = v0->f68;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, v2, &t_40), 0)) tn_panic(217, 16122905489, 0, 0);
int32_t t_41 = v0->f12;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(t_40, t_41, &t_42), 0)) tn_panic(217, 16122905489, 0, 0);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, 1, &t_43), 0)) tn_panic(217, 16122905489, 0, 0);
tn_arr * t_44 = v0->f67;
int32_t t_45 = t_44->len;
t_38 = (t_43 > t_45);
}
if (t_38) {
int32_t t_46 = v0->f68;
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, v2, &t_47), 0)) tn_panic(217, 16122905490, 0, 0);
int32_t t_48 = v0->f12;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(t_47, t_48, &t_49), 0)) tn_panic(217, 16122905490, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_49, 1, &t_50), 0)) tn_panic(217, 16122905490, 0, 0);
int32_t t_51; if (__builtin_expect(__builtin_mul_overflow(2, t_50, &t_51), 0)) tn_panic(217, 16122905490, 0, 0);
tn_arr * t_52 = tn_del_arr_fill(t_51, &(int32_t){ 0 }, 4, 5156, 16122905490);
static const int32_t D_53[] = { 0, 2, 4, 0, 5156 };
tn_arr * t_54 = tn_keep_made(t_52, ks, D_53);
v7 = t_54;
int32_t t_55 = v0->f68;
int32_t t_56 = t_55;
int64_t l_57 = v7->len; void *d_57 = (void *)v7->p;
tn_arr *r_58 = v0->f67; int64_t l_58 = r_58 ? r_58->len : 0; void *d_58 = r_58 ? r_58->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_56, l_57) && tn_fits(INT64_C(0), 0, t_56, l_58), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_56; v8++) {
int64_t t_59 = (int64_t)v8;
int32_t t_60 = ((int32_t *)d_58)[(int64_t)v8];
((int32_t *)d_57)[t_59] = t_60;
}
} else {
for (v8 = 0; v8 < t_56; v8++) {
int64_t t_61 = (int64_t)v8;
tn_arr * t_62 = v0->f67;
int64_t t_63 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16122905491, t_63, t_62->len);
int32_t t_64 = ((int32_t *)t_62->p)[t_63];
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_57, 0)) tn_panic(1, 16122905491, t_61, l_57);
((int32_t *)d_57)[t_61] = t_64;
}

}

v0->f67 = v7;
}
}
static inline int64_t f_call_flat_window(S_flat_window_FlatWindows * v0, uint8_t v1, int64_t v2, int32_t v3, void * v4, int32_t v5, void * v6, int32_t v7) {
tn_arr * v8;
int64_t v9;
int32_t v10;
tn_arr * t_1 = v0->f72;
v8 = t_1;
if ((v5 > 0)) {
void * t_2 = f_inside_floats(v8, INT64_C(0));
int64_t t_3 = ((int64_t)v5);
int64_t t_4 = INT64_C(8);
int64_t t_5 = t_4 < t_3 ? t_4 : t_3;
f_copy_gpu(t_2, v4, (INT64_C(4) * t_5));
}
uint8_t t_6 = (v1 != 25);
if (t_6) {
t_6 = (v1 != 26);
}
if (t_6) {
if ((v7 > 0)) {
S_flat_draw_FlatDraw * t_7 = v0->f0;
S_flat_draw_FlatDraw * t_8 = v0->f0;
float t_9 = t_8->f1;
f_prepare_flat_draw(t_7, t_9, v6, v7);
}
f__make_room_flat_window(v0, v1, v7);
S_flat_draw_FlatDraw * t_10 = v0->f0;
int32_t t_11 = v0->f68;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v7, t_11, &t_12), 0)) tn_panic(217, 16122905503, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(4, t_12, &t_13), 0)) tn_panic(217, 16122905503, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow((2 * 2048), t_13, &t_14), 0)) tn_panic(217, 16122905503, 0, 0);
int32_t t_15 = v0->f68;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v7, t_15, &t_16), 0)) tn_panic(217, 16122905503, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(6, t_16, &t_17), 0)) tn_panic(217, 16122905503, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow((2 * 9216), t_17, &t_18), 0)) tn_panic(217, 16122905503, 0, 0);
f_make_room_flat_draw(t_10, t_14, t_18);
}
v9 = INT64_C(0);
tn_side sv0; tn_side_enter(&sv0);
char *m_19 = tn_mark();
int64_t dr_20 = tn_del_in();
{
for (v10 = 0; v10 < 1; v10++) { tn_release(m_19); tn_del_round(dr_20);
tn_ks = &sv0; tn_ksd = 0;
int64_t t_21 = f__work_flat_window(v0, v1, v2, v3, v8, v6, v7);
v9 = t_21;
}
tn_release(m_19); tn_del_round(dr_20);
}
tn_side_exit(&sv0); tn_del_out(dr_20);
if ((v5 > 0)) {
void * t_22 = f_inside_floats(v8, INT64_C(0));
int64_t t_23 = ((int64_t)v5);
int64_t t_24 = INT64_C(8);
int64_t t_25 = t_24 < t_23 ? t_24 : t_23;
f_copy_gpu(v4, t_22, (INT64_C(4) * t_25));
}
return v9;
}
static inline int64_t f__give_flat_window(void * v0, int32_t v1, tn_arr * v2) {
int32_t t_1 = v2->len;
uint8_t t_2 = (t_1 > 0);
if (t_2) {
t_2 = (v1 > 0);
}
if (t_2) {
void * t_3 = f_inside_gpu(v2, INT64_C(0));
int32_t t_4 = v2->len;
int64_t t_5 = ((int64_t)t_4);
int64_t t_6 = ((int64_t)v1);
int64_t t_7 = t_6 < t_5 ? t_6 : t_5;
f_copy_gpu(v0, t_3, t_7);
}
int32_t t_8 = v2->len;
return ((int64_t)t_8);
}
static inline int64_t f__work_flat_window(S_flat_window_FlatWindows * v0, uint8_t v1, int64_t v2, int32_t v3, tn_arr * v4, void * v5, int32_t v6) {
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
f_begin_flat_window(v0);
break;
}
case INT64_C(1):
{
f_finish_flat_window(v0);
break;
}
case INT64_C(2):
{
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905520, t_2, v4->len);
float t_3 = ((float *)v4->p)[t_2];
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905520, t_4, v4->len);
float t_5 = ((float *)v4->p)[t_4];
f__point_flat_window(v0, t_3, t_5, v3);
break;
}
case INT64_C(3):
{
float t_6 = v0->f4;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905521, t_7, v4->len);
float t_8 = ((float *)v4->p)[t_7];
v0->f4 = (t_6 + t_8);
break;
}
case INT64_C(4):
{
int32_t t_9 = v0->f12;
if ((t_9 < 256)) {
tn_arr * t_10 = v0->f11;
int32_t t_11 = v0->f12;
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16122905524, t_12, t_10->len);
((int32_t *)t_10->p)[t_12] = v3;
int32_t t_13 = v0->f12;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 1, &t_14), 0)) tn_panic(217, 16122905525, 0, 0);
v0->f12 = t_14;
}
break;
}
case INT64_C(5):
{
int64_t t_15 = f__wants_flat_window(v0);
return t_15;
break;
}
case INT64_C(25):
{
int32_t t_16 = v0->f68;
tn_arr * t_17 = f__part_flat_window(v0, 0, t_16);
int64_t t_18 = f__give_flat_window(v5, v6, t_17);
return t_18;
break;
}
case INT64_C(26):
{
int64_t t_19;
int64_t t_20 = v0->f65;
uint8_t t_21 = (t_20 == INT64_C(0));
switch (t_21) {
case INT64_C(1):
{
t_19 = INT64_C(0);
break;
}
default: {
int32_t t_22 = v0->f69;
int32_t t_23 = v0->f70;
int32_t t_24 = t_23 < t_22 ? t_23 : t_22;
int32_t t_25 = v0->f69;
int32_t t_26 = v0->f70;
int32_t t_27 = t_26 > t_25 ? t_26 : t_25;
tn_arr * t_28 = f__part_flat_window(v0, t_24, t_27);
int64_t t_29 = f__give_flat_window(v5, v6, t_28);
t_19 = t_29;
break;
}
}
return t_19;
break;
}
case INT64_C(35):
{
v0->f2 = (-1000000.0f);
v0->f3 = (-1000000.0f);
v0->f5 = 0;
v0->f14 = INT64_C(0);
f__leave_flat_window(v0);
break;
}
case INT64_C(6):
{
int64_t l_30 = v4->len; void *d_30 = (void *)v4->p;
tn_arr *r_31 = v0->f38; int64_t l_31 = r_31 ? r_31->len : 0; void *d_31 = r_31 ? r_31->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_31) && tn_fits(INT64_C(0), 0, 4, l_30), 1), 1, 1.0)) {
for (v7 = 0; v7 < 4; v7++) {
int64_t t_32 = (int64_t)v7;
float t_33 = ((float *)d_30)[(int64_t)v7];
((float *)d_31)[t_32] = t_33;
}
} else {
for (v7 = 0; v7 < 4; v7++) {
tn_arr * t_34 = v0->f38;
int64_t t_35 = (int64_t)v7;
int64_t t_36 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_30, 0)) tn_panic(1, 16122905539, t_36, l_30);
float t_37 = ((float *)d_30)[t_36];
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16122905539, t_35, t_34->len);
((float *)t_34->p)[t_35] = t_37;
}

}

int32_t t_38; if (__builtin_expect(__builtin_add_overflow(1, v3, &t_38), 0)) tn_panic(217, 16122905540, 0, 0);
v0->f39 = t_38;
break;
}
case INT64_C(7):
{
tn_arr * t_39 = v0->f38;
int64_t t_40 = (int64_t)4;
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905543, t_41, v4->len);
float t_42 = ((float *)v4->p)[t_41];
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16122905543, t_40, t_39->len);
((float *)t_39->p)[t_40] = t_42;
tn_arr * t_43 = v0->f38;
int64_t t_44 = (int64_t)5;
int64_t t_45 = (int64_t)1;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905544, t_45, v4->len);
float t_46 = ((float *)v4->p)[t_45];
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16122905544, t_44, t_43->len);
((float *)t_43->p)[t_44] = t_46;
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(1, v3, &t_47), 0)) tn_panic(217, 16122905545, 0, 0);
v0->f40 = t_47;
break;
}
case INT64_C(8):
{
tn_arr * t_48 = v0->f38;
int64_t t_49 = (int64_t)7;
int64_t t_50 = (int64_t)0;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905548, t_50, v4->len);
float t_51 = ((float *)v4->p)[t_50];
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16122905548, t_49, t_48->len);
((float *)t_48->p)[t_49] = t_51;
v0->f42 = (v2 & INT64_C(16777215));
break;
}
case INT64_C(9):
{
tn_arr * t_52 = f_bytes_at(v5, v6);
tn_ks = ks; tn_ksd = 0;
uint8_t t_53 = f_open_window(v0, t_52, v3);
int64_t t_54 = f_yes_gpu(t_53);
return t_54;
break;
}
case INT64_C(10):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_55 = f_close_window(v0);
int64_t t_56 = f_yes_gpu(t_55);
return t_56;
break;
}
case INT64_C(34):
{
v0->f64 = INT64_C(0);
break;
}
case INT64_C(36):
{
int64_t t_57 = (int64_t)0;
float t_58 = v0->f2;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905555, t_57, v4->len);
((float *)v4->p)[t_57] = t_58;
int64_t t_59 = (int64_t)1;
float t_60 = v0->f3;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905556, t_59, v4->len);
((float *)v4->p)[t_59] = t_60;
uint8_t t_61 = v0->f5;
int64_t t_62 = f_yes_gpu(t_61);
uint8_t t_63 = v0->f6;
int64_t t_64 = f_yes_gpu(t_63);
uint8_t t_65 = v0->f7;
int64_t t_66 = f_yes_gpu(t_65);
int32_t t_67 = v0->f13;
uint8_t t_68 = (t_67 >= 0);
if (!t_68) {
int64_t t_69 = v0->f14;
t_68 = (t_69 != INT64_C(0));
}
int64_t t_70 = f_yes_gpu(t_68);
return (((t_62 + (INT64_C(2) * t_64)) + (INT64_C(4) * t_66)) + (INT64_C(8) * t_70));
break;
}
case INT64_C(38):
{
S_flat_draw_FlatDraw * t_71 = v0->f0;
int64_t t_72 = (int64_t)0;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905559, t_72, v4->len);
float t_73 = ((float *)v4->p)[t_72];
t_71->f1 = t_73;
break;
}
case INT64_C(37):
{
f__look_flat_window(v0, v3, v2, v4);
break;
}
default: {
int32_t t_74 = v0->f19;
if ((t_74 >= 0)) {
tn_arr * t_75 = f_bytes_at(v5, v6);
tn_ks = ks; tn_ksd = 0;
int64_t t_76 = f__item_flat_window(v0, v1, v2, v3, v4, t_75);
return t_76;
}
break;
}
}
return INT64_C(0);
}
static inline void f__look_flat_window(S_flat_window_FlatWindows * v0, int32_t v1, int64_t v2, tn_arr * v3) {
if ((v1 == 1)) {
v0->f51 = v2;
}
if ((v1 == 2)) {
v0->f52 = v2;
}
if ((v1 == 3)) {
v0->f53 = v2;
}
if ((v1 == 0)) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v3->len, 0)) tn_panic(1, 16122905572, t_1, v3->len);
float t_2 = ((float *)v3->p)[t_1];
v0->f47 = t_2;
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 16122905573, t_3, v3->len);
float t_4 = ((float *)v3->p)[t_3];
v0->f48 = t_4;
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 16122905574, t_5, v3->len);
float t_6 = ((float *)v3->p)[t_5];
v0->f49 = t_6;
v0->f50 = v2;
}
if ((v1 < 0)) {
v0->f47 = (-1.0f);
v0->f48 = (-1.0f);
v0->f49 = (-1.0f);
v0->f50 = INT64_C(0);
v0->f51 = INT64_C(0);
v0->f52 = INT64_C(0);
v0->f53 = INT64_C(0);
}
}
static inline int64_t f__item_flat_window(S_flat_window_FlatWindows * v0, uint8_t v1, int64_t v2, int32_t v3, tn_arr * v4, tn_arr * v5) {
int64_t v6;
int32_t v7;
S_flat_window__Window v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(11):
{
tn_ks = ks; tn_ksd = 0;
f_text_flat_window(v0, v3, v2, v5);
break;
}
case INT64_C(12):
{
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905591, t_2, v4->len);
float t_3 = ((float *)v4->p)[t_2];
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905591, t_4, v4->len);
float t_5 = ((float *)v4->p)[t_4];
tn_ks = ks; tn_ksd = 0;
uint8_t t_6 = f_button_flat_window(v0, v5, v2, t_3, t_5, v3);
int64_t t_7 = f_yes_gpu(t_6);
return t_7;
break;
}
case INT64_C(13):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_8 = f_check_flat_window(v0, v5, (v3 != 0));
int64_t t_9 = f_yes_gpu(t_8);
return t_9;
break;
}
case INT64_C(14):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_10 = f_slide_flat_window(v0, v5, v4, (v3 != 0));
int64_t t_11 = f_yes_gpu(t_10);
return t_11;
break;
}
case INT64_C(15):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_12 = f_drag_flat_window(v0, v5, v4);
int64_t t_13 = f_yes_gpu(t_12);
return t_13;
break;
}
case INT64_C(16):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_14 = f_header_flat_window(v0, v5, (v3 != 0), 0);
int64_t t_15 = f_yes_gpu(t_14);
return t_15;
break;
}
case INT64_C(17):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_16 = f_header_flat_window(v0, v5, (v3 != 0), 1);
int64_t t_17 = f_yes_gpu(t_16);
return t_17;
break;
}
case INT64_C(18):
{
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905597, t_18, v4->len);
float t_19 = ((float *)v4->p)[t_18];
tn_ks = ks; tn_ksd = 0;
uint8_t t_20 = f_choice_flat_window(v0, v5, (v3 != 0), t_19);
int64_t t_21 = f_yes_gpu(t_20);
return t_21;
break;
}
case INT64_C(19):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_22 = f_list_flat_window(v0, v5);
int64_t t_23 = f_yes_gpu(t_22);
return t_23;
break;
}
case INT64_C(20):
{
float t_24 = v0->f35;
float t_25 = f__step_flat_window(v0);
float t_26 = tn_max_f32((t_24 - t_25), (0.0f));
v0->f35 = t_26;
break;
}
case INT64_C(21):
{
tn_ks = ks; tn_ksd = 0;
f_separator(v0);
break;
}
case INT64_C(22):
{
int64_t t_27 = (int64_t)0;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905601, t_27, v4->len);
float t_28 = ((float *)v4->p)[t_27];
int64_t t_29 = (int64_t)1;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905601, t_29, v4->len);
float t_30 = ((float *)v4->p)[t_29];
f__put_flat_window(v0, t_28, t_30);
break;
}
case INT64_C(23):
{
tn_ks = ks; tn_ksd = 0;
f_image_flat_window(v0, v3, v4);
break;
}
case INT64_C(24):
{
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905603, t_31, v4->len);
float t_32 = ((float *)v4->p)[t_31];
tn_ks = ks; tn_ksd = 0;
int32_t t_33 = f_edit_flat_window(v0, v5, v3, t_32);
return ((int64_t)t_33);
break;
}
case INT64_C(27):
{
v0->f37 = 1;
float t_34;
int64_t t_35 = (int64_t)0;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905606, t_35, v4->len);
float t_36 = ((float *)v4->p)[t_35];
uint8_t t_37 = (t_36 >= (0.0f));
switch (t_37) {
case INT64_C(1):
{
int64_t t_38 = (int64_t)0;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905606, t_38, v4->len);
float t_39 = ((float *)v4->p)[t_38];
t_34 = t_39;
break;
}
default: {
float t_40 = v0->f1;
t_34 = ((8.0f) * t_40);
break;
}
}
v0->f36 = t_34;
break;
}
case INT64_C(28):
{
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905609, t_41, v4->len);
float t_42 = ((float *)v4->p)[t_41];
v0->f41 = t_42;
int64_t t_43 = (int64_t)1;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905610, t_43, v4->len);
float t_44 = ((float *)v4->p)[t_43];
v0->f46 = t_44;
break;
}
case INT64_C(39):
{
v0->f60 = 1;
break;
}
case INT64_C(29):
{
int32_t t_45 = v0->f44;
if ((t_45 < 32)) {
v6 = (INT64_C(77) + ((int64_t)v3));
tn_arr * t_46 = v5;
int32_t t_47 = t_46->len;
for (int64_t it_46 = 0; it_46 < t_47; it_46++) {
v7 = ((tn_u8 *)t_46->p)[it_46];
int64_t t_48 = f__mix_flat_window(v6, ((int64_t)v7));
v6 = t_48;
}


tn_arr * t_49 = v0->f43;
int32_t t_50 = v0->f44;
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16122905617, t_51, t_49->len);
((int64_t *)t_49->p)[t_51] = v6;
int32_t t_52 = v0->f44;
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(t_52, 1, &t_53), 0)) tn_panic(217, 16122905618, 0, 0);
v0->f44 = t_53;
}
break;
}
case INT64_C(30):
{
int32_t t_54 = v0->f44;
int32_t t_55; if (__builtin_expect(__builtin_sub_overflow(t_54, 1, &t_55), 0)) tn_panic(217, 16122905621, 0, 0);
int32_t t_56 = 0 > t_55 ? 0 : t_55;
v0->f44 = t_56;
break;
}
case INT64_C(31):
{
int32_t t_57 = v0->f45;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(t_57, v3, &t_58), 0)) tn_panic(217, 16122905622, 0, 0);
int32_t t_59 = 0 > t_58 ? 0 : t_58;
v0->f45 = t_59;
break;
}
case INT64_C(32):
{
int64_t t_60 = (int64_t)0;
float t_61 = v0->f54;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905624, t_60, v4->len);
((float *)v4->p)[t_60] = t_61;
int64_t t_62 = (int64_t)1;
float t_63 = v0->f55;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905625, t_62, v4->len);
((float *)v4->p)[t_62] = t_63;
int64_t t_64 = (int64_t)2;
float t_65 = v0->f54;
float t_66 = v0->f56;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905626, t_64, v4->len);
((float *)v4->p)[t_64] = (t_65 + t_66);
int64_t t_67 = (int64_t)3;
float t_68 = v0->f55;
float t_69 = v0->f57;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905627, t_67, v4->len);
((float *)v4->p)[t_67] = (t_68 + t_69);
uint8_t t_70 = v0->f58;
int64_t t_71 = f_yes_gpu(t_70);
uint8_t t_72 = v0->f59;
int64_t t_73 = f_yes_gpu(t_72);
uint8_t t_74 = v0->f59;
uint8_t t_75 = t_74;
if (t_75) {
uint8_t t_76 = v0->f7;
t_75 = t_76;
}
int64_t t_77 = f_yes_gpu(t_75);
uint8_t t_78 = v0->f60;
int64_t t_79 = f_yes_gpu(t_78);
return (((t_71 + (INT64_C(2) * t_73)) + (INT64_C(4) * t_77)) + (INT64_C(8) * t_79));
break;
}
case INT64_C(33):
{
tn_arr * t_80 = v0->f17;
int32_t t_81 = v0->f19;
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)t_80->len, 0)) tn_panic(1, 16122905631, t_82, t_80->len);
S_flat_window__Window t_83 = ((S_flat_window__Window *)t_80->p)[t_82];
v8 = t_83;
int64_t t_84 = (int64_t)0;
float t_85 = v0->f29;
float t_86;
uint8_t t_87 = v0->f37;
uint8_t t_88 = t_87;
switch (t_88) {
case INT64_C(1):
{
float t_89 = v0->f32;
float t_90 = v0->f36;
t_86 = (t_89 + t_90);
break;
}
default: {
float t_91 = v0->f28;
float t_92 = v0->f35;
t_86 = (t_91 + t_92);
break;
}
}
float t_93 = tn_max_f32((t_85 - t_86), (0.0f));
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905632, t_84, v4->len);
((float *)v4->p)[t_84] = t_93;
int64_t t_94 = (int64_t)7;
float t_95;
uint8_t t_96 = v0->f37;
uint8_t t_97 = t_96;
switch (t_97) {
case INT64_C(1):
{
float t_98 = v0->f30;
t_95 = t_98;
break;
}
default: {
float t_99;
float t_100 = v0->f34;
float t_101 = v0->f30;
uint8_t t_102 = ((uint8_t)tn_lt_f32(t_101, t_100));
switch (t_102) {
case INT64_C(1):
{
float t_103 = v0->f34;
float t_104 = f__between_flat_window(v0);
t_99 = (t_103 + t_104);
break;
}
default: {
float t_105 = v0->f30;
t_99 = t_105;
break;
}
}
t_95 = t_99;
break;
}
}
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905633, t_94, v4->len);
((float *)v4->p)[t_94] = t_95;
int64_t t_106 = (int64_t)1;
float t_107;
int32_t t_108 = v8.f12;
uint8_t t_109 = (t_108 != 0);
switch (t_109) {
case INT64_C(1):
{
float t_110 = v0->f25;
t_107 = t_110;
break;
}
default: {
float t_111 = v8.f2;
float t_112 = v8.f4;
t_107 = (t_111 + t_112);
break;
}
}
float t_113 = f__pad_flat_window(v0);
int64_t t_114 = (int64_t)7;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905634, t_114, v4->len);
float t_115 = ((float *)v4->p)[t_114];
float t_116 = tn_max_f32(((t_107 - t_113) - t_115), (0.0f));
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905634, t_106, v4->len);
((float *)v4->p)[t_106] = t_116;
int64_t t_117 = (int64_t)2;
float t_118 = v8.f1;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905635, t_117, v4->len);
((float *)v4->p)[t_117] = t_118;
int64_t t_119 = (int64_t)3;
float t_120 = v8.f2;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905636, t_119, v4->len);
((float *)v4->p)[t_119] = t_120;
int64_t t_121 = (int64_t)4;
float t_122 = v8.f3;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905637, t_121, v4->len);
((float *)v4->p)[t_121] = t_122;
int64_t t_123 = (int64_t)5;
float t_124 = v8.f4;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905638, t_123, v4->len);
((float *)v4->p)[t_123] = t_124;
int64_t t_125 = (int64_t)6;
float t_126;
uint8_t t_127 = v0->f37;
uint8_t t_128 = t_127;
switch (t_128) {
case INT64_C(1):
{
float t_129 = v0->f32;
float t_130 = v0->f36;
t_126 = (t_129 + t_130);
break;
}
default: {
float t_131 = v0->f28;
float t_132 = v0->f35;
t_126 = (t_131 + t_132);
break;
}
}
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905639, t_125, v4->len);
((float *)v4->p)[t_125] = t_126;
break;
}
default: {
break;
}
}
return INT64_C(0);
}
static inline tn_str * f_char(int32_t v0) {
uint8_t t_1 = (v0 < 128);
if (!t_1) {
t_1 = (v0 > 1114111);
}
uint8_t t_2 = t_1;
if (!t_2) {
uint8_t t_3 = (v0 >= 55296);
if (t_3) {
t_3 = (v0 <= 57343);
}
t_2 = t_3;
}
if (t_2) {
tn_str * t_4 = tn_chr(v0, 18975031386);
return t_4;
}
if ((v0 < 2048)) {
tn_str * t_5 = tn_chr((192 | (v0 >> (6 & 31))), 18975031389);
tn_str * t_6 = tn_chr((128 | (v0 & 63)), 18975031389);
tn_str * t_7 = tn_concat(t_5, t_6);
return t_7;
}
if ((v0 < 65536)) {
tn_str * t_8 = tn_chr((224 | (v0 >> (12 & 31))), 18975031392);
tn_str * t_9 = tn_chr((128 | ((v0 >> (6 & 31)) & 63)), 18975031392);
tn_str * t_10 = tn_chr((128 | (v0 & 63)), 18975031392);
tn_str * t_11 = tn_concat_n((tn_str *[]){ t_8, t_9, t_10 }, 3);
return t_11;
}
tn_str * t_12 = tn_chr((240 | (v0 >> (18 & 31))), 18975031394);
tn_str * t_13 = tn_chr((128 | ((v0 >> (12 & 31)) & 63)), 18975031394);
tn_str * t_14 = tn_chr((128 | ((v0 >> (6 & 31)) & 63)), 18975031394);
tn_str * t_15 = tn_chr((128 | (v0 & 63)), 18975031394);
tn_str * t_16 = tn_concat_n((tn_str *[]){ t_12, t_13, t_14, t_15 }, 4);
return t_16;
}
static inline int32_t f_byte_cff(tn_arr * v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 >= 0);
if (t_2) {
int32_t t_3 = v0->len;
t_2 = (v1 < t_3);
}
uint8_t t_4 = t_2;
switch (t_4) {
case INT64_C(1):
{
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 18991808538, t_5, v0->len);
int32_t t_6 = ((tn_u8 *)v0->p)[t_5];
t_1 = t_6;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline int32_t f_word_cff(tn_arr * v0, int32_t v1) {
int32_t t_1 = f_byte_cff(v0, v1);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 18991808542, 0, 0);
int32_t t_3 = f_byte_cff(v0, t_2);
return (((int32_t)((uint32_t)t_1 << (8 & 31))) | t_3);
}
static inline int32_t f_short_cff(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t t_1 = f_word_cff(v0, v1);
v2 = t_1;
int32_t t_2;
uint8_t t_3 = (v2 >= 32768);
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v2, 65536, &t_4), 0)) tn_panic(217, 18991808547, 0, 0);
t_2 = t_4;
break;
}
default: {
t_2 = v2;
break;
}
}
return t_2;
}
static inline int32_t f_place_cff(tn_arr * v0, int32_t v1) {
int32_t t_1;
int32_t t_2 = f_byte_cff(v0, v1);
uint8_t t_3 = (t_2 >= 16);
switch (t_3) {
case INT64_C(1):
{
t_1 = (-1);
break;
}
default: {
int32_t t_4 = f_word_cff(v0, v1);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_5), 0)) tn_panic(217, 18991808552, 0, 0);
int32_t t_6 = f_word_cff(v0, t_5);
t_1 = (((int32_t)((uint32_t)t_4 << (16 & 31))) | t_6);
break;
}
}
return t_1;
}
static inline S_cff_Index f__none_cff(void) {
return ((S_cff_Index){ .f0 = 0, .f1 = 0, .f2 = 1 });
}
static inline S_cff_Index f__index_cff(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_1), 0)) tn_panic(217, 18991808560, 0, 0);
int32_t t_2 = f_byte_cff(v0, t_1);
v2 = t_2;
S_cff_Index t_3;
uint8_t t_4 = (v2 < 1);
if (!t_4) {
t_4 = (v2 > 4);
}
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
S_cff_Index t_6 = f__none_cff();
t_3 = t_6;
break;
}
default: {
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_7), 0)) tn_panic(217, 18991808561, 0, 0);
int32_t t_8 = f_word_cff(v0, v1);
t_3 = ((S_cff_Index){ .f0 = t_7, .f1 = t_8, .f2 = v2 });
break;
}
}
return t_3;
}
static inline int32_t f__offset_cff(tn_arr * v0, S_cff_Index v1, int32_t v2) {
int64_t v3;
int32_t v4;
v3 = ((int64_t)INT64_C(0));
int32_t t_1 = v1.f2;
int32_t t_2 = t_1;
{
for (v4 = 0; v4 < t_2; v4++) {
int32_t t_3 = v1.f0;
int32_t t_4 = v1.f2;
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v2, t_4, &t_5), 0)) tn_panic(217, 18991808566, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_3, t_5, &t_6), 0)) tn_panic(217, 18991808566, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v4, &t_7), 0)) tn_panic(217, 18991808566, 0, 0);
int32_t t_8 = f_byte_cff(v0, t_7);
v3 = (((int64_t)((uint64_t)v3 << (8 & 63))) | ((int64_t)((int64_t)t_8)));
}

}

int64_t t_9 = ((int64_t)INT64_C(268435455));
int64_t t_10 = t_9 < v3 ? t_9 : v3;
if (__builtin_expect((int32_t)t_10 != t_10, 0)) tn_panic(17, 18991808567, t_10, 4);
return ((int32_t)t_10);
}
static inline S_cff__Part f__item_cff(tn_arr * v0, S_cff_Index v1, int32_t v2) {
int32_t v3;
uint8_t t_1 = (v2 < 0);
if (!t_1) {
int32_t t_2 = v1.f1;
t_1 = (v2 >= t_2);
}
if (t_1) {
return ((S_cff__Part){ .f0 = 0, .f1 = 0 });
}
int32_t t_3 = v1.f0;
int32_t t_4 = v1.f1;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 18991808572, 0, 0);
int32_t t_6 = v1.f2;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(t_5, t_6, &t_7), 0)) tn_panic(217, 18991808572, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_3, t_7, &t_8), 0)) tn_panic(217, 18991808572, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 18991808572, 0, 0);
v3 = t_9;
int32_t t_10 = f__offset_cff(v0, v1, v2);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, t_10, &t_11), 0)) tn_panic(217, 18991808573, 0, 0);
int32_t t_12 = f__offset_cff(v0, v1, (v2 + 1));
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v3, t_12, &t_13), 0)) tn_panic(217, 18991808573, 0, 0);
int32_t t_14 = v0->len;
int32_t t_15 = t_14 < t_13 ? t_14 : t_13;
return ((S_cff__Part){ .f0 = t_11, .f1 = t_15 });
}
static inline int32_t f__after_cff(tn_arr * v0, int32_t v1) {
S_cff_Index v2;
S_cff_Index t_1 = f__index_cff(v0, v1);
v2 = t_1;
int32_t t_2;
int32_t t_3 = f_word_cff(v0, v1);
uint8_t t_4 = (t_3 == 0);
switch (t_4) {
case INT64_C(1):
{
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_5), 0)) tn_panic(217, 18991808578, 0, 0);
t_2 = t_5;
break;
}
default: {
int32_t t_6 = v2.f0;
int32_t t_7 = v2.f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 18991808578, 0, 0);
int32_t t_9 = v2.f2;
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(t_8, t_9, &t_10), 0)) tn_panic(217, 18991808578, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_6, t_10, &t_11), 0)) tn_panic(217, 18991808578, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 18991808578, 0, 0);
int32_t t_13 = v2.f1;
int32_t t_14 = f__offset_cff(v0, v2, t_13);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_12, t_14, &t_15), 0)) tn_panic(217, 18991808578, 0, 0);
t_2 = t_15;
break;
}
}
return t_2;
}
static tn_arr * f__entry_cff(tn_arr * v0, S_cff__Part v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5156, 18991808583);
v3 = t_1;
int32_t t_2 = v1.f0;
v4 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
for (;;) { tn_release(m_3); tn_del_round(dr_4);
int32_t t_5 = v1.f1;
if (!(v4 < t_5)) break;
int32_t t_6 = f_byte_cff(v0, v4);
v5 = t_6;
v4 = (v4 + 1);
if ((v5 == 28)) {
int32_t t_7 = f_short_cff(v0, v4);
tn_del_alive(v3, 0, 18991808589);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((int32_t *)v3->p)[v3->len++] = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_8), 0)) tn_panic(217, 18991808590, 0, 0);
v4 = t_8;
} else {
if ((v5 == 29)) {
int32_t t_9 = f_place_cff(v0, v4);
tn_del_alive(v3, 0, 18991808592);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((int32_t *)v3->p)[v3->len++] = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_10), 0)) tn_panic(217, 18991808593, 0, 0);
v4 = t_10;
} else {
if ((v5 == 30)) {
for (;;) {
int32_t t_11 = v1.f1;
uint8_t t_12 = (v4 < t_11);
if (t_12) {
int32_t t_13 = f_byte_cff(v0, v4);
t_12 = ((t_13 & 15) != 15);
}
if (!t_12) break;
v4 = (v4 + 1);
}


int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_14), 0)) tn_panic(217, 18991808596, 0, 0);
v4 = t_14;
tn_del_alive(v3, 0, 18991808597);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((int32_t *)v3->p)[v3->len++] = 0;
} else {
if ((v5 >= 251)) {
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow((- (v5 - 251)), 256, &t_15), 0)) tn_panic(217, 18991808599, 0, 0);
int32_t t_16 = f_byte_cff(v0, v4);
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(t_15, t_16, &t_17), 0)) tn_panic(217, 18991808599, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_sub_overflow(t_17, 108, &t_18), 0)) tn_panic(217, 18991808599, 0, 0);
tn_del_alive(v3, 0, 18991808599);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((int32_t *)v3->p)[v3->len++] = t_18;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_19), 0)) tn_panic(217, 18991808600, 0, 0);
v4 = t_19;
} else {
if ((v5 >= 247)) {
int32_t t_20 = f_byte_cff(v0, v4);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(((v5 - 247) * 256), t_20, &t_21), 0)) tn_panic(217, 18991808602, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, 108, &t_22), 0)) tn_panic(217, 18991808602, 0, 0);
tn_del_alive(v3, 0, 18991808602);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((int32_t *)v3->p)[v3->len++] = t_22;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_23), 0)) tn_panic(217, 18991808603, 0, 0);
v4 = t_23;
} else {
if ((v5 >= 32)) {
tn_del_alive(v3, 0, 18991808604);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
((int32_t *)v3->p)[v3->len++] = (v5 - 139);
} else {
v6 = v5;
if ((v5 == 12)) {
int32_t t_24 = f_byte_cff(v0, v4);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(256, t_24, &t_25), 0)) tn_panic(217, 18991808607, 0, 0);
v6 = t_25;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_26), 0)) tn_panic(217, 18991808608, 0, 0);
v4 = t_26;
}
if ((v6 == v2)) {
tn_arr * t_27 = v3;
tn_side_exit(&sv0);
tn_arr * t_28 = t_27;
tn_del_out(dr_4);
return t_28;
}
tn_arr * t_29 = tn_del_arr_new(&sv0, 0, 4, 5156, 18991808611);
v3 = t_29;
}
}
}
}
}
}
}
tn_release(m_3); tn_del_round(dr_4);
tn_side_exit(&sv0); tn_del_out(dr_4);
tn_arr * t_30 = tn_del_arr_new(0, 0, 4, 5156, 18991808614);
return t_30;
}
static inline int32_t f__value_cff(tn_arr * v0, S_cff__Part v1, int32_t v2, int32_t v3) {
tn_arr * v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = f__entry_cff(v0, v1, v2);
v4 = t_2;
int32_t t_3;
int32_t t_4 = v4->len;
uint8_t t_5 = (t_4 > 0);
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808619, t_6, v4->len);
int32_t t_7 = ((int32_t *)v4->p)[t_6];
t_3 = t_7;
break;
}
default: {
t_3 = v3;
break;
}
}
int32_t t_8 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_8;
}
static inline S_cff_Index f__local_cff(tn_arr * v0, int32_t v1, S_cff__Part v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_arr * t_1 = f__entry_cff(v0, v2, 18);
v3 = t_1;
int32_t t_2 = v3->len;
uint8_t t_3 = (t_2 < 2);
if (!t_3) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v3->len, 0)) tn_panic(1, 18991808624, t_4, v3->len);
int32_t t_5 = ((int32_t *)v3->p)[t_4];
t_3 = (t_5 <= 0);
}
uint8_t t_6 = t_3;
if (!t_6) {
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v3->len, 0)) tn_panic(1, 18991808624, t_7, v3->len);
int32_t t_8 = ((int32_t *)v3->p)[t_7];
t_6 = (t_8 <= 0);
}
if (t_6) {
S_cff_Index t_9 = f__none_cff();
return t_9;
}
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v3->len, 0)) tn_panic(1, 18991808625, t_10, v3->len);
int32_t t_11 = ((int32_t *)v3->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, t_11, &t_12), 0)) tn_panic(217, 18991808625, 0, 0);
v4 = t_12;
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v3->len, 0)) tn_panic(1, 18991808626, t_13, v3->len);
int32_t t_14 = ((int32_t *)v3->p)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v4, t_14, &t_15), 0)) tn_panic(217, 18991808626, 0, 0);
int32_t t_16 = v0->len;
int32_t t_17 = t_16 < t_15 ? t_16 : t_15;
int32_t t_18 = f__value_cff(v0, ((S_cff__Part){ .f0 = v4, .f1 = t_17 }), 19, 0);
v5 = t_18;
S_cff_Index t_19;
uint8_t t_20 = (v5 > 0);
switch (t_20) {
case INT64_C(1):
{
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v4, v5, &t_21), 0)) tn_panic(217, 18991808627, 0, 0);
S_cff_Index t_22 = f__index_cff(v0, t_21);
t_19 = t_22;
break;
}
default: {
S_cff_Index t_23 = f__none_cff();
t_19 = t_23;
break;
}
}
return t_19;
}
static inline S_cff_Cff f_nothing_cff(void) {
S_cff_Index t_1 = f__none_cff();
S_cff_Index t_2 = f__none_cff();
S_cff_Index t_3 = f__none_cff();
S_cff_Index t_4 = f__none_cff();
return ((S_cff_Cff){ .f0 = 0, .f1 = t_1, .f2 = t_2, .f3 = t_3, .f4 = t_4, .f5 = 0 });
}
static tn_enum * f_open_cff(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
S_cff__Part v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_1), 0)) tn_panic(217, 18991808637, 0, 0);
int32_t t_2 = f_byte_cff(v0, t_1);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, t_2, &t_3), 0)) tn_panic(217, 18991808637, 0, 0);
v2 = t_3;
int32_t t_4 = f__after_cff(v0, v2);
v3 = t_4;
int32_t t_5 = f__after_cff(v0, v3);
v4 = t_5;
int32_t t_6 = f__after_cff(v0, v4);
v5 = t_6;
S_cff_Index t_7 = f__index_cff(v0, v3);
S_cff__Part t_8 = f__item_cff(v0, t_7, 0);
v6 = t_8;
int32_t t_9 = f__value_cff(v0, v6, 17, 0);
v7 = t_9;
int32_t t_10 = f__value_cff(v0, v6, (256 + 36), 0);
v8 = t_10;
int32_t t_11 = f__value_cff(v0, v6, (256 + 37), 0);
v9 = t_11;
uint8_t t_12 = (v7 <= 0);
if (!t_12) {
int32_t t_13 = f__value_cff(v0, v6, (256 + 6), 2);
t_12 = (t_13 != 2);
}
uint8_t t_14 = t_12;
if (!t_14) {
uint8_t t_15 = (v8 > 0);
if (t_15) {
t_15 = (v9 <= 0);
}
t_14 = t_15;
}
if (t_14) {
static const struct { int32_t len; char d[29]; } s_16 = { 28, { 110,111,32,111,117,116,108,105,110,101,115,32,116,104,97,116,32,99,97,110,32,98,101,32,114,101,97,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_17 = tn_alloc(sizeof(V_93a359bc_286));
#else
tn_enum * t_17 = tn_alloc(sizeof(V_ea9277c9_286));
#endif
t_17->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_286 *)t_17)->f0 = ((tn_str *)&s_16);
#else
((V_ea9277c9_286 *)t_17)->f0 = ((tn_str *)&s_16);
#endif
return t_17;
}
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v1, v7, &t_18), 0)) tn_panic(217, 18991808646, 0, 0);
S_cff_Index t_19 = f__index_cff(v0, t_18);
S_cff_Index t_20 = f__index_cff(v0, v5);
S_cff_Index t_21 = f__local_cff(v0, v1, v6);
S_cff_Index t_22;
uint8_t t_23 = (v8 > 0);
switch (t_23) {
case INT64_C(1):
{
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v1, v8, &t_24), 0)) tn_panic(217, 18991808646, 0, 0);
S_cff_Index t_25 = f__index_cff(v0, t_24);
t_22 = t_25;
break;
}
default: {
S_cff_Index t_26 = f__none_cff();
t_22 = t_26;
break;
}
}
int32_t t_27;
uint8_t t_28 = (v8 > 0);
switch (t_28) {
case INT64_C(1):
{
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v1, v9, &t_29), 0)) tn_panic(217, 18991808646, 0, 0);
t_27 = t_29;
break;
}
default: {
t_27 = 0;
break;
}
}
tn_enum * t_30 = tn_alloc(sizeof(V_9776ceed));
t_30->tag = 0;
((V_9776ceed *)t_30)->f0 = ((S_cff_Cff){ .f0 = v1, .f1 = t_19, .f2 = t_20, .f3 = t_21, .f4 = t_22, .f5 = t_27 });
return t_30;
}
static inline S_cff_Index f__subroutines(tn_arr * v0, S_cff_Cff v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t t_1 = v1.f5;
if ((t_1 == 0)) {
S_cff_Index t_2 = v1.f3;
return t_2;
}
v3 = (-1);
int32_t t_3 = v1.f5;
int32_t t_4 = f_byte_cff(v0, t_3);
if ((t_4 == 0)) {
int32_t t_5 = v1.f5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 18991808652, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v2, &t_7), 0)) tn_panic(217, 18991808652, 0, 0);
int32_t t_8 = f_byte_cff(v0, t_7);
v3 = t_8;
} else {
int32_t t_9 = v1.f5;
int32_t t_10 = f_byte_cff(v0, t_9);
if ((t_10 == 3)) {
int32_t t_11 = v1.f5;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 18991808653, 0, 0);
int32_t t_13 = f_word_cff(v0, t_12);
int32_t t_14 = t_13;
{
for (v4 = 0; v4 < t_14; v4++) {
int32_t t_15 = v1.f5;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, 3, &t_16), 0)) tn_panic(217, 18991808654, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(v4, 3, &t_17), 0)) tn_panic(217, 18991808654, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_16, t_17, &t_18), 0)) tn_panic(217, 18991808654, 0, 0);
v5 = t_18;
int32_t t_19 = f_word_cff(v0, v5);
uint8_t t_20 = (v2 >= t_19);
if (t_20) {
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v5, 3, &t_21), 0)) tn_panic(217, 18991808655, 0, 0);
int32_t t_22 = f_word_cff(v0, t_21);
t_20 = (v2 < t_22);
}
if (t_20) {
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_23), 0)) tn_panic(217, 18991808656, 0, 0);
int32_t t_24 = f_byte_cff(v0, t_23);
v3 = t_24;
break;
}
}

}

}
}
int32_t t_25 = v1.f0;
S_cff_Index t_26 = v1.f4;
S_cff__Part t_27 = f__item_cff(v0, t_26, v3);
S_cff_Index t_28 = f__local_cff(v0, t_25, t_27);
return t_28;
}
static inline int32_t f_whole_cff(float v0) {
int32_t t_1 = tn_f2i32(v0);
int32_t t_2 = 32767 < t_1 ? 32767 : t_1;
int32_t t_3 = (-32768);
int32_t t_4 = t_2 > t_3 ? t_2 : t_3;
return t_4;
}
static void f__close_cff(S_cff__Pen * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v0->f1;
float t_2 = v0->f3;
uint8_t t_3 = (t_1 != t_2);
if (!t_3) {
float t_4 = v0->f2;
float t_5 = v0->f4;
t_3 = (t_4 != t_5);
}
if (t_3) {
tn_arr * t_6 = v0->f0;
float t_7 = v0->f3;
int32_t t_8 = f_whole_cff(t_7);
float t_9 = v0->f4;
int32_t t_10 = f_whole_cff(t_9);
S_outline_Step t_11 = f_line_outline(t_8, t_10);
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, sizeof(S_outline_Step), ks);
((S_outline_Step *)t_6->p)[t_6->len++] = t_11;
}
}
static void f__move_cff(S_cff__Pen * v0, float v1, float v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__close_cff(v0);
float t_1 = v0->f1;
v0->f1 = (t_1 + v1);
float t_2 = v0->f2;
v0->f2 = (t_2 + v2);
float t_3 = v0->f1;
v0->f3 = t_3;
float t_4 = v0->f2;
v0->f4 = t_4;
tn_arr * t_5 = v0->f0;
float t_6 = v0->f1;
int32_t t_7 = f_whole_cff(t_6);
float t_8 = v0->f2;
int32_t t_9 = f_whole_cff(t_8);
S_outline_Step t_10 = f_move_outline(t_7, t_9);
if (__builtin_expect(t_5->len == t_5->cap, 0)) tn_grow_in(t_5, sizeof(S_outline_Step), ks);
((S_outline_Step *)t_5->p)[t_5->len++] = t_10;
}
static void f__line_cff(S_cff__Pen * v0, float v1, float v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v0->f1;
v0->f1 = (t_1 + v1);
float t_2 = v0->f2;
v0->f2 = (t_2 + v2);
tn_arr * t_3 = v0->f0;
float t_4 = v0->f1;
int32_t t_5 = f_whole_cff(t_4);
float t_6 = v0->f2;
int32_t t_7 = f_whole_cff(t_6);
S_outline_Step t_8 = f_line_outline(t_5, t_7);
if (__builtin_expect(t_3->len == t_3->cap, 0)) tn_grow_in(t_3, sizeof(S_outline_Step), ks);
((S_outline_Step *)t_3->p)[t_3->len++] = t_8;
}
static void f__curve_cff(S_cff__Pen * v0, float v1, float v2, float v3, float v4, float v5, float v6) {
float v7;
float v8;
float v9;
float v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v0->f1;
v7 = (t_1 + v1);
float t_2 = v0->f2;
v8 = (t_2 + v2);
v9 = (v7 + v3);
v10 = (v8 + v4);
v0->f1 = (v9 + v5);
v0->f2 = (v10 + v6);
tn_arr * t_3 = v0->f0;
float t_4 = v0->f1;
int32_t t_5 = f_whole_cff(t_4);
float t_6 = v0->f2;
int32_t t_7 = f_whole_cff(t_6);
int32_t t_8 = f_whole_cff(v7);
int32_t t_9 = f_whole_cff(v8);
int32_t t_10 = f_whole_cff(v9);
int32_t t_11 = f_whole_cff(v10);
if (__builtin_expect(t_3->len == t_3->cap, 0)) tn_grow_in(t_3, sizeof(S_outline_Step), ks);
((S_outline_Step *)t_3->p)[t_3->len++] = ((S_outline_Step){ .f0 = 3, .f1 = t_5, .f2 = t_7, .f3 = t_8, .f4 = t_9, .f5 = t_10, .f6 = t_11 });
}
static inline int32_t f__curves_cff(S_cff__Pen * v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v4 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m_1 = tn_mark();
int64_t dr_2 = tn_del_in();
for (;;) { tn_release(m_1); tn_del_round(dr_2);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v4, 5, &t_3), 0)) tn_panic(217, 18991808705, 0, 0);
if (!(t_3 < v3)) break;
int64_t t_4 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808706, t_4, v1->len);
float t_5 = ((float *)v1->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_6), 0)) tn_panic(217, 18991808706, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808706, t_7, v1->len);
float t_8 = ((float *)v1->p)[t_7];
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_9), 0)) tn_panic(217, 18991808706, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808706, t_10, v1->len);
float t_11 = ((float *)v1->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, 3, &t_12), 0)) tn_panic(217, 18991808706, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808706, t_13, v1->len);
float t_14 = ((float *)v1->p)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_15), 0)) tn_panic(217, 18991808706, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808706, t_16, v1->len);
float t_17 = ((float *)v1->p)[t_16];
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v4, 5, &t_18), 0)) tn_panic(217, 18991808706, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808706, t_19, v1->len);
float t_20 = ((float *)v1->p)[t_19];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__curve_cff(v0, t_5, t_8, t_11, t_14, t_17, t_20);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_21), 0)) tn_panic(217, 18991808707, 0, 0);
v4 = t_21;
}
tn_release(m_1); tn_del_round(dr_2);
tn_side_exit(&sv0); tn_del_out(dr_2);
return v4;
}
static inline int32_t f__lines_cff(S_cff__Pen * v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v4 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m_1 = tn_mark();
int64_t dr_2 = tn_del_in();
for (;;) { tn_release(m_1); tn_del_round(dr_2);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_3), 0)) tn_panic(217, 18991808714, 0, 0);
if (!(t_3 < v3)) break;
int64_t t_4 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808715, t_4, v1->len);
float t_5 = ((float *)v1->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_6), 0)) tn_panic(217, 18991808715, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808715, t_7, v1->len);
float t_8 = ((float *)v1->p)[t_7];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__line_cff(v0, t_5, t_8);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_9), 0)) tn_panic(217, 18991808716, 0, 0);
v4 = t_9;
}
tn_release(m_1); tn_del_round(dr_2);
tn_side_exit(&sv0); tn_del_out(dr_2);
return v4;
}
static tn_arr * f_outline_of_cff(tn_arr * v0, S_cff_Cff v1, int32_t v2) {
S_cff__Pen * v3;
tn_arr * v4;
tn_arr * v5;
S_cff_Index v6;
uint8_t v7;
S_cff__Part v8;
int32_t v9;
int32_t v10;
uint8_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
S_cff_Index v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
float v20;
int32_t v21;
int32_t v22;
int32_t v23;
float v24;
int32_t v25;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_outline_Step), 18991808723);
S_cff__Pen * t_2 = tn_alloc(sizeof(S_cff__Pen));
t_2->f0 = t_1;
t_2->f1 = (0.0f);
t_2->f2 = (0.0f);
t_2->f3 = (0.0f);
t_2->f4 = (0.0f);
v3 = t_2;
tn_arr * t_3 = tn_del_arr_new(0, 0, 4, 5159, 18991808724);
v4 = t_3;
tn_arr * t_4 = tn_arr_new(0, sizeof(S_cff__Part), 18991808725);
v5 = t_4;
S_cff_Index t_5 = v1.f3;
v6 = t_5;
int32_t t_6 = v1.f5;
v7 = (t_6 == 0);
S_cff_Index t_7 = v1.f1;
S_cff__Part t_8 = f__item_cff(v0, t_7, v2);
v8 = t_8;
int32_t t_9 = v8.f0;
v9 = t_9;
v10 = 0;
v11 = 1;
v12 = 1000000;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
for (;;) { tn_release(m_10); tn_del_round(dr_11);
int32_t t_12 = v8.f1;
uint8_t t_13 = (v9 < t_12);
if (t_13) {
t_13 = (v12 > 0);
}
if (!t_13) break;
v12 = (v12 - 1);
int32_t t_14 = f_byte_cff(v0, v9);
v13 = t_14;
v9 = (v9 + 1);
int32_t t_15 = v4->len;
v14 = t_15;
uint8_t t_16 = (v13 >= 32);
if (!t_16) {
t_16 = (v13 == 28);
}
if (t_16) {
if ((v14 >= 48)) {
tn_arr * t_17 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808739);
tn_arr * t_18 = t_17;
tn_side_exit(&sv0);
tn_arr * t_19 = t_18;
tn_del_out(dr_11);
return t_19;
}
if ((v13 == 28)) {
int32_t t_20 = f_short_cff(v0, v9);
tn_del_alive(v4, 0, 18991808741);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
((float *)v4->p)[v4->len++] = ((float)t_20);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_21), 0)) tn_panic(217, 18991808742, 0, 0);
v9 = t_21;
} else {
if ((v13 == 255)) {
int32_t t_22 = f_short_cff(v0, v9);
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(t_22, 65536, &t_23), 0)) tn_panic(217, 18991808744, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_24), 0)) tn_panic(217, 18991808744, 0, 0);
int32_t t_25 = f_word_cff(v0, t_24);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_23, t_25, &t_26), 0)) tn_panic(217, 18991808744, 0, 0);
tn_del_alive(v4, 0, 18991808744);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
((float *)v4->p)[v4->len++] = (((float)t_26) / (65536.0f));
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_27), 0)) tn_panic(217, 18991808745, 0, 0);
v9 = t_27;
} else {
if ((v13 >= 251)) {
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow((- (v13 - 251)), 256, &t_28), 0)) tn_panic(217, 18991808747, 0, 0);
int32_t t_29 = f_byte_cff(v0, v9);
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(t_28, t_29, &t_30), 0)) tn_panic(217, 18991808747, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_sub_overflow(t_30, 108, &t_31), 0)) tn_panic(217, 18991808747, 0, 0);
tn_del_alive(v4, 0, 18991808747);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
((float *)v4->p)[v4->len++] = ((float)t_31);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_32), 0)) tn_panic(217, 18991808748, 0, 0);
v9 = t_32;
} else {
if ((v13 >= 247)) {
int32_t t_33 = f_byte_cff(v0, v9);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(((v13 - 247) * 256), t_33, &t_34), 0)) tn_panic(217, 18991808750, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, 108, &t_35), 0)) tn_panic(217, 18991808750, 0, 0);
tn_del_alive(v4, 0, 18991808750);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
((float *)v4->p)[v4->len++] = ((float)t_35);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_36), 0)) tn_panic(217, 18991808751, 0, 0);
v9 = t_36;
} else {
int32_t t_37; if (__builtin_expect(__builtin_sub_overflow(v13, 139, &t_37), 0)) tn_panic(217, 18991808752, 0, 0);
tn_del_alive(v4, 0, 18991808752);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
((float *)v4->p)[v4->len++] = ((float)t_37);
}
}
}
}
continue;
}
uint8_t t_38 = (v13 == 10);
if (!t_38) {
t_38 = (v13 == 29);
}
if (t_38) {
uint8_t t_39 = (v14 < 1);
if (!t_39) {
int32_t t_40 = v5->len;
t_39 = (t_40 >= 10);
}
if (t_39) {
tn_arr * t_41 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808756);
tn_arr * t_42 = t_41;
tn_side_exit(&sv0);
tn_arr * t_43 = t_42;
tn_del_out(dr_11);
return t_43;
}
uint8_t t_44 = (v13 == 10);
if (t_44) {
t_44 = (!v7);
}
if (t_44) {
S_cff_Index t_45 = f__subroutines(v0, v1, v2);
v6 = t_45;
v7 = 1;
}
S_cff_Index t_46;
uint8_t t_47 = (v13 == 10);
switch (t_47) {
case INT64_C(1):
{
t_46 = v6;
break;
}
default: {
S_cff_Index t_48 = v1.f2;
t_46 = t_48;
break;
}
}
v15 = t_46;
int32_t t_49;
int32_t t_50 = v15.f1;
uint8_t t_51 = (t_50 >= 33900);
switch (t_51) {
case INT64_C(1):
{
t_49 = 32768;
break;
}
default: {
int32_t t_52;
int32_t t_53 = v15.f1;
uint8_t t_54 = (t_53 >= 1240);
switch (t_54) {
case INT64_C(1):
{
t_52 = 1131;
break;
}
default: {
t_52 = 107;
break;
}
}
t_49 = t_52;
break;
}
}
v16 = t_49;
int32_t t_55 = v8.f1;
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, sizeof(S_cff__Part), &sv0);
((S_cff__Part *)v5->p)[v5->len++] = ((S_cff__Part){ .f0 = v9, .f1 = t_55 });
int64_t t_56 = ((int64_t)v14 - (int64_t)1);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808764, t_56, v4->len);
float t_57 = ((float *)v4->p)[t_56];
int32_t t_58 = tn_f2i32(t_57);
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, v16, &t_59), 0)) tn_panic(217, 18991808764, 0, 0);
S_cff__Part t_60 = f__item_cff(v0, v15, t_59);
v8 = t_60;
int32_t t_61 = v8.f0;
v9 = t_61;
if (__builtin_expect(v4->len == 0, 0)) tn_panic(4, 18991808766, 0, 0);
float t_62 = ((float *)v4->p)[--v4->len];
int32_t t_63 = v8.f1;
int32_t t_64 = v8.f0;
if ((t_63 <= t_64)) {
tn_arr * t_65 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808767);
tn_arr * t_66 = t_65;
tn_side_exit(&sv0);
tn_arr * t_67 = t_66;
tn_del_out(dr_11);
return t_67;
}
continue;
}
if ((v13 == 11)) {
int32_t t_68 = v5->len;
if ((t_68 == 0)) {
tn_arr * t_69 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808771);
tn_arr * t_70 = t_69;
tn_side_exit(&sv0);
tn_arr * t_71 = t_70;
tn_del_out(dr_11);
return t_71;
}
int32_t t_72 = v5->len;
int64_t t_73 = ((int64_t)t_72 - (int64_t)1);
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v5->len, 0)) tn_panic(1, 18991808772, t_73, v5->len);
S_cff__Part t_74 = ((S_cff__Part *)v5->p)[t_73];
v8 = t_74;
int32_t t_75 = v8.f0;
v9 = t_75;
if (__builtin_expect(v5->len == 0, 0)) tn_panic(4, 18991808774, 0, 0);
S_cff__Part t_76 = ((S_cff__Part *)v5->p)[--v5->len];
continue;
}
int32_t t_77 = v13;
switch (t_77) {
case INT64_C(1):
case INT64_C(3):
case INT64_C(18):
case INT64_C(23):
{
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(v10, (v14 / 2), &t_78), 0)) tn_panic(217, 18991808778, 0, 0);
v10 = t_78;
break;
}
case INT64_C(19):
case INT64_C(20):
{
if (v11) {
int32_t t_79; if (__builtin_expect(__builtin_add_overflow(v10, (v14 / 2), &t_79), 0)) tn_panic(217, 18991808780, 0, 0);
v10 = t_79;
}
v11 = 0;
int32_t t_80; if (__builtin_expect(__builtin_add_overflow(v10, 7, &t_80), 0)) tn_panic(217, 18991808782, 0, 0);
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(v9, (t_80 / 8), &t_81), 0)) tn_panic(217, 18991808782, 0, 0);
v9 = t_81;
break;
}
case INT64_C(14):
{
tn_ks = &sv0; tn_ksd = 0;
f__close_cff(v3);
tn_arr * t_82 = v3->f0;
tn_arr * t_83 = t_82;
tn_side_exit(&sv0);
tn_arr * t_84 = t_83;
tn_del_out(dr_11);
return t_84;
break;
}
case INT64_C(21):
case INT64_C(22):
case INT64_C(4):
{
v11 = 0;
int32_t t_85;
uint8_t t_86 = (v13 == 21);
switch (t_86) {
case INT64_C(1):
{
t_85 = 2;
break;
}
default: {
t_85 = 1;
break;
}
}
if ((v14 < t_85)) {
tn_arr * t_87 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808790);
tn_arr * t_88 = t_87;
tn_side_exit(&sv0);
tn_arr * t_89 = t_88;
tn_del_out(dr_11);
return t_89;
}
float t_90;
uint8_t t_91 = (v13 == 21);
switch (t_91) {
case INT64_C(1):
{
int64_t t_92 = ((int64_t)v14 - (int64_t)2);
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808791, t_92, v4->len);
float t_93 = ((float *)v4->p)[t_92];
t_90 = t_93;
break;
}
default: {
float t_94;
uint8_t t_95 = (v13 == 22);
switch (t_95) {
case INT64_C(1):
{
int64_t t_96 = ((int64_t)v14 - (int64_t)1);
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808791, t_96, v4->len);
float t_97 = ((float *)v4->p)[t_96];
t_94 = t_97;
break;
}
default: {
t_94 = (0.0f);
break;
}
}
t_90 = t_94;
break;
}
}
float t_98;
uint8_t t_99 = (v13 == 22);
switch (t_99) {
case INT64_C(1):
{
t_98 = (0.0f);
break;
}
default: {
int64_t t_100 = ((int64_t)v14 - (int64_t)1);
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808791, t_100, v4->len);
float t_101 = ((float *)v4->p)[t_100];
t_98 = t_101;
break;
}
}
tn_ks = &sv0; tn_ksd = 0;
f__move_cff(v3, t_90, t_98);
break;
}
case INT64_C(5):
{
tn_ks = &sv0; tn_ksd = 0;
int32_t t_102 = f__lines_cff(v3, v4, 0, v14);
if ((t_102 == 0)) {
tn_arr * t_103 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808794);
tn_arr * t_104 = t_103;
tn_side_exit(&sv0);
tn_arr * t_105 = t_104;
tn_del_out(dr_11);
return t_105;
}
break;
}
case INT64_C(6):
case INT64_C(7):
{
if ((v14 < 1)) {
tn_arr * t_106 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808797);
tn_arr * t_107 = t_106;
tn_side_exit(&sv0);
tn_arr * t_108 = t_107;
tn_del_out(dr_11);
return t_108;
}
int32_t t_109 = v14;
tn_side sv1; tn_side_enter(&sv1);
char *m_110 = tn_mark();
int64_t dr_111 = tn_del_in();
{
for (v17 = 0; v17 < t_109; v17++) { tn_release(m_110); tn_del_round(dr_111);
if ((((v17 % 2) == 0) == (v13 == 6))) {
int64_t t_112 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808799, t_112, v4->len);
float t_113 = ((float *)v4->p)[t_112];
tn_ks = &sv0; tn_ksd = 0;
f__line_cff(v3, t_113, (0.0f));
} else {
int64_t t_114 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808799, t_114, v4->len);
float t_115 = ((float *)v4->p)[t_114];
tn_ks = &sv0; tn_ksd = 0;
f__line_cff(v3, (0.0f), t_115);
}
}
tn_release(m_110); tn_del_round(dr_111);
}
tn_side_exit(&sv1); tn_del_out(dr_111);
break;
}
case INT64_C(30):
case INT64_C(31):
{
if ((v14 < 4)) {
tn_arr * t_116 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808803);
tn_arr * t_117 = t_116;
tn_side_exit(&sv0);
tn_arr * t_118 = t_117;
tn_del_out(dr_11);
return t_118;
}
int32_t t_119 = (v14 / 4);
tn_side sv2; tn_side_enter(&sv2);
char *m_120 = tn_mark();
int64_t dr_121 = tn_del_in();
{
for (v18 = 0; v18 < t_119; v18++) { tn_release(m_120); tn_del_round(dr_121);
v19 = (v18 * 4);
float t_122;
uint8_t t_123 = ((v14 - v19) == 5);
switch (t_123) {
case INT64_C(1):
{
int64_t t_124 = ((int64_t)v19 + (int64_t)4);
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808806, t_124, v4->len);
float t_125 = ((float *)v4->p)[t_124];
t_122 = t_125;
break;
}
default: {
t_122 = (0.0f);
break;
}
}
v20 = t_122;
if ((((v18 % 2) == 0) == (v13 == 31))) {
int64_t t_126 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808807, t_126, v4->len);
float t_127 = ((float *)v4->p)[t_126];
int64_t t_128 = ((int64_t)v19 + (int64_t)1);
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808807, t_128, v4->len);
float t_129 = ((float *)v4->p)[t_128];
int64_t t_130 = ((int64_t)v19 + (int64_t)2);
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808807, t_130, v4->len);
float t_131 = ((float *)v4->p)[t_130];
int64_t t_132 = ((int64_t)v19 + (int64_t)3);
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808807, t_132, v4->len);
float t_133 = ((float *)v4->p)[t_132];
tn_ks = &sv0; tn_ksd = 0;
f__curve_cff(v3, t_127, (0.0f), t_129, t_131, v20, t_133);
} else {
int64_t t_134 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808807, t_134, v4->len);
float t_135 = ((float *)v4->p)[t_134];
int64_t t_136 = ((int64_t)v19 + (int64_t)1);
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808807, t_136, v4->len);
float t_137 = ((float *)v4->p)[t_136];
int64_t t_138 = ((int64_t)v19 + (int64_t)2);
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808807, t_138, v4->len);
float t_139 = ((float *)v4->p)[t_138];
int64_t t_140 = ((int64_t)v19 + (int64_t)3);
if (__builtin_expect((uint64_t)t_140 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808807, t_140, v4->len);
float t_141 = ((float *)v4->p)[t_140];
tn_ks = &sv0; tn_ksd = 0;
f__curve_cff(v3, (0.0f), t_135, t_137, t_139, t_141, v20);
}
}
tn_release(m_120); tn_del_round(dr_121);
}
tn_side_exit(&sv2); tn_del_out(dr_121);
break;
}
case INT64_C(8):
{
tn_ks = &sv0; tn_ksd = 0;
int32_t t_142 = f__curves_cff(v3, v4, 0, v14);
if ((t_142 == 0)) {
tn_arr * t_143 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808811);
tn_arr * t_144 = t_143;
tn_side_exit(&sv0);
tn_arr * t_145 = t_144;
tn_del_out(dr_11);
return t_145;
}
break;
}
case INT64_C(24):
{
if ((v14 < 8)) {
tn_arr * t_146 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808814);
tn_arr * t_147 = t_146;
tn_side_exit(&sv0);
tn_arr * t_148 = t_147;
tn_del_out(dr_11);
return t_148;
}
tn_ks = &sv0; tn_ksd = 0;
int32_t t_149 = f__curves_cff(v3, v4, 0, (v14 - 2));
v21 = t_149;
int64_t t_150 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808816, t_150, v4->len);
float t_151 = ((float *)v4->p)[t_150];
int32_t t_152; if (__builtin_expect(__builtin_add_overflow(v21, 1, &t_152), 0)) tn_panic(217, 18991808816, 0, 0);
int64_t t_153 = (int64_t)t_152;
if (__builtin_expect((uint64_t)t_153 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808816, t_153, v4->len);
float t_154 = ((float *)v4->p)[t_153];
tn_ks = &sv0; tn_ksd = 0;
f__line_cff(v3, t_151, t_154);
break;
}
case INT64_C(25):
{
if ((v14 < 8)) {
tn_arr * t_155 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808819);
tn_arr * t_156 = t_155;
tn_side_exit(&sv0);
tn_arr * t_157 = t_156;
tn_del_out(dr_11);
return t_157;
}
tn_ks = &sv0; tn_ksd = 0;
int32_t t_158 = f__lines_cff(v3, v4, 0, (v14 - 6));
v22 = t_158;
int32_t t_159; if (__builtin_expect(__builtin_add_overflow(v22, 5, &t_159), 0)) tn_panic(217, 18991808821, 0, 0);
if ((t_159 >= v14)) {
tn_arr * t_160 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808821);
tn_arr * t_161 = t_160;
tn_side_exit(&sv0);
tn_arr * t_162 = t_161;
tn_del_out(dr_11);
return t_162;
}
tn_ks = &sv0; tn_ksd = 0;
int32_t t_163 = f__curves_cff(v3, v4, v22, v14);
break;
}
case INT64_C(26):
case INT64_C(27):
{
if ((v14 < 4)) {
tn_arr * t_164 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808825);
tn_arr * t_165 = t_164;
tn_side_exit(&sv0);
tn_arr * t_166 = t_165;
tn_del_out(dr_11);
return t_166;
}
v23 = (v14 % 2);
float t_167;
uint8_t t_168 = (v23 == 1);
switch (t_168) {
case INT64_C(1):
{
int64_t t_169 = (int64_t)0;
if (__builtin_expect((uint64_t)t_169 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808827, t_169, v4->len);
float t_170 = ((float *)v4->p)[t_169];
t_167 = t_170;
break;
}
default: {
t_167 = (0.0f);
break;
}
}
v24 = t_167;
tn_side sv3; tn_side_enter(&sv3);
char *m_171 = tn_mark();
int64_t dr_172 = tn_del_in();
for (;;) { tn_release(m_171); tn_del_round(dr_172);
int32_t t_173; if (__builtin_expect(__builtin_add_overflow(v23, 3, &t_173), 0)) tn_panic(217, 18991808828, 0, 0);
if (!(t_173 < v14)) break;
if ((v13 == 27)) {
int64_t t_174 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_174 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808829, t_174, v4->len);
float t_175 = ((float *)v4->p)[t_174];
int32_t t_176; if (__builtin_expect(__builtin_add_overflow(v23, 1, &t_176), 0)) tn_panic(217, 18991808829, 0, 0);
int64_t t_177 = (int64_t)t_176;
if (__builtin_expect((uint64_t)t_177 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808829, t_177, v4->len);
float t_178 = ((float *)v4->p)[t_177];
int32_t t_179; if (__builtin_expect(__builtin_add_overflow(v23, 2, &t_179), 0)) tn_panic(217, 18991808829, 0, 0);
int64_t t_180 = (int64_t)t_179;
if (__builtin_expect((uint64_t)t_180 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808829, t_180, v4->len);
float t_181 = ((float *)v4->p)[t_180];
int32_t t_182; if (__builtin_expect(__builtin_add_overflow(v23, 3, &t_182), 0)) tn_panic(217, 18991808829, 0, 0);
int64_t t_183 = (int64_t)t_182;
if (__builtin_expect((uint64_t)t_183 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808829, t_183, v4->len);
float t_184 = ((float *)v4->p)[t_183];
tn_ks = &sv0; tn_ksd = 0;
f__curve_cff(v3, t_175, v24, t_178, t_181, t_184, (0.0f));
} else {
int64_t t_185 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_185 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808829, t_185, v4->len);
float t_186 = ((float *)v4->p)[t_185];
int32_t t_187; if (__builtin_expect(__builtin_add_overflow(v23, 1, &t_187), 0)) tn_panic(217, 18991808829, 0, 0);
int64_t t_188 = (int64_t)t_187;
if (__builtin_expect((uint64_t)t_188 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808829, t_188, v4->len);
float t_189 = ((float *)v4->p)[t_188];
int32_t t_190; if (__builtin_expect(__builtin_add_overflow(v23, 2, &t_190), 0)) tn_panic(217, 18991808829, 0, 0);
int64_t t_191 = (int64_t)t_190;
if (__builtin_expect((uint64_t)t_191 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808829, t_191, v4->len);
float t_192 = ((float *)v4->p)[t_191];
int32_t t_193; if (__builtin_expect(__builtin_add_overflow(v23, 3, &t_193), 0)) tn_panic(217, 18991808829, 0, 0);
int64_t t_194 = (int64_t)t_193;
if (__builtin_expect((uint64_t)t_194 >= (uint64_t)v4->len, 0)) tn_panic(1, 18991808829, t_194, v4->len);
float t_195 = ((float *)v4->p)[t_194];
tn_ks = &sv0; tn_ksd = 0;
f__curve_cff(v3, v24, t_186, t_189, t_192, (0.0f), t_195);
}
v24 = (0.0f);
int32_t t_196; if (__builtin_expect(__builtin_add_overflow(v23, 4, &t_196), 0)) tn_panic(217, 18991808831, 0, 0);
v23 = t_196;
}
tn_release(m_171); tn_del_round(dr_172);
tn_side_exit(&sv3); tn_del_out(dr_172);
break;
}
case INT64_C(12):
{
int32_t t_197 = f_byte_cff(v0, v9);
v25 = t_197;
int32_t t_198; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_198), 0)) tn_panic(217, 18991808836, 0, 0);
v9 = t_198;
tn_ks = &sv0; tn_ksd = 0;
uint8_t t_199 = f__flex(v3, v4, v25);
if ((!t_199)) {
tn_arr * t_200 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808837);
tn_arr * t_201 = t_200;
tn_side_exit(&sv0);
tn_arr * t_202 = t_201;
tn_del_out(dr_11);
return t_202;
}
break;
}
default: {
tn_arr * t_203 = tn_arr_new_in(&sv0, 0, sizeof(S_outline_Step), 18991808839);
tn_arr * t_204 = t_203;
tn_side_exit(&sv0);
tn_arr * t_205 = t_204;
tn_del_out(dr_11);
return t_205;
break;
}
}
for (;;) {
int32_t t_206 = v4->len;
if (!(t_206 > 0)) break;
if (__builtin_expect(v4->len == 0, 0)) tn_panic(4, 18991808841, 0, 0);
float t_207 = ((float *)v4->p)[--v4->len];
}


}
tn_release(m_10); tn_del_round(dr_11);
tn_side_exit(&sv0); tn_del_out(dr_11);
tn_arr * t_208 = tn_arr_new(0, sizeof(S_outline_Step), 18991808843);
return t_208;
}
static inline uint8_t f__flex(S_cff__Pen * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
float v4;
float v5;
uint8_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
v3 = t_1;
uint8_t t_2 = (v2 == 34);
if (t_2) {
t_2 = (v3 >= 7);
}
if (t_2) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808850, t_3, v1->len);
float t_4 = ((float *)v1->p)[t_3];
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808850, t_5, v1->len);
float t_6 = ((float *)v1->p)[t_5];
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808850, t_7, v1->len);
float t_8 = ((float *)v1->p)[t_7];
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808850, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
tn_ks = ks; tn_ksd = 0;
f__curve_cff(v0, t_4, (0.0f), t_6, t_8, t_10, (0.0f));
int64_t t_11 = (int64_t)4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808851, t_11, v1->len);
float t_12 = ((float *)v1->p)[t_11];
int64_t t_13 = (int64_t)5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808851, t_13, v1->len);
float t_14 = ((float *)v1->p)[t_13];
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808851, t_15, v1->len);
float t_16 = ((float *)v1->p)[t_15];
int64_t t_17 = (int64_t)6;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808851, t_17, v1->len);
float t_18 = ((float *)v1->p)[t_17];
tn_ks = ks; tn_ksd = 0;
f__curve_cff(v0, t_12, (0.0f), t_14, (- t_16), t_18, (0.0f));
} else {
uint8_t t_19 = (v2 == 35);
if (t_19) {
t_19 = (v3 >= 13);
}
if (t_19) {
tn_ks = ks; tn_ksd = 0;
int32_t t_20 = f__curves_cff(v0, v1, 0, 12);
} else {
uint8_t t_21 = (v2 == 36);
if (t_21) {
t_21 = (v3 >= 9);
}
if (t_21) {
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808855, t_22, v1->len);
float t_23 = ((float *)v1->p)[t_22];
int64_t t_24 = (int64_t)1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808855, t_24, v1->len);
float t_25 = ((float *)v1->p)[t_24];
int64_t t_26 = (int64_t)2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808855, t_26, v1->len);
float t_27 = ((float *)v1->p)[t_26];
int64_t t_28 = (int64_t)3;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808855, t_28, v1->len);
float t_29 = ((float *)v1->p)[t_28];
int64_t t_30 = (int64_t)4;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808855, t_30, v1->len);
float t_31 = ((float *)v1->p)[t_30];
tn_ks = ks; tn_ksd = 0;
f__curve_cff(v0, t_23, t_25, t_27, t_29, t_31, (0.0f));
int64_t t_32 = (int64_t)5;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808856, t_32, v1->len);
float t_33 = ((float *)v1->p)[t_32];
int64_t t_34 = (int64_t)6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808856, t_34, v1->len);
float t_35 = ((float *)v1->p)[t_34];
int64_t t_36 = (int64_t)7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808856, t_36, v1->len);
float t_37 = ((float *)v1->p)[t_36];
int64_t t_38 = (int64_t)8;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808856, t_38, v1->len);
float t_39 = ((float *)v1->p)[t_38];
int64_t t_40 = (int64_t)1;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808856, t_40, v1->len);
float t_41 = ((float *)v1->p)[t_40];
int64_t t_42 = (int64_t)3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808856, t_42, v1->len);
float t_43 = ((float *)v1->p)[t_42];
int64_t t_44 = (int64_t)7;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808856, t_44, v1->len);
float t_45 = ((float *)v1->p)[t_44];
tn_ks = ks; tn_ksd = 0;
f__curve_cff(v0, t_33, (0.0f), t_35, t_37, t_39, (- ((t_41 + t_43) + t_45)));
} else {
uint8_t t_46 = (v2 == 37);
if (t_46) {
t_46 = (v3 >= 11);
}
if (t_46) {
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808858, t_47, v1->len);
float t_48 = ((float *)v1->p)[t_47];
int64_t t_49 = (int64_t)2;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808858, t_49, v1->len);
float t_50 = ((float *)v1->p)[t_49];
int64_t t_51 = (int64_t)4;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808858, t_51, v1->len);
float t_52 = ((float *)v1->p)[t_51];
int64_t t_53 = (int64_t)6;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808858, t_53, v1->len);
float t_54 = ((float *)v1->p)[t_53];
int64_t t_55 = (int64_t)8;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808858, t_55, v1->len);
float t_56 = ((float *)v1->p)[t_55];
v4 = ((((t_48 + t_50) + t_52) + t_54) + t_56);
int64_t t_57 = (int64_t)1;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808859, t_57, v1->len);
float t_58 = ((float *)v1->p)[t_57];
int64_t t_59 = (int64_t)3;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808859, t_59, v1->len);
float t_60 = ((float *)v1->p)[t_59];
int64_t t_61 = (int64_t)5;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808859, t_61, v1->len);
float t_62 = ((float *)v1->p)[t_61];
int64_t t_63 = (int64_t)7;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808859, t_63, v1->len);
float t_64 = ((float *)v1->p)[t_63];
int64_t t_65 = (int64_t)9;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808859, t_65, v1->len);
float t_66 = ((float *)v1->p)[t_65];
v5 = ((((t_58 + t_60) + t_62) + t_64) + t_66);
float t_67 = fabsf(v4);
float t_68 = fabsf(v5);
v6 = ((uint8_t)tn_lt_f32(t_68, t_67));
tn_ks = ks; tn_ksd = 0;
int32_t t_69 = f__curves_cff(v0, v1, 0, 6);
int64_t t_70 = (int64_t)6;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808862, t_70, v1->len);
float t_71 = ((float *)v1->p)[t_70];
int64_t t_72 = (int64_t)7;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808862, t_72, v1->len);
float t_73 = ((float *)v1->p)[t_72];
int64_t t_74 = (int64_t)8;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808862, t_74, v1->len);
float t_75 = ((float *)v1->p)[t_74];
int64_t t_76 = (int64_t)9;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808862, t_76, v1->len);
float t_77 = ((float *)v1->p)[t_76];
float t_78;
uint8_t t_79 = v6;
switch (t_79) {
case INT64_C(1):
{
int64_t t_80 = (int64_t)10;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808862, t_80, v1->len);
float t_81 = ((float *)v1->p)[t_80];
t_78 = t_81;
break;
}
default: {
t_78 = (- v4);
break;
}
}
float t_82;
uint8_t t_83 = v6;
switch (t_83) {
case INT64_C(1):
{
t_82 = (- v5);
break;
}
default: {
int64_t t_84 = (int64_t)10;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v1->len, 0)) tn_panic(1, 18991808862, t_84, v1->len);
float t_85 = ((float *)v1->p)[t_84];
t_82 = t_85;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__curve_cff(v0, t_71, t_73, t_75, t_77, t_78, t_82);
} else {
return 0;
}
}
}
}
return 1;
}
static tn_arr * f_fill_raster(tn_arr * v0, float v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
tn_arr * v6;
tn_arr * v7;
tn_arr * v8;
int32_t v9;
tn_arr * v10;
tn_arr * v11;
tn_arr * v12;
int32_t v13;
float v14;
int32_t v15;
int32_t v16;
int32_t v17;
float v18;
int32_t v19;
int32_t v20;
int32_t v21;
int32_t v22;
int32_t v23;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v4, v5, &t_1), 0)) tn_panic(217, 19008585748, 0, 0);
int32_t t_2 = 0 > t_1 ? 0 : t_1;
tn_arr * t_3 = tn_del_arr_fill(t_2, &(uint8_t){ 0 }, 1, 5151, 19008585748);
v6 = t_3;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v23 = 0; v23 < 1; v23++) { tn_release(m_4); tn_del_round(dr_5);
tn_arr * t_6 = f_flatten_outline(v0, ((0.35f) / v1));
tn_arr * t_7 = f__edges_raster(t_6, v1);
v7 = t_7;
tn_arr * t_8 = tn_arr_new(0, sizeof(S_raster__Active), 19008585750);
v8 = t_8;
v9 = 0;
tn_arr * t_9 = tn_del_arr_fill(v4, &(float){ (0.0f) }, 4, 5159, 19008585752);
v10 = t_9;
tn_arr * t_10 = tn_del_arr_fill(v4, &(float){ (0.0f) }, 4, 5159, 19008585753);
v11 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_11), 0)) tn_panic(217, 19008585754, 0, 0);
tn_arr * t_12 = tn_del_arr_fill(t_11, &(float){ (0.0f) }, 4, 5159, 19008585754);
v12 = t_12;
int32_t t_13 = v5;
{
for (v13 = 0; v13 < t_13; v13++) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v3, v13, &t_14), 0)) tn_panic(217, 19008585756, 0, 0);
v14 = ((float)t_14);
v15 = 0;
int32_t t_15 = v8->len;
int32_t t_16 = t_15;
int64_t l_17 = v8->len; void *d_17 = (void *)v8->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_16, l_17) && tn_counts_in(v15, INT64_C(1), 0, t_16), 1), 1, 1.0)) {
for (v16 = 0; v16 < t_16; v16++) {
int64_t t_18 = (int64_t)v16;
float t_19 = ((S_raster__Active *)d_17)[t_18].f5;
if (((uint8_t)tn_lt_f32(v14, t_19))) {
int64_t t_20 = (int64_t)v15;
S_raster__Active t_21 = ((S_raster__Active *)d_17)[(int64_t)v16];
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_17, 0)) tn_panic(1, 19008585760, t_20, l_17);
((S_raster__Active *)d_17)[t_20] = t_21;
v15 = (v15 + 1);
}
}
} else {
for (v16 = 0; v16 < t_16; v16++) {
int64_t t_22 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_17, 0)) tn_panic(1, 19008585759, t_22, l_17);
float t_23 = ((S_raster__Active *)d_17)[t_22].f5;
if (((uint8_t)tn_lt_f32(v14, t_23))) {
int64_t t_24 = (int64_t)v15;
int64_t t_25 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_17, 0)) tn_panic(1, 19008585760, t_25, l_17);
S_raster__Active t_26 = ((S_raster__Active *)d_17)[t_25];
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_17, 0)) tn_panic(1, 19008585760, t_24, l_17);
((S_raster__Active *)d_17)[t_24] = t_26;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_27), 0)) tn_panic(217, 19008585761, 0, 0);
v15 = t_27;
}
}

}

for (;;) {
int32_t t_28 = v8->len;
if (!(t_28 > v15)) break;
if (__builtin_expect(v8->len == 0, 0)) tn_panic(4, 19008585764, 0, 0);
S_raster__Active t_29 = ((S_raster__Active *)v8->p)[--v8->len];
}


for (;;) {
int32_t t_30 = v7->len;
uint8_t t_31 = (v9 < t_30);
if (t_31) {
int64_t t_32 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v7->len, 0)) tn_panic(1, 19008585765, t_32, v7->len);
float t_33 = ((S_raster__Edge *)v7->p)[t_32].f1;
t_31 = (t_33 <= (v14 + (1.0f)));
}
if (!t_31) break;
int64_t t_34 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v7->len, 0)) tn_panic(1, 19008585766, t_34, v7->len);
S_raster__Edge t_35 = ((S_raster__Edge *)v7->p)[t_34];
S_raster__Active t_36 = f__start_raster(t_35, v2, v14, (v13 == 0));
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, sizeof(S_raster__Active));
((S_raster__Active *)v8->p)[v8->len++] = t_36;
v9 = (v9 + 1);
}


int32_t t_37 = v8->len;
int32_t t_38 = t_37;
int64_t l_39 = v8->len; void *d_39 = (void *)v8->p;
{
for (v17 = 0; v17 < t_38; v17++) {
int32_t t_40 = v8->len;
int64_t t_41 = (((int64_t)t_40 - (int64_t)1) - (int64_t)v17);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_39, 0)) tn_panic(1, 19008585769, t_41, l_39);
S_raster__Active t_42 = ((S_raster__Active *)d_39)[t_41];
f__edge_raster(v10, v12, t_42, v14);
}

}

v18 = (0.0f);
int32_t t_43; if (__builtin_expect(__builtin_mul_overflow(v13, v4, &t_43), 0)) tn_panic(217, 19008585771, 0, 0);
v19 = t_43;
int32_t t_44 = v4;
int64_t l_45 = v12->len; void *d_45 = (void *)v12->p;
int64_t l_46 = v11->len; void *d_46 = (void *)v11->p;
int64_t l_47 = v10->len; void *d_47 = (void *)v10->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_44, l_45) && tn_fits(INT64_C(0), 0, t_44, l_46) && tn_fits(INT64_C(0), 0, t_44, l_47), 1), 1, 1.0)) {
for (v20 = 0; v20 < t_44; v20++) {
float t_48 = ((float *)d_45)[(int64_t)v20];
v18 = (v18 + t_48);
int64_t t_49 = (int64_t)v20;
float t_50 = ((float *)d_47)[(int64_t)v20];
float t_51 = (t_50 + v18);
float t_52 = fabsf(t_51);
((float *)d_46)[t_49] = t_52;
int64_t t_53 = (int64_t)v20;
((float *)d_47)[t_53] = (0.0f);
int64_t t_54 = (int64_t)v20;
((float *)d_45)[t_54] = (0.0f);
}
} else {
for (v20 = 0; v20 < t_44; v20++) {
int64_t t_55 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_45, 0)) tn_panic(1, 19008585773, t_55, l_45);
float t_56 = ((float *)d_45)[t_55];
v18 = (v18 + t_56);
int64_t t_57 = (int64_t)v20;
int64_t t_58 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_47, 0)) tn_panic(1, 19008585774, t_58, l_47);
float t_59 = ((float *)d_47)[t_58];
float t_60 = (t_59 + v18);
float t_61 = fabsf(t_60);
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_46, 0)) tn_panic(1, 19008585774, t_57, l_46);
((float *)d_46)[t_57] = t_61;
int64_t t_62 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_47, 0)) tn_panic(1, 19008585775, t_62, l_47);
((float *)d_47)[t_62] = (0.0f);
int64_t t_63 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_45, 0)) tn_panic(1, 19008585776, t_63, l_45);
((float *)d_45)[t_63] = (0.0f);
}

}

int32_t t_64 = v4;
int64_t l_65 = v6->len; void *d_65 = (void *)v6->p;
int64_t l_66 = v11->len; void *d_66 = (void *)v11->p;
int64_t t_67 = v19;
int64_t t_68 = INT64_C(0) + t_67;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_68, 0, t_64) && tn_fits(t_68, 0, t_64, l_65) && tn_fits(INT64_C(0), 0, t_64, l_66), 1), 1, 1.0)) {
for (v21 = 0; v21 < t_64; v21++) {
int64_t t_69 = ((int64_t)v19 + (int64_t)v21);
float t_70 = ((float *)d_66)[(int64_t)v21];
int32_t t_71 = tn_f2i32(((t_70 * (255.0f)) + (0.5f)));
int32_t t_72 = 255 < t_71 ? 255 : t_71;
int32_t t_73 = 0 > t_72 ? 0 : t_72;
((tn_u8 *)d_65)[t_69] = t_73;
}
} else {
for (v21 = 0; v21 < t_64; v21++) {
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(v19, v21, &t_74), 0)) tn_panic(217, 19008585778, 0, 0);
int64_t t_75 = (int64_t)t_74;
int64_t t_76 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_66, 0)) tn_panic(1, 19008585778, t_76, l_66);
float t_77 = ((float *)d_66)[t_76];
int32_t t_78 = tn_f2i32(((t_77 * (255.0f)) + (0.5f)));
int32_t t_79 = 255 < t_78 ? 255 : t_78;
int32_t t_80 = 0 > t_79 ? 0 : t_79;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_65, 0)) tn_panic(1, 19008585778, t_75, l_65);
((tn_u8 *)d_65)[t_75] = t_80;
}

}

int64_t t_81 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v12->len, 0)) tn_panic(1, 19008585779, t_81, v12->len);
((float *)v12->p)[t_81] = (0.0f);
int32_t t_82 = v8->len;
int32_t t_83 = t_82;
int64_t l_84 = v8->len; void *d_84 = (void *)v8->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_83, l_84), 1), 1, 1.0)) {
for (v22 = 0; v22 < t_83; v22++) {
int64_t t_85 = (int64_t)v22;
float t_86 = ((S_raster__Active *)d_84)[t_85].f0;
int64_t t_87 = (int64_t)v22;
float t_88 = ((S_raster__Active *)d_84)[t_87].f1;
((S_raster__Active *)d_84)[t_85].f0 = (t_86 + t_88);
}
} else {
for (v22 = 0; v22 < t_83; v22++) {
int64_t t_89 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_84, 0)) tn_panic(1, 19008585780, t_89, l_84);
float t_90 = ((S_raster__Active *)d_84)[t_89].f0;
int64_t t_91 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)l_84, 0)) tn_panic(1, 19008585780, t_91, l_84);
float t_92 = ((S_raster__Active *)d_84)[t_91].f1;
((S_raster__Active *)d_84)[t_89].f0 = (t_90 + t_92);
}

}

}

}

}
tn_release(m_4); tn_del_round(dr_5);
}
 tn_del_out(dr_5);
return v6;
}
static tn_arr * f__edges_raster(tn_arr * v0, float v1) {
tn_arr * v2;
tn_arr * v3;
S_outline_Point v4;
int32_t v5;
S_outline_Point v6;
uint8_t v7;
S_outline_Point v8;
S_outline_Point v9;
float v10;
float v11;
S_raster__Edge v12;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_raster__Edge), 19008585786);
v2 = t_1;
tn_arr * t_2 = v0;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) {
v3 = ((tn_arr * *)t_2->p)[it_2];
int32_t t_3 = v3->len;
if ((t_3 == 0)) {
continue;
}
int32_t t_4 = v3->len;
int64_t t_5 = ((int64_t)t_4 - (int64_t)1);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 19008585789, t_5, v3->len);
S_outline_Point t_6 = ((S_outline_Point *)v3->p)[t_5];
v4 = t_6;
int32_t t_7 = v3->len;
int32_t t_8 = t_7;
{
for (v5 = 0; v5 < t_8; v5++) {
v6 = v4;
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v3->len, 0)) tn_panic(1, 19008585792, t_9, v3->len);
S_outline_Point t_10 = ((S_outline_Point *)v3->p)[t_9];
v4 = t_10;
float t_11 = v4.f1;
float t_12 = v6.f1;
if ((t_11 == t_12)) {
continue;
}
float t_13 = v6.f1;
float t_14 = v4.f1;
v7 = ((uint8_t)tn_lt_f32(t_14, t_13));
S_outline_Point t_15;
uint8_t t_16 = v7;
switch (t_16) {
case INT64_C(1):
{
t_15 = v6;
break;
}
default: {
t_15 = v4;
break;
}
}
v8 = t_15;
S_outline_Point t_17;
uint8_t t_18 = v7;
switch (t_18) {
case INT64_C(1):
{
t_17 = v4;
break;
}
default: {
t_17 = v6;
break;
}
}
v9 = t_17;
float t_19 = v8.f1;
v10 = (t_19 * (- v1));
float t_20 = v9.f1;
v11 = (t_20 * (- v1));
if ((v10 != v11)) {
float t_21 = v8.f0;
float t_22 = v9.f0;
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, sizeof(S_raster__Edge));
((S_raster__Edge *)v2->p)[v2->len++] = ((S_raster__Edge){ .f0 = (t_21 * v1), .f1 = v10, .f2 = (t_22 * v1), .f3 = v11, .f4 = v7 });
}
}

}

}


tn_arr *x_23 = v2;
int64_t n_23 = x_23->len;
S_raster__Edge *p_23 = x_23->p;
tn_arr *t_23 = tn_arr_new(n_23, 4, 19008585802);
float *o_23 = t_23->p;
struct c_mesh_reduce_1088 c_mesh_reduce_1088 = { p_23, o_23 };
if (tn_par(w_mesh_reduce_968, &c_mesh_reduce_1088, sizeof c_mesh_reduce_1088, n_23, 6, 0)) {
} else {
for (int64_t i_23 = 0; i_23 < n_23; i_23++) {
v12 = p_23[i_23];
float t_24 = v12.f1;
o_23[i_23] = t_24;
}
}
tn_sort_keys(x_23, sizeof(S_raster__Edge), t_23, 8);
return v2;
}
static inline S_raster__Active f__start_raster(S_raster__Edge v0, int32_t v1, float v2, uint8_t v3) {
float v4;
float t_1 = v0.f2;
float t_2 = v0.f0;
float t_3 = v0.f3;
float t_4 = v0.f1;
v4 = ((t_1 - t_2) / (t_3 - t_4));
float t_5 = v0.f0;
float t_6 = v0.f1;
float t_7;
uint8_t t_8 = (v4 != (0.0f));
switch (t_8) {
case INT64_C(1):
{
t_7 = ((1.0f) / v4);
break;
}
default: {
t_7 = (0.0f);
break;
}
}
float t_9;
uint8_t t_10 = v0.f4;
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = (1.0f);
break;
}
default: {
t_9 = (-1.0f);
break;
}
}
float t_12 = v0.f1;
float t_13;
uint8_t t_14 = v3;
switch (t_14) {
case INT64_C(1):
{
float t_15 = v0.f3;
float t_16 = tn_max_f32(t_15, v2);
t_13 = t_16;
break;
}
default: {
float t_17 = v0.f3;
t_13 = t_17;
break;
}
}
S_raster__Active t_18 = (S_raster__Active){ .f0 = ((t_5 + (v4 * (v2 - t_6))) - ((float)v1)), .f1 = v4, .f2 = t_7, .f3 = t_9, .f4 = t_12, .f5 = t_13 };
return t_18;
}
static inline void f__piece_raster(tn_arr * v0, int32_t v1, S_raster__Active v2, float v3, float v4, float v5, float v6) {
float v7;
float v8;
float v9;
float v10;
float v11;
float v12;
uint8_t t_1 = (v4 == v6);
if (!t_1) {
float t_2 = v2.f5;
t_1 = ((uint8_t)tn_lt_f32(t_2, v4));
}
uint8_t t_3 = t_1;
if (!t_3) {
float t_4 = v2.f4;
t_3 = ((uint8_t)tn_lt_f32(v6, t_4));
}
if (t_3) {
return;
}
v7 = v3;
v8 = v4;
v9 = v5;
v10 = v6;
float t_5 = v2.f4;
if (((uint8_t)tn_lt_f32(v8, t_5))) {
float t_6 = v2.f4;
v7 = (v7 + (((v9 - v7) * (t_6 - v8)) / (v10 - v8)));
float t_7 = v2.f4;
v8 = t_7;
}
float t_8 = v2.f5;
if (((uint8_t)tn_lt_f32(t_8, v10))) {
float t_9 = v2.f5;
v9 = (v9 + (((v9 - v7) * (t_9 - v10)) / (v10 - v8)));
float t_10 = v2.f5;
v10 = t_10;
}
v11 = ((float)v1);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_11), 0)) tn_panic(217, 19008585827, 0, 0);
v12 = ((float)t_11);
uint8_t t_12 = (v7 <= v11);
if (t_12) {
t_12 = (v9 <= v11);
}
if (t_12) {
int64_t t_13 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 19008585828, t_13, v0->len);
float t_14 = ((float *)v0->p)[t_13];
float t_15 = v2.f3;
((float *)v0->p)[t_13] = (t_14 + (t_15 * (v10 - v8)));
} else {
uint8_t t_16 = ((uint8_t)tn_lt_f32(v7, v12));
if (!t_16) {
t_16 = ((uint8_t)tn_lt_f32(v9, v12));
}
if (t_16) {
int64_t t_17 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 19008585828, t_17, v0->len);
float t_18 = ((float *)v0->p)[t_17];
float t_19 = v2.f3;
((float *)v0->p)[t_17] = (t_18 + ((t_19 * (v10 - v8)) * ((1.0f) - (((v7 - v11) + (v9 - v11)) / (2.0f)))));
}
}
}
static void f__edge_raster(tn_arr * v0, tn_arr * v1, S_raster__Active v2, float v3) {
float v4;
float v5;
float v6;
float v7;
float v8;
float v9;
float v10;
int32_t v11;
float v12;
float v13;
int32_t t_1 = v0->len;
v4 = ((float)t_1);
v5 = (v3 + (1.0f));
float t_2 = v2.f1;
if ((t_2 == (0.0f))) {
float t_3 = v2.f0;
uint8_t t_4 = (t_3 >= (0.0f));
if (t_4) {
float t_5 = v2.f0;
t_4 = ((uint8_t)tn_lt_f32(t_5, v4));
}
if (t_4) {
float t_6 = v2.f0;
int32_t t_7 = tn_f2i32(t_6);
float t_8 = v2.f0;
float t_9 = v2.f0;
f__piece_raster(v0, t_7, v2, t_8, v3, t_9, v5);
float t_10 = v2.f0;
int32_t t_11 = tn_f2i32(t_10);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 19008585837, 0, 0);
float t_13 = v2.f0;
float t_14 = v2.f0;
f__piece_raster(v1, t_12, v2, t_13, v3, t_14, v5);
} else {
float t_15 = v2.f0;
if (((uint8_t)tn_lt_f32(t_15, (0.0f)))) {
float t_16 = v2.f0;
float t_17 = v2.f0;
f__piece_raster(v1, 0, v2, t_16, v3, t_17, v5);
}
}
return;
}
float t_18 = v2.f0;
float t_19 = v2.f1;
v6 = (t_18 + t_19);
float t_20;
float t_21 = v2.f4;
uint8_t t_22 = ((uint8_t)tn_lt_f32(v3, t_21));
switch (t_22) {
case INT64_C(1):
{
float t_23 = v2.f0;
float t_24 = v2.f1;
float t_25 = v2.f4;
t_20 = (t_23 + (t_24 * (t_25 - v3)));
break;
}
default: {
float t_26 = v2.f0;
t_20 = t_26;
break;
}
}
v7 = t_20;
float t_27;
float t_28 = v2.f5;
uint8_t t_29 = ((uint8_t)tn_lt_f32(t_28, v5));
switch (t_29) {
case INT64_C(1):
{
float t_30 = v2.f0;
float t_31 = v2.f1;
float t_32 = v2.f5;
t_27 = (t_30 + (t_31 * (t_32 - v3)));
break;
}
default: {
t_27 = v6;
break;
}
}
v8 = t_27;
uint8_t t_33 = ((uint8_t)tn_lt_f32(v7, (0.0f)));
if (!t_33) {
t_33 = ((uint8_t)tn_lt_f32(v8, (0.0f)));
}
uint8_t t_34 = t_33;
if (!t_34) {
t_34 = (v7 >= v4);
}
uint8_t t_35 = t_34;
if (!t_35) {
t_35 = (v8 >= v4);
}
if (t_35) {
f__wide_raster(v0, v2, v3, v6);
return;
}
float t_36 = v2.f4;
float t_37 = tn_max_f32(t_36, v3);
v9 = t_37;
float t_38 = v2.f5;
float t_39 = tn_min_f32(t_38, v5);
v10 = t_39;
int32_t t_40 = tn_f2i32(v7);
int32_t t_41 = tn_f2i32(v8);
if ((t_40 == t_41)) {
int32_t t_42 = tn_f2i32(v7);
v11 = t_42;
v12 = (((float)v11) + (1.0f));
float t_43 = v2.f3;
v13 = ((v10 - v9) * t_43);
int64_t t_44 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v0->len, 0)) tn_panic(1, 19008585854, t_44, v0->len);
float t_45 = ((float *)v0->p)[t_44];
((float *)v0->p)[t_44] = (t_45 + ((((v12 - v7) + (v12 - v8)) / (2.0f)) * v13));
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_46), 0)) tn_panic(217, 19008585855, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v1->len, 0)) tn_panic(1, 19008585855, t_47, v1->len);
float t_48 = ((float *)v1->p)[t_47];
((float *)v1->p)[t_47] = (t_48 + v13);
} else {
if (((uint8_t)tn_lt_f32(v8, v7))) {
float t_49 = v2.f3;
float t_50 = v2.f2;
f__slant(v0, v1, t_49, v6, v8, v7, (- t_50), v3, (v5 - (v10 - v3)), (v5 - (v9 - v3)));
} else {
float t_51 = v2.f3;
float t_52 = v2.f0;
float t_53 = v2.f2;
f__slant(v0, v1, t_51, t_52, v7, v8, t_53, v3, v9, v10);
}
}
}
static void f__slant(tn_arr * v0, tn_arr * v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8, float v9) {
int32_t v10;
int32_t v11;
float v12;
float v13;
float v14;
float v15;
float v16;
float v17;
float v18;
int32_t v19;
float v20;
int32_t t_1 = tn_f2i32(v4);
v10 = t_1;
int32_t t_2 = tn_f2i32(v5);
v11 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_3), 0)) tn_panic(217, 19008585865, 0, 0);
v12 = ((float)t_3);
v13 = (v7 + (1.0f));
float t_4 = tn_min_f32((v7 + (v6 * (v12 - v3))), v13);
v14 = t_4;
v15 = (v7 + (v6 * (((float)v11) - v3)));
v16 = v6;
v17 = (v2 * (v14 - v8));
int64_t t_5 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 19008585871, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
((float *)v0->p)[t_5] = (t_6 + ((v17 * (v12 - v4)) / (2.0f)));
if (((uint8_t)tn_lt_f32(v13, v15))) {
v15 = v13;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v11, v10, &t_7), 0)) tn_panic(217, 19008585874, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 19008585874, 0, 0);
v16 = ((v15 - v14) / ((float)t_8));
}
v18 = (v2 * v16);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_9), 0)) tn_panic(217, 19008585877, 0, 0);
int32_t t_10 = v11;
int64_t l_11 = v0->len; void *d_11 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_9, t_10, l_11), 1), 1, 1.0)) {
for (v19 = t_9; v19 < t_10; v19++) {
int64_t t_12 = (int64_t)v19;
float t_13 = ((float *)d_11)[t_12];
((float *)d_11)[t_12] = (t_13 + (v17 + (v18 / (2.0f))));
v17 = (v17 + v18);
}
} else {
for (v19 = t_9; v19 < t_10; v19++) {
int64_t t_14 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_11, 0)) tn_panic(1, 19008585878, t_14, l_11);
float t_15 = ((float *)d_11)[t_14];
((float *)d_11)[t_14] = (t_15 + (v17 + (v18 / (2.0f))));
v17 = (v17 + v18);
}

}

v20 = (((float)v11) + (1.0f));
int64_t t_16 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 19008585882, t_16, v0->len);
float t_17 = ((float *)v0->p)[t_16];
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 19008585882, t_16, v0->len);
((float *)v0->p)[t_16] = (t_17 + (v17 + (v2 * ((((v20 - ((float)v11)) + (v20 - v5)) / (2.0f)) * (v9 - v15)))));
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_18), 0)) tn_panic(217, 19008585883, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 19008585883, t_19, v1->len);
float t_20 = ((float *)v1->p)[t_19];
((float *)v1->p)[t_19] = (t_20 + (v2 * (v9 - v8)));
}
static void f__wide_raster(tn_arr * v0, S_raster__Active v1, float v2, float v3) {
float v4;
float v5;
int32_t v6;
float v7;
float v8;
float v9;
float v10;
v4 = (v2 + (1.0f));
float t_1 = v1.f0;
v5 = t_1;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
{
for (v6 = 0; v6 < t_3; v6++) {
v7 = ((float)v6);
v8 = ((float)(v6 + 1));
float t_4 = v1.f1;
v9 = (((v7 - v5) / t_4) + v2);
float t_5 = v1.f1;
v10 = (((v8 - v5) / t_5) + v2);
uint8_t t_6 = ((uint8_t)tn_lt_f32(v5, v7));
if (t_6) {
t_6 = ((uint8_t)tn_lt_f32(v8, v3));
}
if (t_6) {
f__piece_raster(v0, v6, v1, v5, v2, v7, v9);
f__piece_raster(v0, v6, v1, v7, v9, v8, v10);
f__piece_raster(v0, v6, v1, v8, v10, v3, v4);
} else {
uint8_t t_7 = ((uint8_t)tn_lt_f32(v3, v7));
if (t_7) {
t_7 = ((uint8_t)tn_lt_f32(v8, v5));
}
if (t_7) {
f__piece_raster(v0, v6, v1, v5, v2, v8, v10);
f__piece_raster(v0, v6, v1, v8, v10, v7, v9);
f__piece_raster(v0, v6, v1, v7, v9, v3, v4);
} else {
uint8_t t_8 = ((uint8_t)tn_lt_f32(v5, v7));
if (t_8) {
t_8 = ((uint8_t)tn_lt_f32(v7, v3));
}
uint8_t t_9 = t_8;
if (!t_9) {
uint8_t t_10 = ((uint8_t)tn_lt_f32(v3, v7));
if (t_10) {
t_10 = ((uint8_t)tn_lt_f32(v7, v5));
}
t_9 = t_10;
}
if (t_9) {
f__piece_raster(v0, v6, v1, v5, v2, v7, v9);
f__piece_raster(v0, v6, v1, v7, v9, v3, v4);
} else {
uint8_t t_11 = ((uint8_t)tn_lt_f32(v5, v8));
if (t_11) {
t_11 = ((uint8_t)tn_lt_f32(v8, v3));
}
uint8_t t_12 = t_11;
if (!t_12) {
uint8_t t_13 = ((uint8_t)tn_lt_f32(v3, v8));
if (t_13) {
t_13 = ((uint8_t)tn_lt_f32(v8, v5));
}
t_12 = t_13;
}
if (t_12) {
f__piece_raster(v0, v6, v1, v5, v2, v8, v10);
f__piece_raster(v0, v6, v1, v8, v10, v3, v4);
} else {
f__piece_raster(v0, v6, v1, v5, v2, v3, v4);
}
}
}
}
}

}

}
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
static inline void * f__of_gpu_list(void * v0) { return x_nemi_gpu_list(v0); }
static inline int64_t f__get_gpu_list(void * v0, int32_t v1) { return x_nemi_gpu_get(v0, v1); }
static inline void f__set_gpu_list(void * v0, int32_t v1, int64_t v2) { x_nemi_gpu_set(v0, v1, v2); }
static inline void f__fill_floats(int64_t v0, tn_arr * v1, int64_t v2) { x_nemi_gpu_fill(v0, v1->p, v2); }
static inline uint8_t f__open_gpu_list(void * v0, int64_t v1, int32_t v2) {
uint8_t t_1 = (v1 < INT64_C(256));
if (t_1) {
int64_t t_2 = f__get_gpu_list(v0, 7);
t_1 = (((t_2 >> (v2 & 63)) & INT64_C(1)) != INT64_C(0));
}
return t_1;
}
static void f__write_gpu_list(void * v0, int64_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5) {
int32_t v6;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 20468203556, v1, 4);
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)v1), &t_1), 0)) tn_panic(217, 20468203556, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(8, t_1, &t_2), 0)) tn_panic(217, 20468203556, 0, 0);
v6 = t_2;
f__set_gpu_list(v0, v6, (((int64_t)((int64_t)v2)) | ((int64_t)((uint64_t)v3 << (32 & 63)))));
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_3), 0)) tn_panic(217, 20468203558, 0, 0);
f__set_gpu_list(v0, t_3, v4);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_4), 0)) tn_panic(217, 20468203559, 0, 0);
f__set_gpu_list(v0, t_4, v5);
f__set_gpu_list(v0, 0, (v1 + INT64_C(1)));
}
static inline uint8_t f_set_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4) {
void * v5;
int64_t v6;
void * t_1 = f__of_gpu_list(v0);
v5 = t_1;
int64_t t_2 = f__get_gpu_list(v5, 0);
v6 = t_2;
uint8_t t_3 = f__open_gpu_list(v5, v6, v1);
if ((!t_3)) {
return 0;
}
f__write_gpu_list(v5, v6, v1, v2, v3, v4);
return 1;
}
static inline uint8_t f_act_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4) {
void * v5;
int64_t v6;
void * t_1 = f__of_gpu_list(v0);
v5 = t_1;
int64_t t_2 = f__get_gpu_list(v5, 0);
v6 = t_2;
uint8_t t_3 = f__open_gpu_list(v5, v6, v1);
if ((!t_3)) {
return 0;
}
f__write_gpu_list(v5, v6, v1, v2, v3, v4);
int64_t t_4 = f__get_gpu_list(v5, 2);
f__set_gpu_list(v5, 3, ((t_4 + v6) + INT64_C(1)));
return 1;
}
static inline uint8_t f_texture_gpu_list(void * v0, int32_t v1, int32_t v2) {
void * v3;
int64_t v4;
int64_t v5;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
t_1 = (v1 >= 64);
}
if (t_1) {
return 0;
}
void * t_2 = f__of_gpu_list(v0);
v3 = t_2;
int64_t t_3 = f__get_gpu_list(v3, (776 + v1));
v4 = t_3;
int64_t t_4 = f__get_gpu_list(v3, 3);
if ((v4 > t_4)) {
int64_t t_5 = f__get_gpu_list(v3, 2);
int64_t t_6 = ((v4 - INT64_C(1)) - t_5);
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 20468203587, t_6, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_6), &t_7), 0)) tn_panic(217, 20468203587, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(8, t_7, &t_8), 0)) tn_panic(217, 20468203587, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 20468203587, 0, 0);
f__set_gpu_list(v3, t_9, (((int64_t)((int64_t)v2)) & INT64_C(4294967295)));
return 1;
}
int64_t t_10 = f__get_gpu_list(v3, 0);
v5 = t_10;
uint8_t t_11 = f__open_gpu_list(v3, v5, 1);
if ((!t_11)) {
return 0;
}
f__write_gpu_list(v3, v5, 1, ((int64_t)v1), (((int64_t)((int64_t)v2)) & INT64_C(4294967295)), INT64_C(0));
int64_t t_12 = f__get_gpu_list(v3, 2);
f__set_gpu_list(v3, (776 + v1), ((t_12 + v5) + INT64_C(1)));
return 1;
}
static inline uint8_t f_floats_gpu_list(void * v0, int32_t v1, tn_arr * v2) {
int64_t v3;
int64_t v4;
int32_t t_1 = v2->len;
v3 = (INT64_C(4) * ((int64_t)((int64_t)t_1)));
void * t_2 = f__of_gpu_list(v0);
int64_t t_3 = f__uniforms_gpu_list(t_2, v1, v3);
v4 = t_3;
if ((v4 == INT64_C(0))) {
return 0;
}
f__fill_floats(v4, v2, v3);
return 1;
}
static inline int64_t f__uniforms_gpu_list(void * v0, int32_t v1, int64_t v2) {
int64_t v3;
int64_t v4;
int32_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
uint8_t t_1 = (v2 == INT64_C(0));
if (!t_1) {
t_1 = (v2 > INT64_C(4096));
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v1 < 0);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v1 >= 64);
}
if (t_3) {
return INT64_C(0);
}
v3 = ((v2 + INT64_C(7)) & INT64_C(-8));
int64_t t_4 = f__get_gpu_list(v0, ((776 + 64) + v1));
v4 = t_4;
int64_t t_5 = f__get_gpu_list(v0, 3);
if ((v4 > t_5)) {
int64_t t_6 = f__get_gpu_list(v0, 2);
int64_t t_7 = ((v4 - INT64_C(1)) - t_6);
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 20468203619, t_7, 4);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_7), &t_8), 0)) tn_panic(217, 20468203619, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(8, t_8, &t_9), 0)) tn_panic(217, 20468203619, 0, 0);
v5 = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_10), 0)) tn_panic(217, 20468203620, 0, 0);
int64_t t_11 = f__get_gpu_list(v0, t_10);
if ((((t_11 + INT64_C(7)) & INT64_C(-8)) == v3)) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_12), 0)) tn_panic(217, 20468203621, 0, 0);
f__set_gpu_list(v0, t_12, v2);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_13), 0)) tn_panic(217, 20468203622, 0, 0);
int64_t t_14 = f__get_gpu_list(v0, t_13);
return t_14;
}
}
int64_t t_15 = f__get_gpu_list(v0, 0);
v6 = t_15;
int64_t t_16 = f__get_gpu_list(v0, 1);
v7 = t_16;
uint8_t t_17 = f__open_gpu_list(v0, v6, 2);
uint8_t t_18 = (!t_17);
if (!t_18) {
int64_t t_19 = f__get_gpu_list(v0, 6);
t_18 = ((v7 + v3) > t_19);
}
if (t_18) {
return INT64_C(0);
}
int64_t t_20 = f__get_gpu_list(v0, 5);
v8 = (t_20 + v7);
f__write_gpu_list(v0, v6, 2, ((int64_t)v1), v8, v2);
f__set_gpu_list(v0, 1, (v7 + v3));
int64_t t_21 = f__get_gpu_list(v0, 2);
f__set_gpu_list(v0, ((776 + 64) + v1), ((t_21 + v6) + INT64_C(1)));
return v8;
}
static inline S_ui_font_Fonts * f_fonts_ui_font(void * v0) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 21323841573);
tn_arr * t_2 = tn_arr_new(0, 8, 21323841573);
tn_arr * t_3 = tn_arr_new(0, 8, 21323841573);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 21323841573);
tn_arr * t_2 = tn_arr_new(0, 4, 21323841573);
tn_arr * t_3 = tn_arr_new(0, 4, 21323841573);
#endif
S_ui_font_Fonts * t_4 = tn_alloc(sizeof(S_ui_font_Fonts));
t_4->f0 = t_1;
t_4->f1 = t_2;
t_4->f2 = t_3;
t_4->f3 = v0;
return t_4;
}
static inline S_ui_font_Sheet * f__sheet_ui_font(int32_t v0, int32_t v1) {
tn_arr * v2;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v0, v1, &t_1), 0)) tn_panic(217, 21323841595, 0, 0);
tn_arr * t_2 = tn_del_arr_fill(t_1, &(uint8_t){ 0 }, 1, 5151, 21323841595);
v2 = t_2;
tn_arr * t_3 = tn_arr_new(0, sizeof(S_ui_font_UiGlyph), 21323841596);
tn_map * t_4 = tn_map_new(0);
tn_arr * t_5 = tn_del_arr_fill(1280, &(int32_t){ (-1) }, 4, 5156, 21323841596);
S_ui_font_Sheet * t_6 = tn_alloc(sizeof(S_ui_font_Sheet));
t_6->f0 = t_3;
t_6->f1 = t_4;
t_6->f2 = t_5;
t_6->f3 = v0;
t_6->f4 = v1;
t_6->f5 = 1;
t_6->f6 = 1;
t_6->f7 = 0;
t_6->f8 = v2;
t_6->f9 = 1;
t_6->f10 = 0;
t_6->f11 = 0;
t_6->f12 = 0;
t_6->f13 = (-1);
return t_6;
}
static inline int32_t f__room_ui_font(S_ui_font_Sheet * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f5;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, v1, &t_2), 0)) tn_panic(217, 21323841613, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 21323841613, 0, 0);
int32_t t_4 = v0->f3;
if ((t_3 > t_4)) {
v0->f5 = 1;
int32_t t_5 = v0->f6;
int32_t t_6 = v0->f7;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 21323841615, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_5, t_7, &t_8), 0)) tn_panic(217, 21323841615, 0, 0);
v0->f6 = t_8;
v0->f7 = 0;
}
tn_side sv0; tn_side_enter(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
for (;;) { tn_release(m_9); tn_del_round(dr_10);
int32_t t_11 = v0->f6;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, v2, &t_12), 0)) tn_panic(217, 21323841618, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 21323841618, 0, 0);
int32_t t_14 = v0->f4;
uint8_t t_15 = (t_13 > t_14);
if (t_15) {
int32_t t_16 = v0->f4;
t_15 = (t_16 < 4096);
}
if (!t_15) break;
int32_t t_17 = v0->f4;
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(t_17, 2, &t_18), 0)) tn_panic(217, 21323841619, 0, 0);
v0->f4 = t_18;
int32_t t_19 = v0->f3;
int32_t t_20 = v0->f4;
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(t_19, t_20, &t_21), 0)) tn_panic(217, 21323841620, 0, 0);
tn_arr * t_22 = tn_del_arr_fill(t_21, &(uint8_t){ 0 }, 1, 5151, 21323841620);
static const int32_t D_23[] = { 0, 2, 1, 0, 5151 };
tn_arr * t_24 = tn_keep_made(t_22, (ks ? ks : &sv0), D_23);
v3 = t_24;
tn_arr * t_25 = v0->f8;
int32_t t_26 = t_25->len;
int32_t t_27 = t_26;
int64_t l_28 = v3->len; void *d_28 = (void *)v3->p;
tn_arr *r_29 = v0->f8; int64_t l_29 = r_29 ? r_29->len : 0; void *d_29 = r_29 ? r_29->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_27, l_28) && tn_fits(INT64_C(0), 0, t_27, l_29), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_27; v4++) {
int64_t t_30 = (int64_t)v4;
int32_t t_31 = ((tn_u8 *)d_29)[(int64_t)v4];
((tn_u8 *)d_28)[t_30] = t_31;
}
} else {
for (v4 = 0; v4 < t_27; v4++) {
int64_t t_32 = (int64_t)v4;
tn_arr * t_33 = v0->f8;
int64_t t_34 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 21323841621, t_34, t_33->len);
int32_t t_35 = ((tn_u8 *)t_33->p)[t_34];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_28, 0)) tn_panic(1, 21323841621, t_32, l_28);
((tn_u8 *)d_28)[t_32] = t_35;
}

}

v0->f8 = v3;
}
tn_release(m_9); tn_del_round(dr_10);
tn_side_exit(&sv0); tn_del_out(dr_10);
int32_t t_36;
int32_t t_37 = v0->f6;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_37, v2, &t_38), 0)) tn_panic(217, 21323841624, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 21323841624, 0, 0);
int32_t t_40 = v0->f4;
uint8_t t_41 = (t_39 <= t_40);
if (t_41) {
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_42), 0)) tn_panic(217, 21323841624, 0, 0);
int32_t t_43 = v0->f3;
t_41 = (t_42 <= t_43);
}
uint8_t t_44 = t_41;
switch (t_44) {
case INT64_C(1):
{
int32_t t_45 = v0->f6;
int32_t t_46 = v0->f3;
int32_t t_47; if (__builtin_expect(__builtin_mul_overflow(t_45, t_46, &t_47), 0)) tn_panic(217, 21323841624, 0, 0);
int32_t t_48 = v0->f5;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(t_47, t_48, &t_49), 0)) tn_panic(217, 21323841624, 0, 0);
t_36 = t_49;
break;
}
default: {
t_36 = (-1);
break;
}
}
return t_36;
}
static inline void f__placed_ui_font(S_ui_font_Sheet * v0, int32_t v1, int32_t v2) {
int32_t t_1 = v0->f5;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 21323841628, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 21323841628, 0, 0);
v0->f5 = t_3;
int32_t t_4 = v0->f7;
int32_t t_5 = v2 > t_4 ? v2 : t_4;
v0->f7 = t_5;
v0->f9 = 1;
}
static inline int32_t f__place_of_ui_font(S_ui_font_Sheet * v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 >= 0);
if (t_2) {
t_2 = (v1 < 1280);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 21323841633, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
t_1 = t_6;
break;
}
default: {
tn_map * t_7 = v0->f1;
int32_t *p_8 = tn_map_find(t_7, (int64_t)v1, 0);
int32_t t_9 = p_8 ? *p_8 : (-1);
t_1 = t_9;
break;
}
}
return t_1;
}
static inline S_ui_font_UiGlyph f__put_ui_font(S_ui_font_Sheet * v0, int32_t v1, S_ui_font_UiGlyph v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = (v1 >= 0);
if (t_1) {
t_1 = (v1 < 1280);
}
if (t_1) {
tn_arr * t_2 = v0->f2;
int64_t t_3 = (int64_t)v1;
tn_arr * t_4 = v0->f0;
int32_t t_5 = t_4->len;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 21323841636, t_3, t_2->len);
((int32_t *)t_2->p)[t_3] = t_5;
} else {
tn_map * t_6 = v0->f1;
tn_arr * t_7 = v0->f0;
int32_t t_8 = t_7->len;
*(int32_t *)tn_map_put_in(t_6, (int64_t)v1, 0, ks) = t_8;
}
tn_arr * t_9 = v0->f0;
if (__builtin_expect(t_9->len == t_9->cap, 0)) tn_grow_in(t_9, sizeof(S_ui_font_UiGlyph), ks);
((S_ui_font_UiGlyph *)t_9->p)[t_9->len++] = v2;
return v2;
}
static inline uint8_t f_add_ui_font(S_ui_font_Fonts * v0, tn_arr * v1, tn_str * v2, uint8_t v3, int32_t v4) {
S_glyphs_Font * v5;
tn_str * v6;
void * v7;
tn_enum * t_1 = f_open_in(v1, 0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_bf279d0a *)t_2)->f0;
#else
v5 = ((V_00699755 *)t_2)->f0;
#endif
tn_str * t_3 = f_name_glyphs(v5, 1);
tn_str * t_4 = tn_case(t_3, 0);
v6 = t_4;
tn_arr * t_5 = v0->f0;
tn_arr * t_6 = v0->f0;
int32_t t_7 = t_6->len;
int32_t t_8 = f_em_glyphs(v5);
tn_str * t_9;
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
uint8_t t_11 = ((uint8_t)tn_streq(v2, ((tn_str *)&s_10)));
switch (t_11) {
case INT64_C(1):
{
t_9 = v6;
break;
}
default: {
tn_str * t_12 = tn_case(v2, 0);
t_9 = t_12;
break;
}
}
int32_t t_13;
uint8_t t_14 = (v4 != 0);
switch (t_14) {
case INT64_C(1):
{
t_13 = v4;
break;
}
default: {
int32_t t_15;
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 98,111,108,100,0 } };
uint8_t t_17 = tn_find(v6, ((tn_str *)&s_16)) >= 0;
uint8_t t_18 = t_17;
switch (t_18) {
case INT64_C(1):
{
t_15 = 700;
break;
}
default: {
t_15 = 400;
break;
}
}
t_13 = t_15;
break;
}
}
static const struct { int32_t len; char d[1]; } s_19 = { 0, { 0 } };
S_ui_font_FontFile * t_20 = tn_alloc(sizeof(S_ui_font_FontFile));
t_20->f0 = t_7;
t_20->f1 = v5;
t_20->f2 = ((float)t_8);
t_20->f3 = t_9;
t_20->f4 = v3;
t_20->f5 = t_13;
t_20->f6 = 0;
t_20->f7 = ((tn_str *)&s_19);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_5->len == t_5->cap, 0)) tn_grow(t_5, 8);
#else
if (__builtin_expect(t_5->len == t_5->cap, 0)) tn_grow(t_5, 4);
#endif
((S_ui_font_FontFile * *)t_5->p)[t_5->len++] = t_20;
return 1;
break;
}
default: {
break;
}
}
void * t_21 = v0->f3;
v7 = t_21;
static const struct { int32_t len; char d[11]; } s_22 = { 10, { 117,105,32,102,111,110,116,58,32,39,0 } };
static const struct { int32_t len; char d[25]; } s_23 = { 24, { 39,32,105,115,32,110,111,116,32,97,32,84,114,117,101,84,121,112,101,32,102,111,110,116,0 } };
tn_str * t_24 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_22), v2, ((tn_str *)&s_23) }, 3);
((void (*)(void *, tn_str *))*(void **)v7)(v7, t_24);
return 0;
}
static inline uint8_t f__add_help(S_ui_font_Fonts * v0, tn_arr * v1, tn_str * v2) {
S_ui_font_FontFile * v3;
static const struct { int32_t len; char d[10]; } s_1 = { 9, { 102,97,108,108,98,97,99,107,58,0 } };
tn_str * t_2 = tn_concat(((tn_str *)&s_1), v2);
uint8_t t_3 = f_add_ui_font(v0, v1, t_2, 0, 400);
if ((!t_3)) {
return 0;
}
tn_arr * t_4 = v0->f0;
tn_arr * t_5 = v0->f0;
int32_t t_6 = t_5->len;
int64_t t_7 = ((int64_t)t_6 - (int64_t)1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_4->len, 0)) tn_panic(1, 21323841694, t_7, t_4->len);
S_ui_font_FontFile * t_8 = ((S_ui_font_FontFile * *)t_4->p)[t_7];
v3 = t_8;
v3->f6 = 1;
v3->f7 = v2;
return 1;
}
static inline uint8_t f_load_later(S_ui_font_Fonts * v0) {
tn_arr * v1;
uint8_t v2;
S_ui_font__Later * v3;
void * v4;
tn_enum * v5;
tn_arr * v6;
void * v7;
tn_arr * t_1 = v0->f2;
v1 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 21323841724);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 21323841724);
#endif
v0->f2 = t_2;
v2 = 0;
tn_arr * t_3 = v1;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) {
v3 = ((S_ui_font__Later * *)t_3->p)[it_3];
void * t_4 = v3->f1;
v4 = t_4;
tn_enum * t_5 = ((tn_enum * (*)(void *))*(void **)v4)(v4);
v5 = t_5;
tn_enum * t_6 = v5;
switch (t_6->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_caa9cd69_2 *)t_6)->f0;
#else
v6 = ((V_9cbc26ad_2 *)t_6)->f0;
#endif
int32_t t_7 = v6->len;
if ((t_7 > 0)) {
tn_str * t_8 = v3->f0;
uint8_t t_9 = f__add_help(v0, v6, t_8);
if (t_9) {
v2 = 1;
}
continue;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
void * t_10 = v0->f3;
v7 = t_10;
static const struct { int32_t len; char d[25]; } s_11 = { 24, { 117,105,32,102,111,110,116,58,32,102,97,108,108,98,97,99,107,32,102,111,110,116,32,39,0 } };
tn_str * t_12 = v3->f0;
static const struct { int32_t len; char d[12]; } s_13 = { 11, { 39,32,110,111,116,32,102,111,117,110,100,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), t_12, ((tn_str *)&s_13) }, 3);
((void (*)(void *, tn_str *))*(void **)v7)(v7, t_14);
}


return v2;
}
static inline int32_t f_high_face(S_ui_font_Fonts * v0, int32_t v1) {
int32_t v2;
S_ui_font_FontFile * v3;
S_glyphs_Lines v4;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
if ((t_2 == 0)) {
return (-1);
}
tn_arr * t_3 = v0->f1;
int32_t t_4 = t_3->len;
int32_t t_5 = t_4;
tn_arr *r_6 = v0->f1; int64_t l_6 = r_6 ? r_6->len : 0; void *d_6 = r_6 ? r_6->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_5; v2++) {
S_ui_font_FontFace * t_7 = ((S_ui_font_FontFace * *)d_6)[(int64_t)v2];
int32_t t_8 = t_7->f1;
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(0, v1, &t_9), 0)) tn_panic(217, 21323841789, 0, 0);
if ((t_8 == t_9)) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_5; v2++) {
tn_arr * t_10 = v0->f1;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 21323841789, t_11, t_10->len);
S_ui_font_FontFace * t_12 = ((S_ui_font_FontFace * *)t_10->p)[t_11];
int32_t t_13 = t_12->f1;
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(0, v1, &t_14), 0)) tn_panic(217, 21323841789, 0, 0);
if ((t_13 == t_14)) {
return v2;
}
}

}

tn_arr * t_15 = v0->f0;
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 21323841790, t_16, t_15->len);
S_ui_font_FontFile * t_17 = ((S_ui_font_FontFile * *)t_15->p)[t_16];
v3 = t_17;
S_glyphs_Font * t_18 = v3->f1;
S_glyphs_Lines t_19 = f_lines_glyphs(t_18, 1);
v4 = t_19;
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(0, v1, &t_20), 0)) tn_panic(217, 21323841792, 0, 0);
float t_21 = v3->f2;
int32_t t_22 = v4.f0;
int32_t t_23 = v4.f1;
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(t_22, t_23, &t_24), 0)) tn_panic(217, 21323841792, 0, 0);
int32_t t_25 = f__new_face(v0, v3, t_20, ((((float)v1) * t_21) / ((float)t_24)), 0);
return t_25;
}
static inline int32_t f__new_face(S_ui_font_Fonts * v0, S_ui_font_FontFile * v1, int32_t v2, float v3, uint8_t v4) {
float v5;
S_glyphs_Lines v6;
float v7;
E_373d748e v8;
S_outline_Box v9;
int32_t v10;
int32_t v11;
S_ui_font_FontFace * v12;
int32_t v13;
int32_t v14;
int32_t v15;
float t_1 = v1->f2;
v5 = (v3 / t_1);
S_glyphs_Font * t_2 = v1->f1;
S_glyphs_Lines t_3 = f_lines_glyphs(t_2, 0);
v6 = t_3;
v7 = (v3 * (0.5f));
S_glyphs_Font * t_4 = v1->f1;
S_glyphs_Font * t_5 = v1->f1;
int32_t t_6 = f_find_glyphs(t_5, 120);
E_373d748e t_7 = f_box_glyphs(t_4, t_6);
v8 = t_7;
E_373d748e t_8 = v8;
switch (t_8.tag) {
case INT64_C(0):
{
v9 = t_8.v0_0;
int32_t t_9 = v9.f3;
v7 = (((float)t_9) * v5);
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
float t_10 = sqrtf(((v3 * v3) * (230.0f)));
int32_t t_11 = tn_f2i32((f_ceilf((t_10 / (64.0f)))));
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(t_11, 64, &t_12), 0)) tn_panic(217, 21323841801, 0, 0);
int32_t t_13 = 128 > t_12 ? 128 : t_12;
int32_t t_14 = 2048 < t_13 ? 2048 : t_13;
v10 = t_14;
v11 = 1;
for (;;) {
if (!(v11 < v10)) break;
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(v11, 2, &t_15), 0)) tn_panic(217, 21323841803, 0, 0);
v11 = t_15;
}


int32_t t_16 = v6.f0;
int32_t t_17 = v6.f1;
int32_t t_18; if (__builtin_expect(__builtin_sub_overflow(0, t_17, &t_18), 0)) tn_panic(217, 21323841805, 0, 0);
int32_t t_19 = v6.f0;
int32_t t_20 = v6.f1;
int32_t t_21; if (__builtin_expect(__builtin_sub_overflow(t_19, t_20, &t_21), 0)) tn_panic(217, 21323841805, 0, 0);
int32_t t_22 = v6.f2;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_21, t_22, &t_23), 0)) tn_panic(217, 21323841805, 0, 0);
float t_24 = tn_max_f32((1.0f), (v3 * (0.1f)));
float t_25 = tn_max_f32((1.0f), (v3 / (14.0f)));
S_ui_font_Sheet * t_26 = f__sheet_ui_font(v11, (v11 / 2));
tn_map * t_27 = tn_map_new(0);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_28 = tn_arr_new(0, 8, 21323841806);
#else
tn_arr * t_28 = tn_arr_new(0, 4, 21323841806);
#endif
S_ui_font_FontFace * t_29 = tn_alloc(sizeof(S_ui_font_FontFace));
t_29->f0 = v1;
t_29->f1 = v2;
t_29->f2 = v3;
t_29->f3 = v4;
t_29->f4 = v5;
t_29->f5 = (((float)t_16) * v5);
t_29->f6 = (((float)t_18) * v5);
t_29->f7 = (((float)t_23) * v5);
t_29->f8 = v7;
t_29->f9 = t_24;
t_29->f10 = t_25;
t_29->f11 = t_26;
t_29->f12 = t_27;
t_29->f13 = t_28;
v12 = t_29;
{
for (v13 = 32; v13 < 127; v13++) {
S_ui_font_UiGlyph t_30 = f_glyph_ui_font(v0, v12, v13);
}

}

{
for (v14 = 1040; v14 < 1104; v14++) {
S_ui_font_UiGlyph t_31 = f_glyph_ui_font(v0, v12, v14);
}

}

tn_arr * t_32 = tn_del_arr_new(0, 10, 4, 5156, 21323841811);
((int32_t *)t_32->p)[0] = 1025;
((int32_t *)t_32->p)[1] = 1105;
((int32_t *)t_32->p)[2] = 8212;
((int32_t *)t_32->p)[3] = 8211;
((int32_t *)t_32->p)[4] = 171;
((int32_t *)t_32->p)[5] = 187;
((int32_t *)t_32->p)[6] = 8470;
((int32_t *)t_32->p)[7] = 183;
((int32_t *)t_32->p)[8] = 215;
((int32_t *)t_32->p)[9] = 8230;
tn_arr * t_33 = t_32;
for (int64_t it_33 = 0; it_33 < t_33->len; it_33++) {
v15 = ((int32_t *)t_33->p)[it_33];
S_ui_font_UiGlyph t_34 = f_glyph_ui_font(v0, v12, v15);
}


tn_arr * t_35 = v0->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow(t_35, 8);
#else
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow(t_35, 4);
#endif
((S_ui_font_FontFace * *)t_35->p)[t_35->len++] = v12;
tn_arr * t_36 = v0->f1;
int32_t t_37 = t_36->len;
return (t_37 - 1);
}
static inline int32_t f__find_ui_font(S_ui_font_FontFile * v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 > 1114111);
switch (t_2) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
S_glyphs_Font * t_3 = v0->f1;
int32_t t_4 = f_find_glyphs(t_3, v1);
t_1 = t_4;
break;
}
}
return t_1;
}
static inline S_ui_font_UiGlyph f_glyph_ui_font(S_ui_font_Fonts * v0, S_ui_font_FontFace * v1, int32_t v2) {
S_ui_font_Sheet * v3;
int32_t v4;
S_ui_font_FontFile * v5;
float v6;
int32_t v7;
uint8_t v8;
S_ui_font_FontFile * v9;
int32_t v10;
S_ui_font_UiGlyph v11;
S_glyphs_Picture * v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
S_ui_font_Sheet * t_1 = v1->f11;
v3 = t_1;
int32_t t_2 = f__place_of_ui_font(v3, v2);
v4 = t_2;
if ((v4 >= 0)) {
tn_arr * t_3 = v3->f0;
int64_t t_4 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 21323841823, t_4, t_3->len);
S_ui_font_UiGlyph t_5 = ((S_ui_font_UiGlyph *)t_3->p)[t_4];
return t_5;
}
S_ui_font_FontFile * t_6 = v1->f0;
v5 = t_6;
float t_7 = v1->f4;
v6 = t_7;
int32_t t_8 = f__find_ui_font(v5, v2);
v7 = t_8;
uint8_t t_9 = (v7 == 0);
if (t_9) {
t_9 = (v2 > 32);
}
if (t_9) {
tn_arr * t_10 = v0->f2;
int32_t t_11 = t_10->len;
if ((t_11 > 0)) {
uint8_t t_12 = f_load_later(v0);
}
tn_arr * t_13 = tn_del_arr_new(0, 2, 1, 5163, 21323841829);
((tn_u8 *)t_13->p)[0] = 1;
((tn_u8 *)t_13->p)[1] = 0;
tn_arr * t_14 = t_13;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) {
v8 = ((tn_u8 *)t_14->p)[it_14];
tn_arr * t_15 = v0->f0;
tn_arr * t_16 = t_15;
for (int64_t it_16 = 0; it_16 < t_16->len; it_16++) {
v9 = ((S_ui_font_FontFile * *)t_16->p)[it_16];
uint8_t t_17 = (v7 != 0);
if (!t_17) {
int32_t t_18 = v9->f0;
S_ui_font_FontFile * t_19 = v1->f0;
int32_t t_20 = t_19->f0;
t_17 = (t_18 == t_20);
}
uint8_t t_21 = t_17;
if (!t_21) {
uint8_t t_22 = v9->f6;
t_21 = (t_22 != v8);
}
if (t_21) {
continue;
}
int32_t t_23 = f__find_ui_font(v9, v2);
v7 = t_23;
if ((v7 != 0)) {
v5 = v9;
float t_24 = v1->f2;
float t_25 = v9->f2;
v6 = (t_24 / t_25);
}
}


}


}
int32_t t_26;
uint8_t t_27 = v1->f3;
uint8_t t_28 = t_27;
switch (t_28) {
case INT64_C(1):
{
t_26 = 1;
break;
}
default: {
t_26 = 0;
break;
}
}
v10 = t_26;
S_glyphs_Font * t_29 = v5->f1;
int32_t t_30 = f_advance_glyphs(t_29, v7);
S_ui_font_UiGlyph t_31 = (S_ui_font_UiGlyph){ .f0 = ((((float)t_30) * v6) + ((float)v10)), .f1 = 0, .f2 = 0, .f3 = 0, .f4 = 0, .f5 = 0, .f6 = 0 };
v11 = t_31;
if ((v2 <= 32)) {
S_ui_font_UiGlyph t_32 = f__put_ui_font(v3, v2, v11);
return t_32;
}
S_glyphs_Font * t_33 = v5->f1;
S_glyphs_Picture * t_34 = f_draw_glyphs(t_33, v7, v6);
v12 = t_34;
tn_arr * t_35 = v12->f4;
int32_t t_36 = t_35->len;
if ((t_36 == 0)) {
S_ui_font_UiGlyph t_37 = f__put_ui_font(v3, v2, v11);
return t_37;
}
int32_t t_38 = v12->f2;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, v10, &t_39), 0)) tn_panic(217, 21323841845, 0, 0);
v13 = t_39;
int32_t t_40 = v12->f3;
int32_t t_41 = f__room_ui_font(v3, v13, t_40);
v14 = t_41;
if ((v14 >= 0)) {
int32_t t_42 = v12->f3;
int32_t t_43 = t_42;
{
for (v15 = 0; v15 < t_43; v15++) {
int32_t t_44 = v3->f3;
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(v15, t_44, &t_45), 0)) tn_panic(217, 21323841849, 0, 0);
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v14, t_45, &t_46), 0)) tn_panic(217, 21323841849, 0, 0);
v16 = t_46;
int32_t t_47 = v12->f2;
int32_t t_48 = t_47;
int64_t t_49 = v16;
int64_t t_50 = INT64_C(0) + t_49;
tn_arr *r_51 = v3->f8; int64_t l_51 = r_51 ? r_51->len : 0; void *d_51 = r_51 ? r_51->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_50, 0, t_48) && tn_fits(t_50, 0, t_48, l_51), 1), 1, 1.0)) {
for (v17 = 0; v17 < t_48; v17++) {
int64_t t_52 = ((int64_t)v16 + (int64_t)v17);
tn_arr * t_53 = v12->f4;
int32_t t_54 = v12->f2;
int32_t t_55; if (__builtin_expect(__builtin_mul_overflow(v15, t_54, &t_55), 0)) tn_panic(217, 21323841850, 0, 0);
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, v17, &t_56), 0)) tn_panic(217, 21323841850, 0, 0);
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_53->len, 0)) tn_panic(1, 21323841850, t_57, t_53->len);
int32_t t_58 = ((tn_u8 *)t_53->p)[t_57];
((tn_u8 *)d_51)[t_52] = t_58;
}
} else {
for (v17 = 0; v17 < t_48; v17++) {
tn_arr * t_59 = v3->f8;
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v16, v17, &t_60), 0)) tn_panic(217, 21323841850, 0, 0);
int64_t t_61 = (int64_t)t_60;
tn_arr * t_62 = v12->f4;
int32_t t_63 = v12->f2;
int32_t t_64; if (__builtin_expect(__builtin_mul_overflow(v15, t_63, &t_64), 0)) tn_panic(217, 21323841850, 0, 0);
int32_t t_65; if (__builtin_expect(__builtin_add_overflow(t_64, v17, &t_65), 0)) tn_panic(217, 21323841850, 0, 0);
int64_t t_66 = (int64_t)t_65;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_62->len, 0)) tn_panic(1, 21323841850, t_66, t_62->len);
int32_t t_67 = ((tn_u8 *)t_62->p)[t_66];
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_59->len, 0)) tn_panic(1, 21323841850, t_61, t_59->len);
((tn_u8 *)t_59->p)[t_61] = t_67;
}

}

if ((v10 != 0)) {
int32_t t_68; if (__builtin_expect(__builtin_sub_overflow(v13, 1, &t_68), 0)) tn_panic(217, 21323841852, 0, 0);
v18 = t_68;
for (;;) {
if (!(v18 > 0)) break;
tn_arr * t_69 = v3->f8;
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v16, v18, &t_70), 0)) tn_panic(217, 21323841854, 0, 0);
int64_t t_71 = (int64_t)t_70;
tn_arr * t_72 = v3->f8;
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(v16, v18, &t_73), 0)) tn_panic(217, 21323841854, 0, 0);
int64_t t_74 = (int64_t)t_73;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)t_72->len, 0)) tn_panic(1, 21323841854, t_74, t_72->len);
int32_t t_75 = ((tn_u8 *)t_72->p)[t_74];
tn_arr * t_76 = v3->f8;
int32_t t_77; if (__builtin_expect(__builtin_add_overflow(v16, v18, &t_77), 0)) tn_panic(217, 21323841854, 0, 0);
int64_t t_78 = ((int64_t)t_77 - (int64_t)1);
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_76->len, 0)) tn_panic(1, 21323841854, t_78, t_76->len);
int32_t t_79 = ((tn_u8 *)t_76->p)[t_78];
int32_t t_80 = t_79 > t_75 ? t_79 : t_75;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)t_69->len, 0)) tn_panic(1, 21323841854, t_71, t_69->len);
((tn_u8 *)t_69->p)[t_71] = t_80;
v18 = (v18 - 1);
}


}
}

}

int32_t t_81 = v12->f0;
v11.f1 = t_81;
int32_t t_82 = v12->f1;
v11.f2 = t_82;
v11.f3 = v13;
int32_t t_83 = v12->f3;
v11.f4 = t_83;
int32_t t_84 = v3->f5;
v11.f5 = t_84;
int32_t t_85 = v3->f6;
v11.f6 = t_85;
int32_t t_86 = v12->f3;
f__placed_ui_font(v3, v13, t_86);
}
S_ui_font_UiGlyph t_87 = f__put_ui_font(v3, v2, v11);
return t_87;
}
static inline S_ui_font_UiGlyph f_white_ui_font(S_ui_font_Sheet * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
S_ui_font_UiGlyph v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__place_of_ui_font(v0, (-1));
v1 = t_1;
if ((v1 >= 0)) {
tn_arr * t_2 = v0->f0;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 21323841873, t_3, t_2->len);
S_ui_font_UiGlyph t_4 = ((S_ui_font_UiGlyph *)t_2->p)[t_3];
return t_4;
}
tn_ks = ks; tn_ksd = 0;
int32_t t_5 = f__room_ui_font(v0, 3, 3);
v2 = t_5;
if (__builtin_expect(!(v2 >= 0), 0)) tn_assert_cmp(21323841875, tn_str_int(v2), tn_str_int(0));
{
for (v3 = 0; v3 < 3; v3++) {
{
for (v4 = 0; v4 < 3; v4++) {
tn_arr * t_6 = v0->f8;
int32_t t_7 = v0->f3;
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v3, t_7, &t_8), 0)) tn_panic(217, 21323841876, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v2, t_8, &t_9), 0)) tn_panic(217, 21323841876, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v4, &t_10), 0)) tn_panic(217, 21323841876, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_6->len, 0)) tn_panic(1, 21323841876, t_11, t_6->len);
((tn_u8 *)t_6->p)[t_11] = 255;
}

}

}

}

int32_t t_12 = v0->f5;
int32_t t_13 = v0->f6;
v5 = ((S_ui_font_UiGlyph){ .f0 = (0.0f), .f1 = 0, .f2 = 0, .f3 = 3, .f4 = 3, .f5 = t_12, .f6 = t_13 });
f__placed_ui_font(v0, 3, 3);
tn_ks = ks; tn_ksd = 0;
S_ui_font_UiGlyph t_14 = f__put_ui_font(v0, (-1), v5);
return t_14;
}
static tn_arr * f__codes_ui_font(tn_arr * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5156, 21323841901);
v1 = t_1;
int32_t t_2 = v0->len;
v2 = t_2;
v3 = 0;
for (;;) {
if (!(v3 < v2)) break;
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 21323841905, t_3, v0->len);
int32_t t_4 = ((tn_u8 *)v0->p)[t_3];
v4 = t_4;
int32_t t_5;
uint8_t t_6 = (v4 < 128);
switch (t_6) {
case INT64_C(1):
{
t_5 = 1;
break;
}
default: {
int32_t t_7;
uint8_t t_8 = ((v4 >> (5 & 31)) == 6);
switch (t_8) {
case INT64_C(1):
{
t_7 = 2;
break;
}
default: {
int32_t t_9;
uint8_t t_10 = ((v4 >> (4 & 31)) == 14);
switch (t_10) {
case INT64_C(1):
{
t_9 = 3;
break;
}
default: {
int32_t t_11;
uint8_t t_12 = ((v4 >> (3 & 31)) == 30);
switch (t_12) {
case INT64_C(1):
{
t_11 = 4;
break;
}
default: {
t_11 = 0;
break;
}
}
t_9 = t_11;
break;
}
}
t_7 = t_9;
break;
}
}
t_5 = t_7;
break;
}
}
v5 = t_5;
int32_t t_13;
uint8_t t_14 = (v4 < 128);
switch (t_14) {
case INT64_C(1):
{
t_13 = v4;
break;
}
default: {
t_13 = 0;
break;
}
}
v6 = t_13;
uint8_t t_15 = (v5 > 1);
if (t_15) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v3, v5, &t_16), 0)) tn_panic(217, 21323841908, 0, 0);
t_15 = (t_16 <= v2);
}
if (t_15) {
v6 = (v4 & (127 >> (v5 & 31)));
int32_t t_17 = v5;
int64_t l_18 = v0->len; void *d_18 = (void *)v0->p;
int64_t t_19 = v3;
int64_t t_20 = INT64_C(0) + t_19;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_20, 1, t_17) && tn_fits(t_20, 1, t_17, l_18), 1), 1, 1.0)) {
for (v7 = 1; v7 < t_17; v7++) {
int32_t t_21 = ((tn_u8 *)d_18)[((int64_t)v3 + (int64_t)v7)];
v8 = t_21;
if (((v8 & 192) != 128)) {
v6 = 0;
break;
}
v6 = (((int32_t)((uint32_t)v6 << (6 & 31))) | (v8 & 63));
}
} else {
for (v7 = 1; v7 < t_17; v7++) {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v3, v7, &t_22), 0)) tn_panic(217, 21323841911, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_18, 0)) tn_panic(1, 21323841911, t_23, l_18);
int32_t t_24 = ((tn_u8 *)d_18)[t_23];
v8 = t_24;
if (((v8 & 192) != 128)) {
v6 = 0;
break;
}
v6 = (((int32_t)((uint32_t)v6 << (6 & 31))) | (v8 & 63));
}

}

}
tn_del_alive(v1, 0, 21323841919);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = v6;
v3 = (v3 + 1);
for (;;) {
uint8_t t_25 = (v3 < v2);
if (t_25) {
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 21323841921, t_26, v0->len);
int32_t t_27 = ((tn_u8 *)v0->p)[t_26];
t_25 = ((t_27 & 192) == 128);
}
if (!t_25) break;
v3 = (v3 + 1);
}


}


return v1;
}
static tn_arr * f_line_of(tn_arr * v0) {
tn_arr * t_1;
uint8_t t_2 = f_has_rtl(v0);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = f_drawn_text_direction(v0, 0);
t_1 = t_4;
break;
}
default: {
t_1 = v0;
break;
}
}
tn_arr * t_5 = f__codes_ui_font(t_1);
return t_5;
}
static inline S_ui_font_UiGlyph f_there_ui_font(S_ui_font_Sheet * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int32_t t_2 = f__place_of_ui_font(v0, v1);
int32_t t_3 = 0 > t_2 ? 0 : t_2;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_1->len, 0)) tn_panic(1, 21323841951, t_4, t_1->len);
S_ui_font_UiGlyph t_5 = ((S_ui_font_UiGlyph *)t_1->p)[t_4];
return t_5;
}
static inline uint8_t f_is_there_ui_font(S_ui_font_Sheet * v0, int32_t v1) {
int32_t t_1 = f__place_of_ui_font(v0, v1);
return (t_1 >= 0);
}
static inline float f_clamp_f32_(float v0, float v1, float v2) {
if (((uint8_t)tn_lt_f32(v0, v1))) {
return v1;
}
if (((uint8_t)tn_lt_f32(v2, v0))) {
return v2;
}
return v0;
}
static inline int64_t f_flat_draw_of_lambda_view_flat(void * v0, uint8_t v1, uint8_t v2, int64_t v3, int32_t v4, void * v5, int32_t v6, void * v7, int32_t v8) {
int64_t t_1;
uint8_t t_2 = (v1 == 19);
switch (t_2) {
case INT64_C(1):
{
S_flat_window_FlatWindows * t_3 = *(S_flat_window_FlatWindows * *)((char *)v0 + 8);
int64_t t_4 = f_call_flat_window(t_3, v2, v3, v4, v5, v6, v7, v8);
t_1 = t_4;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
S_gpu_Gpu * t_5 = *(S_gpu_Gpu * *)((char *)v0 + 16);
S_flat_draw_FlatDraw * t_6 = *(S_flat_draw_FlatDraw * *)((char *)v0 + 24);
#else
S_gpu_Gpu * t_5 = *(S_gpu_Gpu * *)((char *)v0 + 12);
S_flat_draw_FlatDraw * t_6 = *(S_flat_draw_FlatDraw * *)((char *)v0 + 16);
#endif
int64_t t_7 = f_call_flat_draw(t_5, t_6, v1, v3, v4, v5, v6, v7, v8);
t_1 = t_7;
break;
}
}
return t_1;
}
static inline int64_t f_flat_draw_of_lambda_view_flat_n(void * v0, uint8_t v1, uint8_t v2, int64_t v3, int32_t v4, void * v5, int32_t v6, void * v7, int32_t v8) {
return INT64_C(0);
}
static inline uint8_t f_find_lambda_glyphs(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
#if __SIZEOF_POINTER__ == 8
int32_t t_2 = *(int32_t *)((char *)v0 + 16);
#else
int32_t t_2 = *(int32_t *)((char *)v0 + 12);
#endif
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 14, &t_3), 0)) tn_panic(217, 80195092604, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_4), 0)) tn_panic(217, 80195092604, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_3, t_4, &t_5), 0)) tn_panic(217, 80195092604, 0, 0);
int32_t t_6 = f_word_cff(t_1, t_5);
#if __SIZEOF_POINTER__ == 8
int32_t t_7 = *(int32_t *)((char *)v0 + 20);
#else
int32_t t_7 = *(int32_t *)((char *)v0 + 16);
#endif
return (t_6 >= t_7);
}
static inline uint8_t f_find_lambda_glyphs_n(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
#if __SIZEOF_POINTER__ == 8
int32_t t_2 = *(int32_t *)((char *)v0 + 16);
#else
int32_t t_2 = *(int32_t *)((char *)v0 + 12);
#endif
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 16, &t_3), 0)) tn_panic(217, 80195092613, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 12, &t_4), 0)) tn_panic(217, 80195092613, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_3, t_4, &t_5), 0)) tn_panic(217, 80195092613, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 4, &t_6), 0)) tn_panic(217, 80195092613, 0, 0);
int32_t t_7 = f_place_cff(t_1, t_6);
#if __SIZEOF_POINTER__ == 8
int32_t t_8 = *(int32_t *)((char *)v0 + 20);
#else
int32_t t_8 = *(int32_t *)((char *)v0 + 16);
#endif
return (t_7 >= t_8);
}
static inline int32_t f__joined_lambda_glyphs(void * v0, int32_t v1, int32_t v2) {
float t_1 = *(float *)((char *)v0 + 8);
float t_2 = *(float *)((char *)v0 + 12);
float t_3 = *(float *)((char *)v0 + 16);
float t_4 = floorf(((((t_1 * ((float)v1)) + (t_2 * ((float)v2))) + t_3) + (0.5f)));
int32_t t_5 = f_whole_cff(t_4);
return t_5;
}
static inline int32_t f__joined_lambda_glyphs_n(void * v0, int32_t v1, int32_t v2) {
float t_1 = *(float *)((char *)v0 + 8);
float t_2 = *(float *)((char *)v0 + 12);
float t_3 = *(float *)((char *)v0 + 16);
float t_4 = floorf(((((t_1 * ((float)v1)) + (t_2 * ((float)v2))) + t_3) + (0.5f)));
int32_t t_5 = f_whole_cff(t_4);
return t_5;
}
static void f_flat_lambda(void * v0, tn_str * v1) {
f__quiet_flat_draw(v1);
}
typedef uint8_t FlatDo;
enum { FlatDo_BEGIN = 0, FlatDo_CLIP = 1, FlatDo_UNCLIP = 2, FlatDo_RECT = 3, FlatDo_FRAME = 4, FlatDo_DISC = 5, FlatDo_CIRCLE = 6, FlatDo_LINE = 7, FlatDo_POLYGON = 8, FlatDo_IMAGE = 9, FlatDo_TRIANGLES = 10, FlatDo_LETTERS = 11, FlatDo_SIZE = 12, FlatDo_OPEN_PANEL = 13, FlatDo_ROW = 14, FlatDo_CLOSE_PANEL = 15, FlatDo_PAINT = 16, FlatDo_IS_READY = 17, FlatDo_CLOSE = 18, FlatDo_WINDOW = 19, FlatDo_OVAL = 20, FlatDo_ARC = 21 };
typedef uint8_t WindowDo;
enum { WindowDo_FRAME = 0, WindowDo_FINISH = 1, WindowDo_POINT = 2, WindowDo_WHEEL = 3, WindowDo_KEY = 4, WindowDo_WANTS = 5, WindowDo_PLACE = 6, WindowDo_SIZE = 7, WindowDo_ALPHA = 8, WindowDo_OPEN = 9, WindowDo_SHUT = 10, WindowDo_TEXT = 11, WindowDo_BUTTON = 12, WindowDo_CHECK = 13, WindowDo_SLIDE = 14, WindowDo_DRAG = 15, WindowDo_HEADER = 16, WindowDo_TREE = 17, WindowDo_CHOICE = 18, WindowDo_LIST = 19, WindowDo_UNINDENT = 20, WindowDo_SEPARATOR = 21, WindowDo_SPACE = 22, WindowDo_IMAGE = 23, WindowDo_EDIT = 24, WindowDo_WRITTEN = 25, WindowDo_MARKED = 26, WindowDo_SAME_LINE = 27, WindowDo_WIDTH = 28, WindowDo_PUSH = 29, WindowDo_POP = 30, WindowDo_OFF = 31, WindowDo_ITEM = 32, WindowDo_ROOM = 33, WindowDo_CLOSE_LIST = 34, WindowDo_LEAVE = 35, WindowDo_POINTER = 36, WindowDo_LOOK = 37, WindowDo_LETTER = 38, WindowDo_SETTLE = 39 };
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_FlatDo_WindowDo_long_int_ptr_int_ptr_int__long
#define FL_TYPE_fl_fn_FlatDo_WindowDo_long_int_ptr_int_ptr_int__long
typedef struct { int64_t (*fn)(void *ctx, FlatDo, WindowDo, int64_t, int32_t, void *, int32_t, void *, int32_t); void *ctx; } fl_fn_FlatDo_WindowDo_long_int_ptr_int_ptr_int__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_FlatDo_WindowDo_long_int_ptr_int_ptr_int__long) == FL_ALIGNOF(void *));
#endif
fl_fn_FlatDo_WindowDo_long_int_ptr_int_ptr_int__long nemi_fdg_flat_draw(void *door, fl_arr_str texts, fl_arr_u8 font, float size, float scale);
static int64_t fl_shim_ef9a5e1a(void *ctx, FlatDo a0, WindowDo a1, int64_t a2, int32_t a3, void * a4, int32_t a5, void * a6, int32_t a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t x = ((int64_t (*)(void *, uint8_t, uint8_t, int64_t, int32_t, void *, int32_t, void *, int32_t))*(void **)ctx)(ctx, (uint8_t)(a0), (uint8_t)(a1), (int64_t)(a2), (int32_t)(a3), (void *)(a4), (int32_t)(a5), (void *)(a6), (int32_t)(a7));
		tn_lib_ok();
		int64_t r = (int64_t)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_fn_FlatDo_WindowDo_long_int_ptr_int_ptr_int__long nemi_fdg_flat_draw(void *fl_a0, fl_arr_str fl_a1, fl_arr_u8 fl_a2, float fl_a3, float fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		void * x = f_flat_draw_of(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_fn_FlatDo_WindowDo_long_int_ptr_int_ptr_int__long r = (fl_fn_FlatDo_WindowDo_long_int_ptr_int_ptr_int__long){ fl_shim_ef9a5e1a, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_FlatDo_WindowDo_long_int_ptr_int_ptr_int__long r;
	memset(&r, 0, sizeof r);
	return r;
}
