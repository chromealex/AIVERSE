/* nemi_fdg.h: the C interface of the Fledge library nemi_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_fdg_keep() keeps it until nemi_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_FDG_H
#define FLEDGE_NEMI_FDG_H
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
typedef uint8_t Wave;
enum { Wave_Sine = 0, Wave_Square = 1, Wave_Saw = 2, Wave_Triangle = 3, Wave_Noise = 4 };
typedef uint8_t FrameKind;
enum { FrameKind_Silence = 0, FrameKind_Decoded = 1, FrameKind_Fec = 2, FrameKind_Concealed = 3 };
typedef uint8_t MovieKind;
enum { MovieKind_Video = 0, MovieKind_Audio = 1, MovieKind_Other = 2 };
typedef uint8_t MovieCodec;
enum { MovieCodec_Unknown = 0, MovieCodec_H264 = 1, MovieCodec_Hevc = 2, MovieCodec_Vp9 = 3, MovieCodec_Av1 = 4, MovieCodec_Mjpeg = 5, MovieCodec_Aac = 6, MovieCodec_PcmS16LE = 7, MovieCodec_PcmS16BE = 8, MovieCodec_PcmF32LE = 9, MovieCodec_Opus = 10 };
typedef uint8_t Pen;
enum { Pen_Move = 0, Pen_Line = 1, Pen_Curve = 2, Pen_Cubic = 3 };
typedef struct decimate_Point { float x; float y; float z; } decimate_Point; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(decimate_Point) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(decimate_Point) == 4);
FL_STATIC_ASSERT(offsetof(decimate_Point, x) == 0);
FL_STATIC_ASSERT(offsetof(decimate_Point, y) == 4);
FL_STATIC_ASSERT(offsetof(decimate_Point, z) == 8);
typedef struct unwrap_Point { int32_t from; int32_t chart; int32_t sheet; float x; float y; } unwrap_Point; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(unwrap_Point) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(unwrap_Point) == 4);
FL_STATIC_ASSERT(offsetof(unwrap_Point, from) == 0);
FL_STATIC_ASSERT(offsetof(unwrap_Point, chart) == 4);
FL_STATIC_ASSERT(offsetof(unwrap_Point, sheet) == 8);
FL_STATIC_ASSERT(offsetof(unwrap_Point, x) == 12);
FL_STATIC_ASSERT(offsetof(unwrap_Point, y) == 16);
typedef struct unwrap_Vec { float x; float y; float z; } unwrap_Vec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(unwrap_Vec) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(unwrap_Vec) == 4);
FL_STATIC_ASSERT(offsetof(unwrap_Vec, x) == 0);
FL_STATIC_ASSERT(offsetof(unwrap_Vec, y) == 4);
FL_STATIC_ASSERT(offsetof(unwrap_Vec, z) == 8);
typedef struct geodesic_Point { int32_t x; int32_t y; int32_t z; } geodesic_Point; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(geodesic_Point) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(geodesic_Point) == 4);
FL_STATIC_ASSERT(offsetof(geodesic_Point, x) == 0);
FL_STATIC_ASSERT(offsetof(geodesic_Point, y) == 4);
FL_STATIC_ASSERT(offsetof(geodesic_Point, z) == 8);
typedef struct Vec3 { float x; float y; float z; } Vec3; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Vec3) == 4);
FL_STATIC_ASSERT(offsetof(Vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(Vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(Vec3, z) == 8);
typedef struct Corner { Vec3 at; Vec3 normal; float u; float v; int32_t source; } Corner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Corner) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(Corner) == 4);
FL_STATIC_ASSERT(offsetof(Corner, at) == 0);
FL_STATIC_ASSERT(offsetof(Corner, normal) == 12);
FL_STATIC_ASSERT(offsetof(Corner, u) == 24);
FL_STATIC_ASSERT(offsetof(Corner, v) == 28);
FL_STATIC_ASSERT(offsetof(Corner, source) == 32);
typedef struct Spot { double x; double y; double z; } Spot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Spot) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Spot) == 8);
FL_STATIC_ASSERT(offsetof(Spot, x) == 0);
FL_STATIC_ASSERT(offsetof(Spot, y) == 8);
FL_STATIC_ASSERT(offsetof(Spot, z) == 16);
typedef struct Rim { Spot at; double area; int32_t cell; int32_t side; int32_t neighbour; } Rim; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Rim) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(Rim) == 8);
FL_STATIC_ASSERT(offsetof(Rim, at) == 0);
FL_STATIC_ASSERT(offsetof(Rim, area) == 24);
FL_STATIC_ASSERT(offsetof(Rim, cell) == 32);
FL_STATIC_ASSERT(offsetof(Rim, side) == 36);
FL_STATIC_ASSERT(offsetof(Rim, neighbour) == 40);
typedef struct Grid { int32_t width; int32_t depth; int32_t spans; int32_t sub; int32_t height; int32_t agent_height; int32_t climb; int32_t radius; int32_t tile; int32_t error; int32_t filters; } Grid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Grid) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(Grid) == 4);
FL_STATIC_ASSERT(offsetof(Grid, width) == 0);
FL_STATIC_ASSERT(offsetof(Grid, depth) == 4);
FL_STATIC_ASSERT(offsetof(Grid, spans) == 8);
FL_STATIC_ASSERT(offsetof(Grid, sub) == 12);
FL_STATIC_ASSERT(offsetof(Grid, height) == 16);
FL_STATIC_ASSERT(offsetof(Grid, agent_height) == 20);
FL_STATIC_ASSERT(offsetof(Grid, climb) == 24);
FL_STATIC_ASSERT(offsetof(Grid, radius) == 28);
FL_STATIC_ASSERT(offsetof(Grid, tile) == 32);
FL_STATIC_ASSERT(offsetof(Grid, error) == 36);
FL_STATIC_ASSERT(offsetof(Grid, filters) == 40);
typedef struct Place { int32_t x; int32_t y; int32_t z; } Place; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Place) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Place) == 4);
FL_STATIC_ASSERT(offsetof(Place, x) == 0);
FL_STATIC_ASSERT(offsetof(Place, y) == 4);
FL_STATIC_ASSERT(offsetof(Place, z) == 8);
typedef struct Face { int32_t a; int32_t b; int32_t c; int32_t area; } Face; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Face) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Face) == 4);
FL_STATIC_ASSERT(offsetof(Face, a) == 0);
FL_STATIC_ASSERT(offsetof(Face, b) == 4);
FL_STATIC_ASSERT(offsetof(Face, c) == 8);
FL_STATIC_ASSERT(offsetof(Face, area) == 12);
typedef struct Zone { int32_t x0; int32_t y0; int32_t z0; int32_t x1; int32_t y1; int32_t z1; int32_t area; int32_t unused; } Zone; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Zone) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Zone) == 4);
FL_STATIC_ASSERT(offsetof(Zone, x0) == 0);
FL_STATIC_ASSERT(offsetof(Zone, y0) == 4);
FL_STATIC_ASSERT(offsetof(Zone, z0) == 8);
FL_STATIC_ASSERT(offsetof(Zone, x1) == 12);
FL_STATIC_ASSERT(offsetof(Zone, y1) == 16);
FL_STATIC_ASSERT(offsetof(Zone, z1) == 20);
FL_STATIC_ASSERT(offsetof(Zone, area) == 24);
FL_STATIC_ASSERT(offsetof(Zone, unused) == 28);
typedef struct Window { int32_t x0; int32_t z0; int32_t x1; int32_t z1; } Window; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Window) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Window) == 4);
FL_STATIC_ASSERT(offsetof(Window, x0) == 0);
FL_STATIC_ASSERT(offsetof(Window, z0) == 4);
FL_STATIC_ASSERT(offsetof(Window, x1) == 8);
FL_STATIC_ASSERT(offsetof(Window, z1) == 12);
typedef struct Windows { Window raster; Window filter; Window open; Window connect; Window erode; Window tiles; } Windows; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Windows) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(Windows) == 4);
FL_STATIC_ASSERT(offsetof(Windows, raster) == 0);
FL_STATIC_ASSERT(offsetof(Windows, filter) == 16);
FL_STATIC_ASSERT(offsetof(Windows, open) == 32);
FL_STATIC_ASSERT(offsetof(Windows, connect) == 48);
FL_STATIC_ASSERT(offsetof(Windows, erode) == 64);
FL_STATIC_ASSERT(offsetof(Windows, tiles) == 80);
typedef struct Fix { int64_t raw; } Fix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fix) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Fix) == 8);
FL_STATIC_ASSERT(offsetof(Fix, raw) == 0);
typedef struct Stop__311 { Fix x; Fix y; Fix z; int32_t part; } Stop__311; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop__311) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop__311) == 8);
FL_STATIC_ASSERT(offsetof(Stop__311, x) == 0);
FL_STATIC_ASSERT(offsetof(Stop__311, y) == 8);
FL_STATIC_ASSERT(offsetof(Stop__311, z) == 16);
FL_STATIC_ASSERT(offsetof(Stop__311, part) == 24);
typedef struct Room { int32_t x0; int32_t z0; int32_t x1; int32_t z1; int32_t area; int32_t first; } Room; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Room) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Room) == 4);
FL_STATIC_ASSERT(offsetof(Room, x0) == 0);
FL_STATIC_ASSERT(offsetof(Room, z0) == 4);
FL_STATIC_ASSERT(offsetof(Room, x1) == 8);
FL_STATIC_ASSERT(offsetof(Room, z1) == 12);
FL_STATIC_ASSERT(offsetof(Room, area) == 16);
FL_STATIC_ASSERT(offsetof(Room, first) == 20);
typedef struct Door__312 { Fix line; Fix low; Fix high; Fix y; int32_t owner; int32_t to; int32_t marks; int32_t push_low; int32_t push_high; } Door__312; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Door__312) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Door__312) == 8);
FL_STATIC_ASSERT(offsetof(Door__312, line) == 0);
FL_STATIC_ASSERT(offsetof(Door__312, low) == 8);
FL_STATIC_ASSERT(offsetof(Door__312, high) == 16);
FL_STATIC_ASSERT(offsetof(Door__312, y) == 24);
FL_STATIC_ASSERT(offsetof(Door__312, owner) == 32);
FL_STATIC_ASSERT(offsetof(Door__312, to) == 36);
FL_STATIC_ASSERT(offsetof(Door__312, marks) == 40);
FL_STATIC_ASSERT(offsetof(Door__312, push_low) == 44);
FL_STATIC_ASSERT(offsetof(Door__312, push_high) == 48);
typedef struct Hop__313 { Fix x; Fix y; Fix z; Fix to_x; Fix to_y; Fix to_z; Fix cost; int32_t room; int32_t land; } Hop__313; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hop__313) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(Hop__313) == 8);
FL_STATIC_ASSERT(offsetof(Hop__313, x) == 0);
FL_STATIC_ASSERT(offsetof(Hop__313, y) == 8);
FL_STATIC_ASSERT(offsetof(Hop__313, z) == 16);
FL_STATIC_ASSERT(offsetof(Hop__313, to_x) == 24);
FL_STATIC_ASSERT(offsetof(Hop__313, to_y) == 32);
FL_STATIC_ASSERT(offsetof(Hop__313, to_z) == 40);
FL_STATIC_ASSERT(offsetof(Hop__313, cost) == 48);
FL_STATIC_ASSERT(offsetof(Hop__313, room) == 56);
FL_STATIC_ASSERT(offsetof(Hop__313, land) == 60);
typedef struct Flat__315 { Fix x; Fix y; } Flat__315; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__315) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__315) == 8);
FL_STATIC_ASSERT(offsetof(Flat__315, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__315, y) == 8);
typedef struct Mark__314 { Fix cost; Flat__315 at; int32_t from; int32_t by; } Mark__314; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mark__314) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Mark__314) == 8);
FL_STATIC_ASSERT(offsetof(Mark__314, cost) == 0);
FL_STATIC_ASSERT(offsetof(Mark__314, at) == 8);
FL_STATIC_ASSERT(offsetof(Mark__314, from) == 24);
FL_STATIC_ASSERT(offsetof(Mark__314, by) == 28);
typedef struct Answer__316 { Fix cost; int32_t rooms; int32_t visits; } Answer__316; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Answer__316) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Answer__316) == 8);
FL_STATIC_ASSERT(offsetof(Answer__316, cost) == 0);
FL_STATIC_ASSERT(offsetof(Answer__316, rooms) == 8);
FL_STATIC_ASSERT(offsetof(Answer__316, visits) == 12);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct Stop__317 { Float x; Float y; Float z; int32_t part; } Stop__317; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop__317) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop__317) == 8);
FL_STATIC_ASSERT(offsetof(Stop__317, x) == 0);
FL_STATIC_ASSERT(offsetof(Stop__317, y) == 8);
FL_STATIC_ASSERT(offsetof(Stop__317, z) == 16);
FL_STATIC_ASSERT(offsetof(Stop__317, part) == 24);
typedef struct Door__318 { Float line; Float low; Float high; Float y; int32_t owner; int32_t to; int32_t marks; int32_t push_low; int32_t push_high; } Door__318; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Door__318) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Door__318) == 8);
FL_STATIC_ASSERT(offsetof(Door__318, line) == 0);
FL_STATIC_ASSERT(offsetof(Door__318, low) == 8);
FL_STATIC_ASSERT(offsetof(Door__318, high) == 16);
FL_STATIC_ASSERT(offsetof(Door__318, y) == 24);
FL_STATIC_ASSERT(offsetof(Door__318, owner) == 32);
FL_STATIC_ASSERT(offsetof(Door__318, to) == 36);
FL_STATIC_ASSERT(offsetof(Door__318, marks) == 40);
FL_STATIC_ASSERT(offsetof(Door__318, push_low) == 44);
FL_STATIC_ASSERT(offsetof(Door__318, push_high) == 48);
typedef struct Hop__319 { Float x; Float y; Float z; Float to_x; Float to_y; Float to_z; Float cost; int32_t room; int32_t land; } Hop__319; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hop__319) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(Hop__319) == 8);
FL_STATIC_ASSERT(offsetof(Hop__319, x) == 0);
FL_STATIC_ASSERT(offsetof(Hop__319, y) == 8);
FL_STATIC_ASSERT(offsetof(Hop__319, z) == 16);
FL_STATIC_ASSERT(offsetof(Hop__319, to_x) == 24);
FL_STATIC_ASSERT(offsetof(Hop__319, to_y) == 32);
FL_STATIC_ASSERT(offsetof(Hop__319, to_z) == 40);
FL_STATIC_ASSERT(offsetof(Hop__319, cost) == 48);
FL_STATIC_ASSERT(offsetof(Hop__319, room) == 56);
FL_STATIC_ASSERT(offsetof(Hop__319, land) == 60);
typedef struct Flat__321 { Float x; Float y; } Flat__321; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__321) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__321) == 8);
FL_STATIC_ASSERT(offsetof(Flat__321, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__321, y) == 8);
typedef struct Mark__320 { Float cost; Flat__321 at; int32_t from; int32_t by; } Mark__320; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mark__320) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Mark__320) == 8);
FL_STATIC_ASSERT(offsetof(Mark__320, cost) == 0);
FL_STATIC_ASSERT(offsetof(Mark__320, at) == 8);
FL_STATIC_ASSERT(offsetof(Mark__320, from) == 24);
FL_STATIC_ASSERT(offsetof(Mark__320, by) == 28);
typedef struct Answer__322 { Float cost; int32_t rooms; int32_t visits; } Answer__322; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Answer__322) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Answer__322) == 8);
FL_STATIC_ASSERT(offsetof(Answer__322, cost) == 0);
FL_STATIC_ASSERT(offsetof(Answer__322, rooms) == 8);
FL_STATIC_ASSERT(offsetof(Answer__322, visits) == 12);
typedef struct Rect { int32_t x0; int32_t z0; int32_t x1; int32_t z1; int32_t span; } Rect; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Rect) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Rect) == 4);
FL_STATIC_ASSERT(offsetof(Rect, x0) == 0);
FL_STATIC_ASSERT(offsetof(Rect, z0) == 4);
FL_STATIC_ASSERT(offsetof(Rect, x1) == 8);
FL_STATIC_ASSERT(offsetof(Rect, z1) == 12);
FL_STATIC_ASSERT(offsetof(Rect, span) == 16);
typedef struct Way__323 { Fix y; int32_t room; int32_t owner; int32_t low; int32_t high; int32_t marks; int32_t push_low; int32_t push_high; } Way__323; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way__323) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Way__323) == 8);
FL_STATIC_ASSERT(offsetof(Way__323, y) == 0);
FL_STATIC_ASSERT(offsetof(Way__323, room) == 8);
FL_STATIC_ASSERT(offsetof(Way__323, owner) == 12);
FL_STATIC_ASSERT(offsetof(Way__323, low) == 16);
FL_STATIC_ASSERT(offsetof(Way__323, high) == 20);
FL_STATIC_ASSERT(offsetof(Way__323, marks) == 24);
FL_STATIC_ASSERT(offsetof(Way__323, push_low) == 28);
FL_STATIC_ASSERT(offsetof(Way__323, push_high) == 32);
typedef struct Way__324 { Float y; int32_t room; int32_t owner; int32_t low; int32_t high; int32_t marks; int32_t push_low; int32_t push_high; } Way__324; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way__324) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Way__324) == 8);
FL_STATIC_ASSERT(offsetof(Way__324, y) == 0);
FL_STATIC_ASSERT(offsetof(Way__324, room) == 8);
FL_STATIC_ASSERT(offsetof(Way__324, owner) == 12);
FL_STATIC_ASSERT(offsetof(Way__324, low) == 16);
FL_STATIC_ASSERT(offsetof(Way__324, high) == 20);
FL_STATIC_ASSERT(offsetof(Way__324, marks) == 24);
FL_STATIC_ASSERT(offsetof(Way__324, push_low) == 28);
FL_STATIC_ASSERT(offsetof(Way__324, push_high) == 32);
typedef struct Gate__325 { Flat__315 left; Flat__315 right; } Gate__325; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Gate__325) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Gate__325) == 8);
FL_STATIC_ASSERT(offsetof(Gate__325, left) == 0);
FL_STATIC_ASSERT(offsetof(Gate__325, right) == 16);
typedef struct Gate__326 { Flat__321 left; Flat__321 right; } Gate__326; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Gate__326) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Gate__326) == 8);
FL_STATIC_ASSERT(offsetof(Gate__326, left) == 0);
FL_STATIC_ASSERT(offsetof(Gate__326, right) == 16);
typedef struct Vertex { Vec3 at; Vec3 normal; float u; float v; } Vertex; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Vertex) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Vertex) == 4);
FL_STATIC_ASSERT(offsetof(Vertex, at) == 0);
FL_STATIC_ASSERT(offsetof(Vertex, normal) == 12);
FL_STATIC_ASSERT(offsetof(Vertex, u) == 24);
FL_STATIC_ASSERT(offsetof(Vertex, v) == 28);
typedef struct Style { float amount; float sharp; int32_t segments; int32_t convex; int32_t concave; Vec3 low; Vec3 high; } Style; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Style) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(Style) == 4);
FL_STATIC_ASSERT(offsetof(Style, amount) == 0);
FL_STATIC_ASSERT(offsetof(Style, sharp) == 4);
FL_STATIC_ASSERT(offsetof(Style, segments) == 8);
FL_STATIC_ASSERT(offsetof(Style, convex) == 12);
FL_STATIC_ASSERT(offsetof(Style, concave) == 16);
FL_STATIC_ASSERT(offsetof(Style, low) == 20);
FL_STATIC_ASSERT(offsetof(Style, high) == 32);
typedef struct Choice { Vec3 axis; float cosine; int32_t facing; int32_t inside; Vec3 low; Vec3 high; } Choice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Choice) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(Choice) == 4);
FL_STATIC_ASSERT(offsetof(Choice, axis) == 0);
FL_STATIC_ASSERT(offsetof(Choice, cosine) == 12);
FL_STATIC_ASSERT(offsetof(Choice, facing) == 16);
FL_STATIC_ASSERT(offsetof(Choice, inside) == 20);
FL_STATIC_ASSERT(offsetof(Choice, low) == 24);
FL_STATIC_ASSERT(offsetof(Choice, high) == 36);
typedef struct Laid { Vec3 at; Vec3 normal; int32_t source; } Laid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Laid) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Laid) == 4);
FL_STATIC_ASSERT(offsetof(Laid, at) == 0);
FL_STATIC_ASSERT(offsetof(Laid, normal) == 12);
FL_STATIC_ASSERT(offsetof(Laid, source) == 24);
typedef struct Pull { Vec3 along; float distance; float scale; int32_t fixed; } Pull; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Pull) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Pull) == 4);
FL_STATIC_ASSERT(offsetof(Pull, along) == 0);
FL_STATIC_ASSERT(offsetof(Pull, distance) == 12);
FL_STATIC_ASSERT(offsetof(Pull, scale) == 16);
FL_STATIC_ASSERT(offsetof(Pull, fixed) == 20);
typedef struct CurveStyle { int32_t kind; int32_t closed; int32_t flat; int32_t steps; float radius; float arc; Vec3 centre; int32_t mirrored; int32_t resample; float offset; int32_t moved; } CurveStyle; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CurveStyle) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(CurveStyle) == 4);
FL_STATIC_ASSERT(offsetof(CurveStyle, kind) == 0);
FL_STATIC_ASSERT(offsetof(CurveStyle, closed) == 4);
FL_STATIC_ASSERT(offsetof(CurveStyle, flat) == 8);
FL_STATIC_ASSERT(offsetof(CurveStyle, steps) == 12);
FL_STATIC_ASSERT(offsetof(CurveStyle, radius) == 16);
FL_STATIC_ASSERT(offsetof(CurveStyle, arc) == 20);
FL_STATIC_ASSERT(offsetof(CurveStyle, centre) == 24);
FL_STATIC_ASSERT(offsetof(CurveStyle, mirrored) == 36);
FL_STATIC_ASSERT(offsetof(CurveStyle, resample) == 40);
FL_STATIC_ASSERT(offsetof(CurveStyle, offset) == 44);
FL_STATIC_ASSERT(offsetof(CurveStyle, moved) == 48);
typedef struct Flat { float x; float y; } Flat; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat) == 4);
FL_STATIC_ASSERT(offsetof(Flat, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat, y) == 4);
typedef struct Sweep { float twist; Flat first; Flat last; Vec3 up; int32_t fixed; int32_t open_outline; int32_t closed_path; int32_t smooth; int32_t caps; } Sweep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Sweep) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(Sweep) == 4);
FL_STATIC_ASSERT(offsetof(Sweep, twist) == 0);
FL_STATIC_ASSERT(offsetof(Sweep, first) == 4);
FL_STATIC_ASSERT(offsetof(Sweep, last) == 12);
FL_STATIC_ASSERT(offsetof(Sweep, up) == 20);
FL_STATIC_ASSERT(offsetof(Sweep, fixed) == 32);
FL_STATIC_ASSERT(offsetof(Sweep, open_outline) == 36);
FL_STATIC_ASSERT(offsetof(Sweep, closed_path) == 40);
FL_STATIC_ASSERT(offsetof(Sweep, smooth) == 44);
FL_STATIC_ASSERT(offsetof(Sweep, caps) == 48);
typedef struct Section { Vec3 at; float x; float y; float z; float w; Flat size; int32_t points; } Section; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Section) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Section) == 4);
FL_STATIC_ASSERT(offsetof(Section, at) == 0);
FL_STATIC_ASSERT(offsetof(Section, x) == 12);
FL_STATIC_ASSERT(offsetof(Section, y) == 16);
FL_STATIC_ASSERT(offsetof(Section, z) == 20);
FL_STATIC_ASSERT(offsetof(Section, w) == 24);
FL_STATIC_ASSERT(offsetof(Section, size) == 28);
FL_STATIC_ASSERT(offsetof(Section, points) == 36);
typedef struct Loft { int32_t samples; int32_t steps; int32_t open_outline; int32_t smooth; int32_t caps; } Loft; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Loft) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Loft) == 4);
FL_STATIC_ASSERT(offsetof(Loft, samples) == 0);
FL_STATIC_ASSERT(offsetof(Loft, steps) == 4);
FL_STATIC_ASSERT(offsetof(Loft, open_outline) == 8);
FL_STATIC_ASSERT(offsetof(Loft, smooth) == 12);
FL_STATIC_ASSERT(offsetof(Loft, caps) == 16);
typedef struct Lathe { int32_t segments; float angle; int32_t full; int32_t open_outline; int32_t smooth; int32_t caps; } Lathe; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Lathe) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Lathe) == 4);
FL_STATIC_ASSERT(offsetof(Lathe, segments) == 0);
FL_STATIC_ASSERT(offsetof(Lathe, angle) == 4);
FL_STATIC_ASSERT(offsetof(Lathe, full) == 8);
FL_STATIC_ASSERT(offsetof(Lathe, open_outline) == 12);
FL_STATIC_ASSERT(offsetof(Lathe, smooth) == 16);
FL_STATIC_ASSERT(offsetof(Lathe, caps) == 20);
typedef struct Full { Vec3 at; Vec3 normal; float u; float v; Vec3 tangent; float hand; int32_t color; int32_t joints; int32_t weights; } Full; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Full) == 60);
FL_STATIC_ASSERT(FL_ALIGNOF(Full) == 4);
FL_STATIC_ASSERT(offsetof(Full, at) == 0);
FL_STATIC_ASSERT(offsetof(Full, normal) == 12);
FL_STATIC_ASSERT(offsetof(Full, u) == 24);
FL_STATIC_ASSERT(offsetof(Full, v) == 28);
FL_STATIC_ASSERT(offsetof(Full, tangent) == 32);
FL_STATIC_ASSERT(offsetof(Full, hand) == 44);
FL_STATIC_ASSERT(offsetof(Full, color) == 48);
FL_STATIC_ASSERT(offsetof(Full, joints) == 52);
FL_STATIC_ASSERT(offsetof(Full, weights) == 56);
typedef struct Copies { Vec3 step; int32_t mirror; } Copies; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Copies) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Copies) == 4);
FL_STATIC_ASSERT(offsetof(Copies, step) == 0);
FL_STATIC_ASSERT(offsetof(Copies, mirror) == 12);
typedef struct Turn { float x; float y; float z; float w; } Turn; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Turn) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Turn) == 4);
FL_STATIC_ASSERT(offsetof(Turn, x) == 0);
FL_STATIC_ASSERT(offsetof(Turn, y) == 4);
FL_STATIC_ASSERT(offsetof(Turn, z) == 8);
FL_STATIC_ASSERT(offsetof(Turn, w) == 12);
typedef struct Fit { int32_t kind; Vec3 at; Vec3 size; Turn turn; float radius; float half; float volume; } Fit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fit) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Fit) == 4);
FL_STATIC_ASSERT(offsetof(Fit, kind) == 0);
FL_STATIC_ASSERT(offsetof(Fit, at) == 4);
FL_STATIC_ASSERT(offsetof(Fit, size) == 16);
FL_STATIC_ASSERT(offsetof(Fit, turn) == 28);
FL_STATIC_ASSERT(offsetof(Fit, radius) == 44);
FL_STATIC_ASSERT(offsetof(Fit, half) == 48);
FL_STATIC_ASSERT(offsetof(Fit, volume) == 52);
typedef struct Rimmed { Flat point; Flat target; Flat before; Flat after; int32_t smooth; } Rimmed; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Rimmed) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(Rimmed) == 4);
FL_STATIC_ASSERT(offsetof(Rimmed, point) == 0);
FL_STATIC_ASSERT(offsetof(Rimmed, target) == 8);
FL_STATIC_ASSERT(offsetof(Rimmed, before) == 16);
FL_STATIC_ASSERT(offsetof(Rimmed, after) == 24);
FL_STATIC_ASSERT(offsetof(Rimmed, smooth) == 32);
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
typedef struct Layout { float size; float spacing; float leading; int32_t side; float tolerance; } Layout; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Layout) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Layout) == 4);
FL_STATIC_ASSERT(offsetof(Layout, size) == 0);
FL_STATIC_ASSERT(offsetof(Layout, spacing) == 4);
FL_STATIC_ASSERT(offsetof(Layout, leading) == 8);
FL_STATIC_ASSERT(offsetof(Layout, side) == 12);
FL_STATIC_ASSERT(offsetof(Layout, tolerance) == 16);
typedef struct Bounds { int32_t left; int32_t top; int32_t right; int32_t bottom; int32_t count; } Bounds; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Bounds) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Bounds) == 4);
FL_STATIC_ASSERT(offsetof(Bounds, left) == 0);
FL_STATIC_ASSERT(offsetof(Bounds, top) == 4);
FL_STATIC_ASSERT(offsetof(Bounds, right) == 8);
FL_STATIC_ASSERT(offsetof(Bounds, bottom) == 12);
FL_STATIC_ASSERT(offsetof(Bounds, count) == 16);
typedef struct Turned { double radius; double height; } Turned; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Turned) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Turned) == 8);
FL_STATIC_ASSERT(offsetof(Turned, radius) == 0);
FL_STATIC_ASSERT(offsetof(Turned, height) == 8);
typedef struct Corners { int32_t a; int32_t b; int32_t c; } Corners; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Corners) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Corners) == 4);
FL_STATIC_ASSERT(offsetof(Corners, a) == 0);
FL_STATIC_ASSERT(offsetof(Corners, b) == 4);
FL_STATIC_ASSERT(offsetof(Corners, c) == 8);
typedef struct Dot { int32_t x; int32_t y; } Dot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Dot) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Dot) == 4);
FL_STATIC_ASSERT(offsetof(Dot, x) == 0);
FL_STATIC_ASSERT(offsetof(Dot, y) == 4);
typedef struct Cell { int32_t a; int32_t b; int32_t c; int32_t d; int32_t na; int32_t nb; int32_t nc; int32_t nd; } Cell; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Cell) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Cell) == 4);
FL_STATIC_ASSERT(offsetof(Cell, a) == 0);
FL_STATIC_ASSERT(offsetof(Cell, b) == 4);
FL_STATIC_ASSERT(offsetof(Cell, c) == 8);
FL_STATIC_ASSERT(offsetof(Cell, d) == 12);
FL_STATIC_ASSERT(offsetof(Cell, na) == 16);
FL_STATIC_ASSERT(offsetof(Cell, nb) == 20);
FL_STATIC_ASSERT(offsetof(Cell, nc) == 24);
FL_STATIC_ASSERT(offsetof(Cell, nd) == 28);
typedef struct Found { int32_t inside; int32_t cell; int32_t a; int32_t b; int32_t c; int32_t d; float wa; float wb; float wc; float wd; float distance; int32_t steps; } Found; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Found) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(Found) == 4);
FL_STATIC_ASSERT(offsetof(Found, inside) == 0);
FL_STATIC_ASSERT(offsetof(Found, cell) == 4);
FL_STATIC_ASSERT(offsetof(Found, a) == 8);
FL_STATIC_ASSERT(offsetof(Found, b) == 12);
FL_STATIC_ASSERT(offsetof(Found, c) == 16);
FL_STATIC_ASSERT(offsetof(Found, d) == 20);
FL_STATIC_ASSERT(offsetof(Found, wa) == 24);
FL_STATIC_ASSERT(offsetof(Found, wb) == 28);
FL_STATIC_ASSERT(offsetof(Found, wc) == 32);
FL_STATIC_ASSERT(offsetof(Found, wd) == 36);
FL_STATIC_ASSERT(offsetof(Found, distance) == 40);
FL_STATIC_ASSERT(offsetof(Found, steps) == 44);
typedef struct Side { int32_t cell; int32_t slot; } Side; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Side) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Side) == 4);
FL_STATIC_ASSERT(offsetof(Side, cell) == 0);
FL_STATIC_ASSERT(offsetof(Side, slot) == 4);
typedef struct noise_Vec { int64_t x; int64_t y; int64_t z; } noise_Vec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(noise_Vec) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(noise_Vec) == 8);
FL_STATIC_ASSERT(offsetof(noise_Vec, x) == 0);
FL_STATIC_ASSERT(offsetof(noise_Vec, y) == 8);
FL_STATIC_ASSERT(offsetof(noise_Vec, z) == 16);
typedef struct Huge { uint64_t digits; int64_t exponent; bool negative; } Huge; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Huge) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Huge) == 8);
FL_STATIC_ASSERT(offsetof(Huge, digits) == 0);
FL_STATIC_ASSERT(offsetof(Huge, exponent) == 8);
FL_STATIC_ASSERT(offsetof(Huge, negative) == 16);
typedef struct Layer { float from; float to; float duration; float attack; float release; float volume; float duty; float shake_rate; float shake_depth; float lowpass; int32_t crush; float delay; Wave wave; } Layer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Layer) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(Layer) == 4);
FL_STATIC_ASSERT(offsetof(Layer, from) == 0);
FL_STATIC_ASSERT(offsetof(Layer, to) == 4);
FL_STATIC_ASSERT(offsetof(Layer, duration) == 8);
FL_STATIC_ASSERT(offsetof(Layer, attack) == 12);
FL_STATIC_ASSERT(offsetof(Layer, release) == 16);
FL_STATIC_ASSERT(offsetof(Layer, volume) == 20);
FL_STATIC_ASSERT(offsetof(Layer, duty) == 24);
FL_STATIC_ASSERT(offsetof(Layer, shake_rate) == 28);
FL_STATIC_ASSERT(offsetof(Layer, shake_depth) == 32);
FL_STATIC_ASSERT(offsetof(Layer, lowpass) == 36);
FL_STATIC_ASSERT(offsetof(Layer, crush) == 40);
FL_STATIC_ASSERT(offsetof(Layer, delay) == 44);
FL_STATIC_ASSERT(offsetof(Layer, wave) == 48);
typedef struct Instrument { uint32_t parts; uint32_t odd_only; float rolloff; float noise; float attack; float decay; float sustain; float release; float drop; float drop_time; float shake_rate; float shake_depth; float volume; } Instrument; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Instrument) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(Instrument) == 4);
FL_STATIC_ASSERT(offsetof(Instrument, parts) == 0);
FL_STATIC_ASSERT(offsetof(Instrument, odd_only) == 4);
FL_STATIC_ASSERT(offsetof(Instrument, rolloff) == 8);
FL_STATIC_ASSERT(offsetof(Instrument, noise) == 12);
FL_STATIC_ASSERT(offsetof(Instrument, attack) == 16);
FL_STATIC_ASSERT(offsetof(Instrument, decay) == 20);
FL_STATIC_ASSERT(offsetof(Instrument, sustain) == 24);
FL_STATIC_ASSERT(offsetof(Instrument, release) == 28);
FL_STATIC_ASSERT(offsetof(Instrument, drop) == 32);
FL_STATIC_ASSERT(offsetof(Instrument, drop_time) == 36);
FL_STATIC_ASSERT(offsetof(Instrument, shake_rate) == 40);
FL_STATIC_ASSERT(offsetof(Instrument, shake_depth) == 44);
FL_STATIC_ASSERT(offsetof(Instrument, volume) == 48);
typedef struct Note { uint32_t start; uint32_t gate; uint32_t instrument; uint32_t seed; float freq; float velocity; float pan; } Note; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Note) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Note) == 4);
FL_STATIC_ASSERT(offsetof(Note, start) == 0);
FL_STATIC_ASSERT(offsetof(Note, gate) == 4);
FL_STATIC_ASSERT(offsetof(Note, instrument) == 8);
FL_STATIC_ASSERT(offsetof(Note, seed) == 12);
FL_STATIC_ASSERT(offsetof(Note, freq) == 16);
FL_STATIC_ASSERT(offsetof(Note, velocity) == 20);
FL_STATIC_ASSERT(offsetof(Note, pan) == 24);
typedef struct Numbers { float pace; int32_t beats; int32_t bars; int32_t root; float swing; int32_t known; bool drums; } Numbers; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Numbers) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Numbers) == 4);
FL_STATIC_ASSERT(offsetof(Numbers, pace) == 0);
FL_STATIC_ASSERT(offsetof(Numbers, beats) == 4);
FL_STATIC_ASSERT(offsetof(Numbers, bars) == 8);
FL_STATIC_ASSERT(offsetof(Numbers, root) == 12);
FL_STATIC_ASSERT(offsetof(Numbers, swing) == 16);
FL_STATIC_ASSERT(offsetof(Numbers, known) == 20);
FL_STATIC_ASSERT(offsetof(Numbers, drums) == 24);
typedef struct StemSize { float intensity; int32_t tools; int32_t notes; } StemSize; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StemSize) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(StemSize) == 4);
FL_STATIC_ASSERT(offsetof(StemSize, intensity) == 0);
FL_STATIC_ASSERT(offsetof(StemSize, tools) == 4);
FL_STATIC_ASSERT(offsetof(StemSize, notes) == 8);
typedef struct Bin { float noise; float smooth; float gain; float ratio; } Bin; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Bin) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Bin) == 4);
FL_STATIC_ASSERT(offsetof(Bin, noise) == 0);
FL_STATIC_ASSERT(offsetof(Bin, smooth) == 4);
FL_STATIC_ASSERT(offsetof(Bin, gain) == 8);
FL_STATIC_ASSERT(offsetof(Bin, ratio) == 12);
typedef struct Quiet { float strength; float keep; float smooth; float rise; float bias; float floor; int32_t fill; } Quiet; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Quiet) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Quiet) == 4);
FL_STATIC_ASSERT(offsetof(Quiet, strength) == 0);
FL_STATIC_ASSERT(offsetof(Quiet, keep) == 4);
FL_STATIC_ASSERT(offsetof(Quiet, smooth) == 8);
FL_STATIC_ASSERT(offsetof(Quiet, rise) == 12);
FL_STATIC_ASSERT(offsetof(Quiet, bias) == 16);
FL_STATIC_ASSERT(offsetof(Quiet, floor) == 20);
FL_STATIC_ASSERT(offsetof(Quiet, fill) == 24);
typedef struct Chain { float rumble_x; float rumble_y; float threshold; int32_t attack; int32_t hangover; float background; float level; int32_t run; int32_t hang; float target; float most; float least; float slew; float limit; float gain; bool open; bool known; bool cut_rumble; bool cut_noise; bool even; } Chain; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Chain) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(Chain) == 4);
FL_STATIC_ASSERT(offsetof(Chain, rumble_x) == 0);
FL_STATIC_ASSERT(offsetof(Chain, rumble_y) == 4);
FL_STATIC_ASSERT(offsetof(Chain, threshold) == 8);
FL_STATIC_ASSERT(offsetof(Chain, attack) == 12);
FL_STATIC_ASSERT(offsetof(Chain, hangover) == 16);
FL_STATIC_ASSERT(offsetof(Chain, background) == 20);
FL_STATIC_ASSERT(offsetof(Chain, level) == 24);
FL_STATIC_ASSERT(offsetof(Chain, run) == 28);
FL_STATIC_ASSERT(offsetof(Chain, hang) == 32);
FL_STATIC_ASSERT(offsetof(Chain, target) == 36);
FL_STATIC_ASSERT(offsetof(Chain, most) == 40);
FL_STATIC_ASSERT(offsetof(Chain, least) == 44);
FL_STATIC_ASSERT(offsetof(Chain, slew) == 48);
FL_STATIC_ASSERT(offsetof(Chain, limit) == 52);
FL_STATIC_ASSERT(offsetof(Chain, gain) == 56);
FL_STATIC_ASSERT(offsetof(Chain, open) == 60);
FL_STATIC_ASSERT(offsetof(Chain, known) == 61);
FL_STATIC_ASSERT(offsetof(Chain, cut_rumble) == 62);
FL_STATIC_ASSERT(offsetof(Chain, cut_noise) == 63);
FL_STATIC_ASSERT(offsetof(Chain, even) == 64);
typedef struct PacketHead { uint32_t speaker; uint16_t seq; uint16_t size; uint8_t channel; uint8_t flags; } PacketHead; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PacketHead) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(PacketHead) == 4);
FL_STATIC_ASSERT(offsetof(PacketHead, speaker) == 0);
FL_STATIC_ASSERT(offsetof(PacketHead, seq) == 4);
FL_STATIC_ASSERT(offsetof(PacketHead, size) == 6);
FL_STATIC_ASSERT(offsetof(PacketHead, channel) == 8);
FL_STATIC_ASSERT(offsetof(PacketHead, flags) == 9);
typedef struct JitterBuffer { int64_t last_ms; float jitter; int32_t least; int32_t most; int32_t missing; int32_t boost; int32_t calm; int32_t next; int32_t first; int32_t last; bool playing; bool has_first; bool has_last; } JitterBuffer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(JitterBuffer) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(JitterBuffer) == 8);
FL_STATIC_ASSERT(offsetof(JitterBuffer, last_ms) == 0);
FL_STATIC_ASSERT(offsetof(JitterBuffer, jitter) == 8);
FL_STATIC_ASSERT(offsetof(JitterBuffer, least) == 12);
FL_STATIC_ASSERT(offsetof(JitterBuffer, most) == 16);
FL_STATIC_ASSERT(offsetof(JitterBuffer, missing) == 20);
FL_STATIC_ASSERT(offsetof(JitterBuffer, boost) == 24);
FL_STATIC_ASSERT(offsetof(JitterBuffer, calm) == 28);
FL_STATIC_ASSERT(offsetof(JitterBuffer, next) == 32);
FL_STATIC_ASSERT(offsetof(JitterBuffer, first) == 36);
FL_STATIC_ASSERT(offsetof(JitterBuffer, last) == 40);
FL_STATIC_ASSERT(offsetof(JitterBuffer, playing) == 44);
FL_STATIC_ASSERT(offsetof(JitterBuffer, has_first) == 45);
FL_STATIC_ASSERT(offsetof(JitterBuffer, has_last) == 46);
typedef struct JitterSlot { uint16_t seq; uint16_t size; uint8_t flags; bool full; } JitterSlot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(JitterSlot) == 6);
FL_STATIC_ASSERT(FL_ALIGNOF(JitterSlot) == 2);
FL_STATIC_ASSERT(offsetof(JitterSlot, seq) == 0);
FL_STATIC_ASSERT(offsetof(JitterSlot, size) == 2);
FL_STATIC_ASSERT(offsetof(JitterSlot, flags) == 4);
FL_STATIC_ASSERT(offsetof(JitterSlot, full) == 5);
typedef struct JitterCounts { uint32_t received; uint32_t decoded; uint32_t fec; uint32_t concealed; uint32_t late; uint32_t twice; uint32_t dropped; uint32_t spurts; uint32_t held; float jitter; int32_t target; int32_t queued; } JitterCounts; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(JitterCounts) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(JitterCounts) == 4);
FL_STATIC_ASSERT(offsetof(JitterCounts, received) == 0);
FL_STATIC_ASSERT(offsetof(JitterCounts, decoded) == 4);
FL_STATIC_ASSERT(offsetof(JitterCounts, fec) == 8);
FL_STATIC_ASSERT(offsetof(JitterCounts, concealed) == 12);
FL_STATIC_ASSERT(offsetof(JitterCounts, late) == 16);
FL_STATIC_ASSERT(offsetof(JitterCounts, twice) == 20);
FL_STATIC_ASSERT(offsetof(JitterCounts, dropped) == 24);
FL_STATIC_ASSERT(offsetof(JitterCounts, spurts) == 28);
FL_STATIC_ASSERT(offsetof(JitterCounts, held) == 32);
FL_STATIC_ASSERT(offsetof(JitterCounts, jitter) == 36);
FL_STATIC_ASSERT(offsetof(JitterCounts, target) == 40);
FL_STATIC_ASSERT(offsetof(JitterCounts, queued) == 44);
typedef struct JitterStep { int32_t slot; FrameKind kind; } JitterStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(JitterStep) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(JitterStep) == 4);
FL_STATIC_ASSERT(offsetof(JitterStep, slot) == 0);
FL_STATIC_ASSERT(offsetof(JitterStep, kind) == 4);
typedef struct RelayRules { float radius; uint32_t rate; uint32_t burst; bool watchers_talk; bool watchers_hear; } RelayRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RelayRules) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(RelayRules) == 4);
FL_STATIC_ASSERT(offsetof(RelayRules, radius) == 0);
FL_STATIC_ASSERT(offsetof(RelayRules, rate) == 4);
FL_STATIC_ASSERT(offsetof(RelayRules, burst) == 8);
FL_STATIC_ASSERT(offsetof(RelayRules, watchers_talk) == 12);
FL_STATIC_ASSERT(offsetof(RelayRules, watchers_hear) == 13);
typedef struct RelayMember { double tokens; int64_t refilled; uint32_t id; uint32_t group; uint32_t whisper; float x; float y; float z; uint8_t team; bool watches; bool silenced; bool placed; bool primed; } RelayMember; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RelayMember) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(RelayMember) == 8);
FL_STATIC_ASSERT(offsetof(RelayMember, tokens) == 0);
FL_STATIC_ASSERT(offsetof(RelayMember, refilled) == 8);
FL_STATIC_ASSERT(offsetof(RelayMember, id) == 16);
FL_STATIC_ASSERT(offsetof(RelayMember, group) == 20);
FL_STATIC_ASSERT(offsetof(RelayMember, whisper) == 24);
FL_STATIC_ASSERT(offsetof(RelayMember, x) == 28);
FL_STATIC_ASSERT(offsetof(RelayMember, y) == 32);
FL_STATIC_ASSERT(offsetof(RelayMember, z) == 36);
FL_STATIC_ASSERT(offsetof(RelayMember, team) == 40);
FL_STATIC_ASSERT(offsetof(RelayMember, watches) == 41);
FL_STATIC_ASSERT(offsetof(RelayMember, silenced) == 42);
FL_STATIC_ASSERT(offsetof(RelayMember, placed) == 43);
FL_STATIC_ASSERT(offsetof(RelayMember, primed) == 44);
typedef struct RelayTraffic { int64_t received; int64_t forwarded; int64_t malformed; int64_t limited; int64_t refused; int64_t unknown; } RelayTraffic; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RelayTraffic) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(RelayTraffic) == 8);
FL_STATIC_ASSERT(offsetof(RelayTraffic, received) == 0);
FL_STATIC_ASSERT(offsetof(RelayTraffic, forwarded) == 8);
FL_STATIC_ASSERT(offsetof(RelayTraffic, malformed) == 16);
FL_STATIC_ASSERT(offsetof(RelayTraffic, limited) == 24);
FL_STATIC_ASSERT(offsetof(RelayTraffic, refused) == 32);
FL_STATIC_ASSERT(offsetof(RelayTraffic, unknown) == 40);
typedef struct CodedPicture { int32_t width; int32_t height; int32_t coded_width; int32_t coded_height; int32_t profile; int32_t level; int32_t chroma; int32_t depth; int32_t primaries; int32_t transfer; int32_t matrix; bool coloured; bool full; } CodedPicture; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CodedPicture) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CodedPicture) == 4);
FL_STATIC_ASSERT(offsetof(CodedPicture, width) == 0);
FL_STATIC_ASSERT(offsetof(CodedPicture, height) == 4);
FL_STATIC_ASSERT(offsetof(CodedPicture, coded_width) == 8);
FL_STATIC_ASSERT(offsetof(CodedPicture, coded_height) == 12);
FL_STATIC_ASSERT(offsetof(CodedPicture, profile) == 16);
FL_STATIC_ASSERT(offsetof(CodedPicture, level) == 20);
FL_STATIC_ASSERT(offsetof(CodedPicture, chroma) == 24);
FL_STATIC_ASSERT(offsetof(CodedPicture, depth) == 28);
FL_STATIC_ASSERT(offsetof(CodedPicture, primaries) == 32);
FL_STATIC_ASSERT(offsetof(CodedPicture, transfer) == 36);
FL_STATIC_ASSERT(offsetof(CodedPicture, matrix) == 40);
FL_STATIC_ASSERT(offsetof(CodedPicture, coloured) == 44);
FL_STATIC_ASSERT(offsetof(CodedPicture, full) == 45);
typedef struct AacSound { int32_t kind; int32_t rate; int32_t channels; } AacSound; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AacSound) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(AacSound) == 4);
FL_STATIC_ASSERT(offsetof(AacSound, kind) == 0);
FL_STATIC_ASSERT(offsetof(AacSound, rate) == 4);
FL_STATIC_ASSERT(offsetof(AacSound, channels) == 8);
typedef struct MovieSample { int64_t offset; int64_t dts; int64_t pts; uint32_t size; uint32_t duration; bool sync; } MovieSample; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MovieSample) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(MovieSample) == 8);
FL_STATIC_ASSERT(offsetof(MovieSample, offset) == 0);
FL_STATIC_ASSERT(offsetof(MovieSample, dts) == 8);
FL_STATIC_ASSERT(offsetof(MovieSample, pts) == 16);
FL_STATIC_ASSERT(offsetof(MovieSample, size) == 24);
FL_STATIC_ASSERT(offsetof(MovieSample, duration) == 28);
FL_STATIC_ASSERT(offsetof(MovieSample, sync) == 32);
typedef struct MovieHead { int64_t duration; uint32_t timescale; int32_t tracks; bool good; } MovieHead; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MovieHead) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(MovieHead) == 8);
FL_STATIC_ASSERT(offsetof(MovieHead, duration) == 0);
FL_STATIC_ASSERT(offsetof(MovieHead, timescale) == 8);
FL_STATIC_ASSERT(offsetof(MovieHead, tracks) == 12);
FL_STATIC_ASSERT(offsetof(MovieHead, good) == 16);
typedef struct MovieTrack { int64_t duration; int64_t shift; uint32_t id; uint32_t four; uint32_t timescale; uint32_t rate; int32_t turned; int32_t config; int32_t config_size; int32_t samples; uint16_t width; uint16_t height; uint16_t channels; uint16_t bits; MovieKind kind; MovieCodec codec; } MovieTrack; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MovieTrack) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(MovieTrack) == 8);
FL_STATIC_ASSERT(offsetof(MovieTrack, duration) == 0);
FL_STATIC_ASSERT(offsetof(MovieTrack, shift) == 8);
FL_STATIC_ASSERT(offsetof(MovieTrack, id) == 16);
FL_STATIC_ASSERT(offsetof(MovieTrack, four) == 20);
FL_STATIC_ASSERT(offsetof(MovieTrack, timescale) == 24);
FL_STATIC_ASSERT(offsetof(MovieTrack, rate) == 28);
FL_STATIC_ASSERT(offsetof(MovieTrack, turned) == 32);
FL_STATIC_ASSERT(offsetof(MovieTrack, config) == 36);
FL_STATIC_ASSERT(offsetof(MovieTrack, config_size) == 40);
FL_STATIC_ASSERT(offsetof(MovieTrack, samples) == 44);
FL_STATIC_ASSERT(offsetof(MovieTrack, width) == 48);
FL_STATIC_ASSERT(offsetof(MovieTrack, height) == 50);
FL_STATIC_ASSERT(offsetof(MovieTrack, channels) == 52);
FL_STATIC_ASSERT(offsetof(MovieTrack, bits) == 54);
FL_STATIC_ASSERT(offsetof(MovieTrack, kind) == 56);
FL_STATIC_ASSERT(offsetof(MovieTrack, codec) == 57);
typedef struct MovieOut { int64_t next; uint32_t start; uint32_t timescale; uint32_t rate; int32_t turned; uint16_t width; uint16_t height; uint16_t channels; MovieKind kind; MovieCodec codec; bool shifted; bool all_keys; } MovieOut; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MovieOut) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(MovieOut) == 8);
FL_STATIC_ASSERT(offsetof(MovieOut, next) == 0);
FL_STATIC_ASSERT(offsetof(MovieOut, start) == 8);
FL_STATIC_ASSERT(offsetof(MovieOut, timescale) == 12);
FL_STATIC_ASSERT(offsetof(MovieOut, rate) == 16);
FL_STATIC_ASSERT(offsetof(MovieOut, turned) == 20);
FL_STATIC_ASSERT(offsetof(MovieOut, width) == 24);
FL_STATIC_ASSERT(offsetof(MovieOut, height) == 26);
FL_STATIC_ASSERT(offsetof(MovieOut, channels) == 28);
FL_STATIC_ASSERT(offsetof(MovieOut, kind) == 30);
FL_STATIC_ASSERT(offsetof(MovieOut, codec) == 31);
FL_STATIC_ASSERT(offsetof(MovieOut, shifted) == 32);
FL_STATIC_ASSERT(offsetof(MovieOut, all_keys) == 33);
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
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_decimate_Point
#define FL_TYPE_fl_arr_decimate_Point
typedef struct { decimate_Point *ptr; int64_t len; } fl_arr_decimate_Point;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_decimate_Point) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_unwrap_Point
#define FL_TYPE_fl_arr_unwrap_Point
typedef struct { unwrap_Point *ptr; int64_t len; } fl_arr_unwrap_Point;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_unwrap_Point) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_unwrap_Vec
#define FL_TYPE_fl_arr_unwrap_Vec
typedef struct { unwrap_Vec *ptr; int64_t len; } fl_arr_unwrap_Vec;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_unwrap_Vec) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_geodesic_Point
#define FL_TYPE_fl_arr_geodesic_Point
typedef struct { geodesic_Point *ptr; int64_t len; } fl_arr_geodesic_Point;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_geodesic_Point) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Corner
#define FL_TYPE_fl_arr_Corner
typedef struct { Corner *ptr; int64_t len; } fl_arr_Corner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Corner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Rim
#define FL_TYPE_fl_arr_Rim
typedef struct { Rim *ptr; int64_t len; } fl_arr_Rim;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Rim) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Spot
#define FL_TYPE_fl_arr_Spot
typedef struct { Spot *ptr; int64_t len; } fl_arr_Spot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Spot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Place
#define FL_TYPE_fl_arr_Place
typedef struct { Place *ptr; int64_t len; } fl_arr_Place;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Place) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Face
#define FL_TYPE_fl_arr_Face
typedef struct { Face *ptr; int64_t len; } fl_arr_Face;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Face) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Zone
#define FL_TYPE_fl_arr_Zone
typedef struct { Zone *ptr; int64_t len; } fl_arr_Zone;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Zone) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Stop__311
#define FL_TYPE_fl_arr_Stop__311
typedef struct { Stop__311 *ptr; int64_t len; } fl_arr_Stop__311;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop__311) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Room
#define FL_TYPE_fl_arr_Room
typedef struct { Room *ptr; int64_t len; } fl_arr_Room;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Room) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Door__312
#define FL_TYPE_fl_arr_Door__312
typedef struct { Door__312 *ptr; int64_t len; } fl_arr_Door__312;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Door__312) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Hop__313
#define FL_TYPE_fl_arr_Hop__313
typedef struct { Hop__313 *ptr; int64_t len; } fl_arr_Hop__313;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Hop__313) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mark__314
#define FL_TYPE_fl_arr_Mark__314
typedef struct { Mark__314 *ptr; int64_t len; } fl_arr_Mark__314;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mark__314) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Answer__316
#define FL_TYPE_fl_arr_Answer__316
typedef struct { Answer__316 *ptr; int64_t len; } fl_arr_Answer__316;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Answer__316) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Stop__317
#define FL_TYPE_fl_arr_Stop__317
typedef struct { Stop__317 *ptr; int64_t len; } fl_arr_Stop__317;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop__317) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Door__318
#define FL_TYPE_fl_arr_Door__318
typedef struct { Door__318 *ptr; int64_t len; } fl_arr_Door__318;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Door__318) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Hop__319
#define FL_TYPE_fl_arr_Hop__319
typedef struct { Hop__319 *ptr; int64_t len; } fl_arr_Hop__319;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Hop__319) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mark__320
#define FL_TYPE_fl_arr_Mark__320
typedef struct { Mark__320 *ptr; int64_t len; } fl_arr_Mark__320;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mark__320) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Answer__322
#define FL_TYPE_fl_arr_Answer__322
typedef struct { Answer__322 *ptr; int64_t len; } fl_arr_Answer__322;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Answer__322) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Rect
#define FL_TYPE_fl_arr_Rect
typedef struct { Rect *ptr; int64_t len; } fl_arr_Rect;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Rect) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int_int_int_int_int__bool
#define FL_TYPE_fl_fn_int_int_int_int_int_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t); void *ctx; } fl_fn_int_int_int_int_int_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_int_int_int_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_Way__323
#define FL_TYPE_fl_arr_Way__323
typedef struct { Way__323 *ptr; int64_t len; } fl_arr_Way__323;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Way__323) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Way__324
#define FL_TYPE_fl_arr_Way__324
typedef struct { Way__324 *ptr; int64_t len; } fl_arr_Way__324;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Way__324) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Gate__325
#define FL_TYPE_fl_arr_Gate__325
typedef struct { Gate__325 *ptr; int64_t len; } fl_arr_Gate__325;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Gate__325) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Gate__326
#define FL_TYPE_fl_arr_Gate__326
typedef struct { Gate__326 *ptr; int64_t len; } fl_arr_Gate__326;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Gate__326) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Vertex
#define FL_TYPE_fl_arr_Vertex
typedef struct { Vertex *ptr; int64_t len; } fl_arr_Vertex;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Vertex) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Vec3
#define FL_TYPE_fl_arr_Vec3
typedef struct { Vec3 *ptr; int64_t len; } fl_arr_Vec3;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Vec3) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Laid
#define FL_TYPE_fl_arr_Laid
typedef struct { Laid *ptr; int64_t len; } fl_arr_Laid;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Laid) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Flat
#define FL_TYPE_fl_arr_Flat
typedef struct { Flat *ptr; int64_t len; } fl_arr_Flat;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Section
#define FL_TYPE_fl_arr_Section
typedef struct { Section *ptr; int64_t len; } fl_arr_Section;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Section) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Full
#define FL_TYPE_fl_arr_Full
typedef struct { Full *ptr; int64_t len; } fl_arr_Full;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Full) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Rimmed
#define FL_TYPE_fl_arr_Rimmed
typedef struct { Rimmed *ptr; int64_t len; } fl_arr_Rimmed;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Rimmed) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Turned
#define FL_TYPE_fl_arr_Turned
typedef struct { Turned *ptr; int64_t len; } fl_arr_Turned;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Turned) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Corners
#define FL_TYPE_fl_arr_Corners
typedef struct { Corners *ptr; int64_t len; } fl_arr_Corners;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Corners) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Dot
#define FL_TYPE_fl_arr_Dot
typedef struct { Dot *ptr; int64_t len; } fl_arr_Dot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Dot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Cell
#define FL_TYPE_fl_arr_Cell
typedef struct { Cell *ptr; int64_t len; } fl_arr_Cell;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Cell) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Side
#define FL_TYPE_fl_arr_Side
typedef struct { Side *ptr; int64_t len; } fl_arr_Side;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Side) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_bool
#define FL_TYPE_fl_arr_bool
typedef struct { bool *ptr; int64_t len; } fl_arr_bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_bool) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u32
#define FL_TYPE_fl_arr_u32
typedef struct { uint32_t *ptr; int64_t len; } fl_arr_u32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_noise_Vec
#define FL_TYPE_fl_arr_noise_Vec
typedef struct { noise_Vec *ptr; int64_t len; } fl_arr_noise_Vec;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_noise_Vec) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_Fix_Fix__Fix
#define FL_TYPE_fl_fn_Fix_Fix__Fix
typedef struct { Fix (*fn)(void *ctx, Fix, Fix); void *ctx; } fl_fn_Fix_Fix__Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_Fix_Fix__Fix) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_Float_Float__Float
#define FL_TYPE_fl_fn_Float_Float__Float
typedef struct { Float (*fn)(void *ctx, Float, Float); void *ctx; } fl_fn_Float_Float__Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_Float_Float__Float) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32__f32
#define FL_TYPE_fl_fn_f32_f32__f32
typedef struct { float (*fn)(void *ctx, float, float); void *ctx; } fl_fn_f32_f32__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_f32_f32_f32__int
#define FL_TYPE_fl_fn_int_f32_f32_f32__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, float, float, float); void *ctx; } fl_fn_int_f32_f32_f32__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_f32_f32_f32__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__f32
#define FL_TYPE_fl_fn_int__f32
typedef struct { float (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_Fix__void
#define FL_TYPE_fl_fn_Fix__void
typedef struct { void (*fn)(void *ctx, Fix); void *ctx; } fl_fn_Fix__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_Fix__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_Float__void
#define FL_TYPE_fl_fn_Float__void
typedef struct { void (*fn)(void *ctx, Float); void *ctx; } fl_fn_Float__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_Float__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_i16
#define FL_TYPE_fl_arr_i16
typedef struct { int16_t *ptr; int64_t len; } fl_arr_i16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Layer
#define FL_TYPE_fl_arr_Layer
typedef struct { Layer *ptr; int64_t len; } fl_arr_Layer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Layer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Instrument
#define FL_TYPE_fl_arr_Instrument
typedef struct { Instrument *ptr; int64_t len; } fl_arr_Instrument;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Instrument) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Note
#define FL_TYPE_fl_arr_Note
typedef struct { Note *ptr; int64_t len; } fl_arr_Note;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Note) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Numbers
#define FL_TYPE_fl_arr_Numbers
typedef struct { Numbers *ptr; int64_t len; } fl_arr_Numbers;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Numbers) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StemSize
#define FL_TYPE_fl_arr_StemSize
typedef struct { StemSize *ptr; int64_t len; } fl_arr_StemSize;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StemSize) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Bin
#define FL_TYPE_fl_arr_Bin
typedef struct { Bin *ptr; int64_t len; } fl_arr_Bin;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Bin) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Quiet
#define FL_TYPE_fl_arr_Quiet
typedef struct { Quiet *ptr; int64_t len; } fl_arr_Quiet;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Quiet) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Chain
#define FL_TYPE_fl_arr_Chain
typedef struct { Chain *ptr; int64_t len; } fl_arr_Chain;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Chain) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PacketHead
#define FL_TYPE_fl_arr_PacketHead
typedef struct { PacketHead *ptr; int64_t len; } fl_arr_PacketHead;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PacketHead) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_JitterBuffer
#define FL_TYPE_fl_arr_JitterBuffer
typedef struct { JitterBuffer *ptr; int64_t len; } fl_arr_JitterBuffer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_JitterBuffer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_JitterSlot
#define FL_TYPE_fl_arr_JitterSlot
typedef struct { JitterSlot *ptr; int64_t len; } fl_arr_JitterSlot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_JitterSlot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_JitterCounts
#define FL_TYPE_fl_arr_JitterCounts
typedef struct { JitterCounts *ptr; int64_t len; } fl_arr_JitterCounts;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_JitterCounts) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RelayRules
#define FL_TYPE_fl_arr_RelayRules
typedef struct { RelayRules *ptr; int64_t len; } fl_arr_RelayRules;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RelayRules) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RelayMember
#define FL_TYPE_fl_arr_RelayMember
typedef struct { RelayMember *ptr; int64_t len; } fl_arr_RelayMember;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RelayMember) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RelayTraffic
#define FL_TYPE_fl_arr_RelayTraffic
typedef struct { RelayTraffic *ptr; int64_t len; } fl_arr_RelayTraffic;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RelayTraffic) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CodedPicture
#define FL_TYPE_fl_arr_CodedPicture
typedef struct { CodedPicture *ptr; int64_t len; } fl_arr_CodedPicture;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CodedPicture) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AacSound
#define FL_TYPE_fl_arr_AacSound
typedef struct { AacSound *ptr; int64_t len; } fl_arr_AacSound;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AacSound) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MovieSample
#define FL_TYPE_fl_arr_MovieSample
typedef struct { MovieSample *ptr; int64_t len; } fl_arr_MovieSample;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MovieSample) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MovieHead
#define FL_TYPE_fl_arr_MovieHead
typedef struct { MovieHead *ptr; int64_t len; } fl_arr_MovieHead;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MovieHead) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MovieTrack
#define FL_TYPE_fl_arr_MovieTrack
typedef struct { MovieTrack *ptr; int64_t len; } fl_arr_MovieTrack;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MovieTrack) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MovieOut
#define FL_TYPE_fl_arr_MovieOut
typedef struct { MovieOut *ptr; int64_t len; } fl_arr_MovieOut;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MovieOut) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Step
#define FL_TYPE_fl_arr_Step
typedef struct { Step *ptr; int64_t len; } fl_arr_Step;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Step) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_FDG_ABI_VERSION 1u
uint32_t nemi_fdg_abi_version(void); /* compare before calling the library */
void nemi_fdg_init(void);
void nemi_fdg_keep(void); /* what calls on this thread made so far stays until nemi_fdg_thread_end */
void nemi_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_mesh_reduce(fl_arr_decimate_Point points, fl_arr_int triangles, int32_t wanted, float limit, int32_t flags, fl_arr_f32 values, fl_arr_f32 weights, fl_arr_f32 info);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_triangle_order(fl_arr_int triangles, int32_t points);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_unwrap(fl_arr_unwrap_Vec points, fl_arr_unwrap_Vec normals, fl_arr_int corners, fl_arr_int sizes, float scale, int32_t size, int32_t gap, int32_t rounds, fl_arr_int sheet, fl_arr_unwrap_Point *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_geodesic_sphere(int32_t n, fl_arr_geodesic_Point centres, fl_arr_int first, fl_arr_int next, fl_arr_long areas, fl_arr_geodesic_Point face_centres, fl_arr_int face_starts);
void nemi_fdg_sphere_chords(fl_arr_geodesic_Point centres, fl_arr_int first, fl_arr_int next, fl_arr_int a3);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_solids_combine(fl_arr_Corner first, fl_arr_Corner second, int32_t operation, fl_arr_Corner *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Rim nemi_fdg_solids_cells(Spot low, Spot high, fl_arr_Spot sites);
bool nemi_fdg_nav_field(fl_arr_int words, Grid grid, fl_arr_Place places, fl_arr_Face faces, fl_arr_Zone boxes, Windows windows);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__311 nemi_fdg_nav_find(fl_arr_Room rooms, fl_arr_Door__312 doors, fl_arr_Fix spot, fl_arr_Fix prices, uint64_t areas, Stop__311 from, Stop__311 to, int32_t start, int32_t end, fl_arr_Hop__313 hops, int64_t most, bool by_doors, fl_arr_Mark__314 marks, fl_arr_int state, int32_t turn, fl_arr_int row, fl_arr_int ways, fl_arr_Answer__316 answer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__317 nemi_fdg_nav_find_float(fl_arr_Room rooms, fl_arr_Door__318 doors, fl_arr_Float spot, fl_arr_Float prices, uint64_t areas, Stop__317 from, Stop__317 to, int32_t start, int32_t end, fl_arr_Hop__319 hops, int64_t most, bool by_doors, fl_arr_Mark__320 marks, fl_arr_int state, int32_t turn, fl_arr_int row, fl_arr_int ways, fl_arr_Answer__322 answer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__311 nemi_fdg_nav_pull(fl_arr_Room rooms, fl_arr_Door__312 doors, fl_arr_Fix spot, Stop__311 from, Stop__311 to, fl_arr_int ways, fl_arr_int row);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__317 nemi_fdg_nav_pull_float(fl_arr_Room rooms, fl_arr_Door__318 doors, fl_arr_Float spot, Stop__317 from, Stop__317 to, fl_arr_int ways, fl_arr_int row);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Rect nemi_fdg_nav_rooms(int32_t w, int32_t d, fl_arr_int first, fl_arr_Fix y, fl_arr_int area, bool flat, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Rect nemi_fdg_nav_rooms_float(int32_t w, int32_t d, fl_arr_int first, fl_arr_Float y, fl_arr_int area, bool flat, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Way__323 nemi_fdg_nav_ways(int32_t w, int32_t d, fl_arr_int first, fl_arr_Fix y, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link, fl_arr_Rect rooms, int32_t own);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Way__324 nemi_fdg_nav_ways_float(int32_t w, int32_t d, fl_arr_int first, fl_arr_Float y, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link, fl_arr_Rect rooms, int32_t own);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_nav_bends(fl_arr_Gate__325 gates);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_nav_bends_float(fl_arr_Gate__326 gates);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Corner nemi_fdg_solids_half(fl_arr_Corner corners, int32_t axis, float at, float side, float slack);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_bevel(fl_arr_Vec3 places, fl_arr_f32 uv, fl_arr_int corners, Style style, fl_arr_int made, fl_arr_int counts, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_mesh_weld(fl_arr_Vec3 places, fl_arr_int corners, float step, fl_arr_int made, fl_arr_int kept, fl_arr_int counts);
void nemi_fdg_mesh_coarsen(fl_arr_Vec3 places, fl_arr_int corners, float step, fl_arr_int made, fl_arr_int kept, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Vec3 nemi_fdg_mesh_net(fl_arr_Vec3 places, fl_arr_int corners, fl_arr_int first, fl_arr_int point, fl_arr_int offsets, fl_arr_int neighbours, fl_arr_u8 border);
void nemi_fdg_mesh_choose(fl_arr_Vec3 places, fl_arr_int corners, Choice by, fl_arr_int chosen);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_solidify(fl_arr_Vec3 places, fl_arr_Vec3 normals, fl_arr_int corners, float thickness, fl_arr_int made, fl_arr_int counts, fl_arr_Laid *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_extrude(fl_arr_Vec3 places, fl_arr_Vec3 normals, fl_arr_int corners, fl_arr_int chosen, Pull pull, fl_arr_int made, fl_arr_int counts, fl_arr_Laid *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_curve(fl_arr_Vec3 points, CurveStyle style, fl_arr_f32 far, fl_arr_Vec3 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_sweep(fl_arr_Flat outline, fl_arr_Vec3 path, fl_arr_f32 far, Sweep style, fl_arr_int made, fl_arr_int counts, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_loft(fl_arr_Flat all, fl_arr_Section sections, Loft style, fl_arr_int made, fl_arr_int counts, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_lathe(fl_arr_Flat outline, Lathe style, fl_arr_int made, fl_arr_int counts, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Vertex nemi_fdg_box(Vec3 size, float width, int32_t steps, fl_arr_int made, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Vertex nemi_fdg_ball(float radius, int32_t rings, int32_t segments, fl_arr_int made, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Vertex nemi_fdg_drum(float bottom, float top, float height, int32_t segments, fl_arr_int made, fl_arr_int counts);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_chamfer(fl_arr_Vec3 places, fl_arr_int corners, float amount, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_subdivide(fl_arr_Vec3 places, fl_arr_int corners, int32_t levels, fl_arr_int made, fl_arr_int counts, fl_arr_Laid *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_divide(fl_arr_Vec3 places, fl_arr_int corners, int32_t levels, fl_arr_int made, fl_arr_int counts, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_mesh_move(fl_arr_Full vertices, Vec3 by, Vec3 angles, Vec3 scale);
void nemi_fdg_mesh_repeat(fl_arr_Full vertices, fl_arr_int corners, int32_t points, int32_t used, Copies by);
void nemi_fdg_mesh_shade(fl_arr_Full vertices, fl_arr_int corners);
void nemi_fdg_mesh_atlas(fl_arr_Full vertices, fl_arr_int corners, float gap, fl_arr_Full a3);
void nemi_fdg_mesh_project(fl_arr_Full vertices, int32_t way, float scale);
Fit nemi_fdg_fit(fl_arr_Vec3 points, fl_arr_Vec3 axes);
double nemi_fdg_volume(fl_arr_Vec3 points);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_outlines(fl_arr_Flat points, fl_arr_int ends, float eps, float smooth, fl_arr_f32 width, fl_arr_int ring_ends, fl_arr_int region_rings, fl_arr_int caps, fl_arr_int region_caps, fl_arr_int counts, fl_arr_Rimmed *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_text_contours(fl_arr_u8 data, Tables tables, fl_arr_u8 text, Layout layout, fl_arr_int ends, fl_arr_int missing, fl_arr_int counts, fl_arr_Flat *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_svg_contours(fl_str text, float width, float height, float tolerance, fl_arr_int ends, fl_arr_int counts, fl_arr_Flat *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_generators(void);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_generator_settings(int32_t kind, uint64_t seed, bool vary, fl_arr_f32 given, fl_arr_f32 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_generate(int32_t kind, uint64_t seed, fl_arr_f32 values, fl_arr_Flat way);
uint64_t nemi_fdg_generator_variant(uint64_t seed, int32_t number);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_border_color(fl_arr_u8 rgba, int32_t wide, int32_t high);
Bounds nemi_fdg_silhouette_clean(fl_arr_u8 mask, int32_t wide, int32_t high, float least, bool largest, bool filled, fl_arr_int dropped);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_silhouette_outlines(fl_arr_u8 mask, int32_t wide, int32_t high, float height, float tolerance, fl_arr_int ends, fl_arr_int counts, fl_arr_Flat *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Turned nemi_fdg_silhouette_profile(fl_arr_u8 mask, int32_t wide, int32_t high, float height, int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_silhouette_widths(fl_arr_u8 mask, int32_t wide, int32_t high, int32_t count);
int32_t nemi_fdg_exact_side(Spot a, Spot b, Spot c, Spot d, int32_t slow);
int32_t nemi_fdg_exact_sphere(Spot a, Spot b, Spot c, Spot d, Spot e, int32_t slow);
int32_t nemi_fdg_exact_turn(Spot a, Spot b, Spot c);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Corners nemi_fdg_delaunay_plane(fl_arr_Dot points);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Cell nemi_fdg_delaunay_space(fl_arr_Spot at, fl_arr_int first, fl_arr_int info);
Found nemi_fdg_delaunay_find(fl_arr_Spot at, fl_arr_Cell cells, fl_arr_Side sides, Spot p, int32_t hint);
bool nemi_fdg_rtl_language(fl_str tag);
bool nemi_fdg_rtl_char(int32_t c);
bool nemi_fdg_text_has_rtl(fl_arr_u8 bytes);
int32_t nemi_fdg_text_first_strong(fl_arr_int text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_text_decode(fl_arr_u8 bytes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_text_encode(fl_arr_int text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_text_shape(fl_arr_int text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_text_order(fl_arr_int text, int32_t direction);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_text_drawn(fl_arr_u8 bytes, int32_t direction);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_language_tag(fl_str tag);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_language_base(fl_str tag);
int32_t nemi_fdg_plural(fl_str tag, int64_t n);
int32_t nemi_fdg_plurals_needed(fl_str tag);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pattern_fill(fl_str pattern, fl_arr_str names, fl_arr_str values);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_pattern_names(fl_str pattern);
bool nemi_fdg_pattern_balanced(fl_str pattern);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pattern_visible(fl_str pattern);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pseudo_text(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_markup_keys(fl_str markup);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_grid_squared(int32_t width, int32_t height, fl_arr_bool mask, bool both_sides);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_grid_spread(int32_t width, int32_t height, fl_arr_bool passable, fl_arr_u32 source, int64_t loss, int32_t steps, bool eight);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_grid_parts(int32_t width, int32_t height, fl_arr_bool mask, bool eight);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_volume_parts(int32_t width, int32_t height, int32_t depth, fl_arr_bool mask, int32_t mode);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_volume_distance(int32_t width, int32_t height, int32_t depth, fl_arr_bool mask, fl_arr_int seeds, int32_t mode);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_noise(fl_arr_noise_Vec points, uint64_t seed, bool flat, fl_arr_long options);
int64_t nemi_fdg_value_noise(int64_t x, int64_t y, int64_t z, uint64_t seed);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_big_of(uint64_t n);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_big_parse(fl_str s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_big_text(fl_arr_int limbs);
int32_t nemi_fdg_big_compare(fl_arr_int a, fl_arr_int b);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_big_combine(fl_arr_int a, fl_arr_int b, int32_t action);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_big_divide(fl_arr_int a, int32_t by);
Huge nemi_fdg_huge_scaled(int64_t n, int64_t power);
Huge nemi_fdg_huge_parse(fl_str s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_huge_text(Huge x);
double nemi_fdg_huge_approx(Huge x);
int32_t nemi_fdg_huge_compare(Huge a, Huge b);
Huge nemi_fdg_huge_combine(Huge a, Huge b, int32_t action);
Huge nemi_fdg_huge_change(Huge x, uint64_t n, int32_t action);
Huge nemi_fdg_huge_of_big(fl_arr_int limbs);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_huge_to_big(Huge x);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_number_words(fl_str tag, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_huge_shown(Huge x, fl_arr_int counts, fl_arr_str words);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_big_shown(fl_arr_int limbs, fl_arr_int counts, fl_arr_str words);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_graph_bfs(fl_arr_int starts, fl_arr_int to, int32_t start);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_graph_order(fl_arr_int starts, fl_arr_int to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_graph_parts(fl_arr_int starts, fl_arr_int to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_graph_nearest(fl_arr_int starts, fl_arr_int to, fl_arr_long costs, fl_arr_long sources, int64_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_unzstd(fl_str data, int64_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_zstd(fl_str data, int32_t effort);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_convex(fl_arr_f64 a, fl_arr_f64 b, double tolerance, double depth_tolerance, int32_t rounds);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_redact_text(fl_str text, fl_arr_str terms);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_redact_terms(fl_str list);
void nemi_fdg_redact_cover(fl_arr_u8 rgba, int32_t width, int32_t height, fl_arr_f32 rects);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_data_wanted(fl_str path, fl_str text, fl_str first);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_data_compose(fl_str first, fl_arr_str paths, fl_arr_str texts, bool resolved);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_data_resolve(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_data_split(fl_str text, fl_str origin, int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_table_read(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_table_check(fl_str base, fl_str base_tag, fl_str text, fl_str tag);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_table_todo(fl_str raw);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_language_name(fl_str tag);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_site_languages(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_table_pending(fl_str base, fl_str base_tag, fl_str text, fl_str tag, fl_arr_str todo, int32_t limit);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_table_status(fl_str base, fl_str text, fl_arr_str todo);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_table_apply(fl_str raw, fl_str base, fl_str base_tag, fl_str tag, fl_str answers);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_table_extract(fl_str game, fl_str base_tag, fl_str tag, fl_arr_str strings, fl_str base, fl_str old);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_text_sources(fl_str manifest, fl_str rules, fl_arr_str files, fl_arr_str maps);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_map_stem(fl_str file);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_sha_start(void);
void nemi_fdg_sha_add(fl_arr_u32 state, fl_arr_u8 kept, int64_t count, fl_arr_u8 data);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_sha_end(fl_arr_u32 state, fl_arr_u8 kept, int64_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_hmac_sha256(fl_arr_u8 key, fl_arr_u8 message);
int32_t nemi_fdg_crc32(fl_arr_u8 data);
int32_t nemi_fdg_adler32(fl_arr_u8 data);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_base64(fl_arr_u8 data, bool url, bool pad);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_from_base64(fl_arr_u8 text, bool strict, bool gaps, fl_arr_int ok);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_hex(fl_arr_u8 data, bool upper);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_from_hex(fl_arr_u8 text, fl_arr_int ok);
bool nemi_fdg_bytes_equal(fl_arr_u8 a, fl_arr_u8 b);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_png(fl_arr_u8 rgba, int32_t width, int32_t height);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_road_tile(int32_t mat, int32_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_road_marks(int32_t cell);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_road_verges(int32_t cell);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_road_strip(fl_arr_f32 forward, fl_arr_f32 backward, fl_arr_int forward_use, fl_arr_int backward_use, fl_arr_f32 sizes, fl_arr_int look, int32_t variant);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_road_shape(fl_str name, float metre);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_turns(int32_t which, fl_arr_Fix a, fl_arr_Fix b);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_turns_float(int32_t which, fl_arr_Float a, fl_arr_Float b);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_road_shape_of(fl_arr_Fix net, fl_arr_str kinds, fl_fn_Fix_Fix__Fix ground, bool has_ground, fl_fn_str__void issue);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_road_shape_of_float(fl_arr_Float net, fl_arr_str kinds, fl_fn_Float_Float__Float ground, bool has_ground, fl_fn_str__void issue);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_road_model(fl_arr_Fix net, fl_arr_str kinds, fl_arr_f32 looks, fl_arr_str names, float cell, fl_fn_f32_f32__f32 ground, bool has_ground, fl_fn_int_f32_f32_f32__int bridge, fl_fn_int__f32 number, bool signals, bool single, int32_t group, fl_fn_str__void issue, fl_fn_Fix__void tell);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_road_model_float(fl_arr_Float net, fl_arr_str kinds, fl_arr_f32 looks, fl_arr_str names, float cell, fl_fn_f32_f32__f32 ground, bool has_ground, fl_fn_int_f32_f32_f32__int bridge, fl_fn_int__f32 number, bool signals, bool single, int32_t group, fl_fn_str__void issue, fl_fn_Float__void tell);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_road_cells(fl_arr_Fix net, fl_arr_str kinds, int32_t wide, int32_t high);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_road_cells_float(fl_arr_Float net, fl_arr_str kinds, int32_t wide, int32_t high);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_i16 nemi_fdg_sound_effect(fl_arr_Layer layers, int32_t rate, int64_t seed);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_notes_refused(fl_arr_Instrument tools, fl_arr_Note notes, int64_t frames, int32_t rate);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_notes_spans(fl_arr_Instrument tools, fl_arr_Note notes, int64_t frames, int32_t rate);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_notes_blocks(fl_arr_Instrument tools, fl_arr_Note notes, int64_t frames, int32_t rate);
void nemi_fdg_notes_pack(fl_arr_Instrument tools, fl_arr_f32 a1);
int64_t nemi_fdg_note_turns(float freq, int32_t rate);
void nemi_fdg_notes_play(fl_arr_Instrument tools, fl_arr_Note notes, int64_t frames, int32_t rate, fl_arr_int index, int32_t first, fl_arr_f32 a6);
void nemi_fdg_sound_whole(fl_arr_f32 samples, float peak, fl_arr_i16 a2);
void nemi_fdg_sound_fold(fl_arr_f32 samples, fl_arr_f32 a1);
void nemi_fdg_sound_wav(fl_arr_i16 samples, int32_t channels, int32_t rate, fl_arr_u8 a3);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_sound_words(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_sound_shapes(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_sound_describe(fl_str text, int64_t seed, int32_t take, float duration, fl_arr_int counts, fl_arr_Layer layers);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_music_moods(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_music_styles(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_music_plan(fl_str text, int64_t seed, float duration, float pace, int32_t bars, int32_t beats, fl_str key, fl_str scale, fl_arr_Numbers a8);
int32_t nemi_fdg_music_most(fl_arr_Numbers plan);
int64_t nemi_fdg_music_length(fl_arr_Numbers plan, int32_t rate);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_music_compose(fl_str mood, fl_str style, fl_str scale, fl_arr_Numbers plan, int64_t seed, int32_t rate, fl_arr_StemSize sizes, fl_arr_Instrument tools, fl_arr_Note notes);
void nemi_fdg_voice_fourier(fl_arr_f32 re, fl_arr_f32 im, bool back);
void nemi_fdg_voice_gains(fl_arr_Bin bins, fl_arr_Quiet q, fl_arr_f32 powers, fl_arr_f32 a3);
void nemi_fdg_voice_quiet_start(fl_arr_Bin bins, fl_arr_f32 memory);
void nemi_fdg_voice_quiet(fl_arr_f32 samples, fl_arr_Quiet q, fl_arr_Bin bins, fl_arr_f32 memory);
bool nemi_fdg_voice_frame(fl_arr_f32 samples, fl_arr_Chain c, fl_arr_Quiet q, fl_arr_Bin bins, fl_arr_f32 memory);
void nemi_fdg_voice_write(fl_arr_PacketHead head, fl_arr_u8 payload, fl_arr_u8 a2);
bool nemi_fdg_voice_read(fl_arr_u8 packet, fl_arr_PacketHead a1);
void nemi_fdg_voice_buffer_start(fl_arr_JitterBuffer b, fl_arr_JitterSlot slots, fl_arr_JitterCounts counts);
int32_t nemi_fdg_voice_buffer_arrive(fl_arr_JitterBuffer b, fl_arr_JitterSlot slots, fl_arr_JitterCounts counts, int32_t seq, int32_t flags, int32_t size, int64_t now);
JitterStep nemi_fdg_voice_buffer_pull(fl_arr_JitterBuffer b, fl_arr_JitterSlot slots, fl_arr_JitterCounts counts);
void nemi_fdg_voice_buffer_broken(fl_arr_JitterCounts counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_voice_listeners(fl_arr_RelayRules rules, fl_arr_RelayMember members, fl_arr_long muted, fl_arr_long blocked, fl_arr_long channels, int64_t speaker, int32_t channel);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_voice_route(fl_arr_RelayRules rules, fl_arr_RelayMember members, fl_arr_long muted, fl_arr_long blocked, fl_arr_long channels, fl_arr_RelayTraffic traffic, int64_t sender, fl_arr_u8 packet, int64_t now);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_plain(fl_arr_u8 unit);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_codec_sets(fl_arr_u8 record, bool hevc);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_codec_refusal(int32_t code, bool hevc);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_codec_units(fl_arr_u8 picture, int32_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_codec_stream_units(fl_arr_u8 stream);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_to_stream(fl_arr_u8 d, fl_arr_int parts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_to_picture(fl_arr_u8 stream, bool bare);
bool nemi_fdg_codec_key(fl_arr_u8 picture, int32_t size, bool hevc);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_avc_record(fl_arr_u8 sets, fl_arr_int sizes, int32_t first);
bool nemi_fdg_codec_picture(fl_arr_u8 unit, bool hevc, fl_arr_CodedPicture a2);
bool nemi_fdg_codec_is_709(int32_t matrix, int32_t height);
bool nemi_fdg_codec_aac(fl_arr_u8 record, fl_arr_AacSound a1);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_aac_record(int32_t kind, int32_t rate, int32_t channels);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_esds(fl_arr_u8 record);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_codec_name(fl_arr_u8 record, bool hevc);
int32_t nemi_fdg_movie_part(fl_arr_u8 head, int64_t left, fl_arr_long a2);
int32_t nemi_fdg_movie_most_tracks(fl_arr_u8 moov);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_MovieSample nemi_fdg_movie_read(fl_arr_u8 moov, int64_t total, fl_arr_MovieHead head, fl_arr_MovieTrack tracks);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_movie_refusal(fl_arr_u8 moov, int64_t total);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_movie_four(int64_t name);
int64_t nemi_fdg_movie_scaled(int64_t a, int64_t by, int64_t of);
int32_t nemi_fdg_movie_key_before(fl_arr_MovieSample samples, int64_t time);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_movie_opening(bool quicktime);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_movie_track_refused(fl_arr_MovieOut t, int32_t config);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_movie_sample_refused(fl_arr_MovieOut t, bool first, int64_t size, int64_t dts, int64_t duration);
int64_t nemi_fdg_movie_shown(fl_arr_MovieOut t, fl_arr_u32 durations, fl_arr_u32 frames);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_movie_track(fl_arr_MovieOut t, int32_t id, fl_arr_u8 config, fl_arr_u32 sizes, fl_arr_u32 durations, fl_arr_int shifts, fl_arr_u32 keys, fl_arr_long chunks, fl_arr_u32 frames, bool quicktime, bool wide);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_movie_contents(fl_arr_u8 tracks, int32_t count, int64_t time);
int32_t nemi_fdg_font_open(fl_arr_u8 data, int32_t index, Tables *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_font_glyph(fl_arr_u8 data, Tables tables, int32_t code);
Space nemi_fdg_font_space(fl_arr_u8 data, Tables tables, int32_t glyph);
int32_t nemi_fdg_font_kern(fl_arr_u8 data, Tables tables, int32_t a, int32_t b);
int32_t nemi_fdg_font_em(fl_arr_u8 data, Tables tables);
Lines nemi_fdg_font_lines(fl_arr_u8 data, Tables tables, bool old);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_font_name(fl_arr_u8 data, Tables tables, int32_t which);
int32_t nemi_fdg_font_box(fl_arr_u8 data, Tables tables, int32_t glyph, Box *out); /* 0 and *out: a value; 1: none; 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Step nemi_fdg_font_outline(fl_arr_u8 data, Tables tables, int32_t glyph);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_font_draw(fl_arr_u8 data, Tables tables, int32_t glyph, float scale, fl_arr_int place);

#ifdef __cplusplus
}
#endif
#endif
