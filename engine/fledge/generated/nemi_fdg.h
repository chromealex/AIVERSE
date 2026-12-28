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
typedef uint8_t Format;
enum { Format_Plain = 0, Format_Etc2Rgb = 1, Format_Etc2Rgba = 2, Format_EacR11 = 3, Format_Bc1 = 4, Format_Bc3 = 5, Format_Bc4 = 6, Format_Bc7 = 7, Format_Astc4 = 8, Format_Astc6 = 9, Format_Bc5 = 10, Format_Bc6Unsigned = 11, Format_Bc6Signed = 12, Format_Bc2 = 13 };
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
typedef struct Stop__349 { Fix x; Fix y; Fix z; int32_t part; } Stop__349; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop__349) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop__349) == 8);
FL_STATIC_ASSERT(offsetof(Stop__349, x) == 0);
FL_STATIC_ASSERT(offsetof(Stop__349, y) == 8);
FL_STATIC_ASSERT(offsetof(Stop__349, z) == 16);
FL_STATIC_ASSERT(offsetof(Stop__349, part) == 24);
typedef struct Room { int32_t x0; int32_t z0; int32_t x1; int32_t z1; int32_t area; int32_t first; } Room; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Room) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Room) == 4);
FL_STATIC_ASSERT(offsetof(Room, x0) == 0);
FL_STATIC_ASSERT(offsetof(Room, z0) == 4);
FL_STATIC_ASSERT(offsetof(Room, x1) == 8);
FL_STATIC_ASSERT(offsetof(Room, z1) == 12);
FL_STATIC_ASSERT(offsetof(Room, area) == 16);
FL_STATIC_ASSERT(offsetof(Room, first) == 20);
typedef struct Door__350 { Fix line; Fix low; Fix high; Fix y; int32_t owner; int32_t to; int32_t marks; int32_t push_low; int32_t push_high; } Door__350; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Door__350) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Door__350) == 8);
FL_STATIC_ASSERT(offsetof(Door__350, line) == 0);
FL_STATIC_ASSERT(offsetof(Door__350, low) == 8);
FL_STATIC_ASSERT(offsetof(Door__350, high) == 16);
FL_STATIC_ASSERT(offsetof(Door__350, y) == 24);
FL_STATIC_ASSERT(offsetof(Door__350, owner) == 32);
FL_STATIC_ASSERT(offsetof(Door__350, to) == 36);
FL_STATIC_ASSERT(offsetof(Door__350, marks) == 40);
FL_STATIC_ASSERT(offsetof(Door__350, push_low) == 44);
FL_STATIC_ASSERT(offsetof(Door__350, push_high) == 48);
typedef struct Hop__351 { Fix x; Fix y; Fix z; Fix to_x; Fix to_y; Fix to_z; Fix cost; int32_t room; int32_t land; } Hop__351; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hop__351) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(Hop__351) == 8);
FL_STATIC_ASSERT(offsetof(Hop__351, x) == 0);
FL_STATIC_ASSERT(offsetof(Hop__351, y) == 8);
FL_STATIC_ASSERT(offsetof(Hop__351, z) == 16);
FL_STATIC_ASSERT(offsetof(Hop__351, to_x) == 24);
FL_STATIC_ASSERT(offsetof(Hop__351, to_y) == 32);
FL_STATIC_ASSERT(offsetof(Hop__351, to_z) == 40);
FL_STATIC_ASSERT(offsetof(Hop__351, cost) == 48);
FL_STATIC_ASSERT(offsetof(Hop__351, room) == 56);
FL_STATIC_ASSERT(offsetof(Hop__351, land) == 60);
typedef struct Flat__353 { Fix x; Fix y; } Flat__353; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__353) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__353) == 8);
FL_STATIC_ASSERT(offsetof(Flat__353, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__353, y) == 8);
typedef struct Mark__352 { Fix cost; Flat__353 at; int32_t from; int32_t by; } Mark__352; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mark__352) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Mark__352) == 8);
FL_STATIC_ASSERT(offsetof(Mark__352, cost) == 0);
FL_STATIC_ASSERT(offsetof(Mark__352, at) == 8);
FL_STATIC_ASSERT(offsetof(Mark__352, from) == 24);
FL_STATIC_ASSERT(offsetof(Mark__352, by) == 28);
typedef struct Answer__354 { Fix cost; int32_t rooms; int32_t visits; } Answer__354; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Answer__354) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Answer__354) == 8);
FL_STATIC_ASSERT(offsetof(Answer__354, cost) == 0);
FL_STATIC_ASSERT(offsetof(Answer__354, rooms) == 8);
FL_STATIC_ASSERT(offsetof(Answer__354, visits) == 12);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct Stop__355 { Float x; Float y; Float z; int32_t part; } Stop__355; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop__355) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop__355) == 8);
FL_STATIC_ASSERT(offsetof(Stop__355, x) == 0);
FL_STATIC_ASSERT(offsetof(Stop__355, y) == 8);
FL_STATIC_ASSERT(offsetof(Stop__355, z) == 16);
FL_STATIC_ASSERT(offsetof(Stop__355, part) == 24);
typedef struct Door__356 { Float line; Float low; Float high; Float y; int32_t owner; int32_t to; int32_t marks; int32_t push_low; int32_t push_high; } Door__356; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Door__356) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Door__356) == 8);
FL_STATIC_ASSERT(offsetof(Door__356, line) == 0);
FL_STATIC_ASSERT(offsetof(Door__356, low) == 8);
FL_STATIC_ASSERT(offsetof(Door__356, high) == 16);
FL_STATIC_ASSERT(offsetof(Door__356, y) == 24);
FL_STATIC_ASSERT(offsetof(Door__356, owner) == 32);
FL_STATIC_ASSERT(offsetof(Door__356, to) == 36);
FL_STATIC_ASSERT(offsetof(Door__356, marks) == 40);
FL_STATIC_ASSERT(offsetof(Door__356, push_low) == 44);
FL_STATIC_ASSERT(offsetof(Door__356, push_high) == 48);
typedef struct Hop__357 { Float x; Float y; Float z; Float to_x; Float to_y; Float to_z; Float cost; int32_t room; int32_t land; } Hop__357; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hop__357) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(Hop__357) == 8);
FL_STATIC_ASSERT(offsetof(Hop__357, x) == 0);
FL_STATIC_ASSERT(offsetof(Hop__357, y) == 8);
FL_STATIC_ASSERT(offsetof(Hop__357, z) == 16);
FL_STATIC_ASSERT(offsetof(Hop__357, to_x) == 24);
FL_STATIC_ASSERT(offsetof(Hop__357, to_y) == 32);
FL_STATIC_ASSERT(offsetof(Hop__357, to_z) == 40);
FL_STATIC_ASSERT(offsetof(Hop__357, cost) == 48);
FL_STATIC_ASSERT(offsetof(Hop__357, room) == 56);
FL_STATIC_ASSERT(offsetof(Hop__357, land) == 60);
typedef struct Flat__359 { Float x; Float y; } Flat__359; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__359) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__359) == 8);
FL_STATIC_ASSERT(offsetof(Flat__359, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__359, y) == 8);
typedef struct Mark__358 { Float cost; Flat__359 at; int32_t from; int32_t by; } Mark__358; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mark__358) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Mark__358) == 8);
FL_STATIC_ASSERT(offsetof(Mark__358, cost) == 0);
FL_STATIC_ASSERT(offsetof(Mark__358, at) == 8);
FL_STATIC_ASSERT(offsetof(Mark__358, from) == 24);
FL_STATIC_ASSERT(offsetof(Mark__358, by) == 28);
typedef struct Answer__360 { Float cost; int32_t rooms; int32_t visits; } Answer__360; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Answer__360) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Answer__360) == 8);
FL_STATIC_ASSERT(offsetof(Answer__360, cost) == 0);
FL_STATIC_ASSERT(offsetof(Answer__360, rooms) == 8);
FL_STATIC_ASSERT(offsetof(Answer__360, visits) == 12);
typedef struct Rect { int32_t x0; int32_t z0; int32_t x1; int32_t z1; int32_t span; } Rect; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Rect) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Rect) == 4);
FL_STATIC_ASSERT(offsetof(Rect, x0) == 0);
FL_STATIC_ASSERT(offsetof(Rect, z0) == 4);
FL_STATIC_ASSERT(offsetof(Rect, x1) == 8);
FL_STATIC_ASSERT(offsetof(Rect, z1) == 12);
FL_STATIC_ASSERT(offsetof(Rect, span) == 16);
typedef struct Way__361 { Fix y; int32_t room; int32_t owner; int32_t low; int32_t high; int32_t marks; int32_t push_low; int32_t push_high; } Way__361; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way__361) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Way__361) == 8);
FL_STATIC_ASSERT(offsetof(Way__361, y) == 0);
FL_STATIC_ASSERT(offsetof(Way__361, room) == 8);
FL_STATIC_ASSERT(offsetof(Way__361, owner) == 12);
FL_STATIC_ASSERT(offsetof(Way__361, low) == 16);
FL_STATIC_ASSERT(offsetof(Way__361, high) == 20);
FL_STATIC_ASSERT(offsetof(Way__361, marks) == 24);
FL_STATIC_ASSERT(offsetof(Way__361, push_low) == 28);
FL_STATIC_ASSERT(offsetof(Way__361, push_high) == 32);
typedef struct Way__362 { Float y; int32_t room; int32_t owner; int32_t low; int32_t high; int32_t marks; int32_t push_low; int32_t push_high; } Way__362; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way__362) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Way__362) == 8);
FL_STATIC_ASSERT(offsetof(Way__362, y) == 0);
FL_STATIC_ASSERT(offsetof(Way__362, room) == 8);
FL_STATIC_ASSERT(offsetof(Way__362, owner) == 12);
FL_STATIC_ASSERT(offsetof(Way__362, low) == 16);
FL_STATIC_ASSERT(offsetof(Way__362, high) == 20);
FL_STATIC_ASSERT(offsetof(Way__362, marks) == 24);
FL_STATIC_ASSERT(offsetof(Way__362, push_low) == 28);
FL_STATIC_ASSERT(offsetof(Way__362, push_high) == 32);
typedef struct Gate__363 { Flat__353 left; Flat__353 right; } Gate__363; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Gate__363) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Gate__363) == 8);
FL_STATIC_ASSERT(offsetof(Gate__363, left) == 0);
FL_STATIC_ASSERT(offsetof(Gate__363, right) == 16);
typedef struct Gate__364 { Flat__359 left; Flat__359 right; } Gate__364; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Gate__364) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Gate__364) == 8);
FL_STATIC_ASSERT(offsetof(Gate__364, left) == 0);
FL_STATIC_ASSERT(offsetof(Gate__364, right) == 16);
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
typedef struct Texture { int64_t red; int64_t green; int64_t blue; int64_t alpha; int32_t vulkan; int32_t width; int32_t height; int32_t depth; int32_t layers; int32_t faces; int32_t levels; int32_t start; int32_t bytes; Format format; Format stored; bool srgb; bool line; bool volume; bool packed; bool masked; bool grey; } Texture; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Texture) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(Texture) == 8);
FL_STATIC_ASSERT(offsetof(Texture, red) == 0);
FL_STATIC_ASSERT(offsetof(Texture, green) == 8);
FL_STATIC_ASSERT(offsetof(Texture, blue) == 16);
FL_STATIC_ASSERT(offsetof(Texture, alpha) == 24);
FL_STATIC_ASSERT(offsetof(Texture, vulkan) == 32);
FL_STATIC_ASSERT(offsetof(Texture, width) == 36);
FL_STATIC_ASSERT(offsetof(Texture, height) == 40);
FL_STATIC_ASSERT(offsetof(Texture, depth) == 44);
FL_STATIC_ASSERT(offsetof(Texture, layers) == 48);
FL_STATIC_ASSERT(offsetof(Texture, faces) == 52);
FL_STATIC_ASSERT(offsetof(Texture, levels) == 56);
FL_STATIC_ASSERT(offsetof(Texture, start) == 60);
FL_STATIC_ASSERT(offsetof(Texture, bytes) == 64);
FL_STATIC_ASSERT(offsetof(Texture, format) == 68);
FL_STATIC_ASSERT(offsetof(Texture, stored) == 69);
FL_STATIC_ASSERT(offsetof(Texture, srgb) == 70);
FL_STATIC_ASSERT(offsetof(Texture, line) == 71);
FL_STATIC_ASSERT(offsetof(Texture, volume) == 72);
FL_STATIC_ASSERT(offsetof(Texture, packed) == 73);
FL_STATIC_ASSERT(offsetof(Texture, masked) == 74);
FL_STATIC_ASSERT(offsetof(Texture, grey) == 75);
typedef struct DraftVertex { float x; float y; float z; float nx; float ny; float nz; float u; float v; float tx; float ty; float tz; float tw; int32_t colour; int32_t joints; int32_t weights; } DraftVertex; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftVertex) == 60);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftVertex) == 4);
FL_STATIC_ASSERT(offsetof(DraftVertex, x) == 0);
FL_STATIC_ASSERT(offsetof(DraftVertex, y) == 4);
FL_STATIC_ASSERT(offsetof(DraftVertex, z) == 8);
FL_STATIC_ASSERT(offsetof(DraftVertex, nx) == 12);
FL_STATIC_ASSERT(offsetof(DraftVertex, ny) == 16);
FL_STATIC_ASSERT(offsetof(DraftVertex, nz) == 20);
FL_STATIC_ASSERT(offsetof(DraftVertex, u) == 24);
FL_STATIC_ASSERT(offsetof(DraftVertex, v) == 28);
FL_STATIC_ASSERT(offsetof(DraftVertex, tx) == 32);
FL_STATIC_ASSERT(offsetof(DraftVertex, ty) == 36);
FL_STATIC_ASSERT(offsetof(DraftVertex, tz) == 40);
FL_STATIC_ASSERT(offsetof(DraftVertex, tw) == 44);
FL_STATIC_ASSERT(offsetof(DraftVertex, colour) == 48);
FL_STATIC_ASSERT(offsetof(DraftVertex, joints) == 52);
FL_STATIC_ASSERT(offsetof(DraftVertex, weights) == 56);
typedef struct DraftPart { int32_t first_index; int32_t indices; int32_t first_vertex; int32_t vertices; int32_t material; } DraftPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftPart) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftPart) == 4);
FL_STATIC_ASSERT(offsetof(DraftPart, first_index) == 0);
FL_STATIC_ASSERT(offsetof(DraftPart, indices) == 4);
FL_STATIC_ASSERT(offsetof(DraftPart, first_vertex) == 8);
FL_STATIC_ASSERT(offsetof(DraftPart, vertices) == 12);
FL_STATIC_ASSERT(offsetof(DraftPart, material) == 16);
typedef struct DraftNode { int32_t parent; int32_t mesh; int32_t skin; float x; float y; float z; float qx; float qy; float qz; float qw; float sx; float sy; float sz; } DraftNode; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftNode) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftNode) == 4);
FL_STATIC_ASSERT(offsetof(DraftNode, parent) == 0);
FL_STATIC_ASSERT(offsetof(DraftNode, mesh) == 4);
FL_STATIC_ASSERT(offsetof(DraftNode, skin) == 8);
FL_STATIC_ASSERT(offsetof(DraftNode, x) == 12);
FL_STATIC_ASSERT(offsetof(DraftNode, y) == 16);
FL_STATIC_ASSERT(offsetof(DraftNode, z) == 20);
FL_STATIC_ASSERT(offsetof(DraftNode, qx) == 24);
FL_STATIC_ASSERT(offsetof(DraftNode, qy) == 28);
FL_STATIC_ASSERT(offsetof(DraftNode, qz) == 32);
FL_STATIC_ASSERT(offsetof(DraftNode, qw) == 36);
FL_STATIC_ASSERT(offsetof(DraftNode, sx) == 40);
FL_STATIC_ASSERT(offsetof(DraftNode, sy) == 44);
FL_STATIC_ASSERT(offsetof(DraftNode, sz) == 48);
typedef struct DraftMaterial { float red; float green; float blue; float alpha; float metal; float rough; float cutoff; float glow_red; float glow_green; float glow_blue; float glow_strength; float u; float v; float u_size; float v_size; int32_t picture; int32_t normals; int32_t glow_picture; int32_t metal_picture; int32_t occlusion_picture; int32_t team_picture; int32_t blend; int32_t team; bool both_sides; bool unlit; bool shadow; bool vertex_colours; } DraftMaterial; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftMaterial) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftMaterial) == 4);
FL_STATIC_ASSERT(offsetof(DraftMaterial, red) == 0);
FL_STATIC_ASSERT(offsetof(DraftMaterial, green) == 4);
FL_STATIC_ASSERT(offsetof(DraftMaterial, blue) == 8);
FL_STATIC_ASSERT(offsetof(DraftMaterial, alpha) == 12);
FL_STATIC_ASSERT(offsetof(DraftMaterial, metal) == 16);
FL_STATIC_ASSERT(offsetof(DraftMaterial, rough) == 20);
FL_STATIC_ASSERT(offsetof(DraftMaterial, cutoff) == 24);
FL_STATIC_ASSERT(offsetof(DraftMaterial, glow_red) == 28);
FL_STATIC_ASSERT(offsetof(DraftMaterial, glow_green) == 32);
FL_STATIC_ASSERT(offsetof(DraftMaterial, glow_blue) == 36);
FL_STATIC_ASSERT(offsetof(DraftMaterial, glow_strength) == 40);
FL_STATIC_ASSERT(offsetof(DraftMaterial, u) == 44);
FL_STATIC_ASSERT(offsetof(DraftMaterial, v) == 48);
FL_STATIC_ASSERT(offsetof(DraftMaterial, u_size) == 52);
FL_STATIC_ASSERT(offsetof(DraftMaterial, v_size) == 56);
FL_STATIC_ASSERT(offsetof(DraftMaterial, picture) == 60);
FL_STATIC_ASSERT(offsetof(DraftMaterial, normals) == 64);
FL_STATIC_ASSERT(offsetof(DraftMaterial, glow_picture) == 68);
FL_STATIC_ASSERT(offsetof(DraftMaterial, metal_picture) == 72);
FL_STATIC_ASSERT(offsetof(DraftMaterial, occlusion_picture) == 76);
FL_STATIC_ASSERT(offsetof(DraftMaterial, team_picture) == 80);
FL_STATIC_ASSERT(offsetof(DraftMaterial, blend) == 84);
FL_STATIC_ASSERT(offsetof(DraftMaterial, team) == 88);
FL_STATIC_ASSERT(offsetof(DraftMaterial, both_sides) == 92);
FL_STATIC_ASSERT(offsetof(DraftMaterial, unlit) == 93);
FL_STATIC_ASSERT(offsetof(DraftMaterial, shadow) == 94);
FL_STATIC_ASSERT(offsetof(DraftMaterial, vertex_colours) == 95);
typedef struct DraftJoint { int32_t node; float ax; float ay; float az; float aw; float bx; float by; float bz; float bw; float cx; float cy; float cz; float cw; float dx; float dy; float dz; float dw; } DraftJoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftJoint) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftJoint) == 4);
FL_STATIC_ASSERT(offsetof(DraftJoint, node) == 0);
FL_STATIC_ASSERT(offsetof(DraftJoint, ax) == 4);
FL_STATIC_ASSERT(offsetof(DraftJoint, ay) == 8);
FL_STATIC_ASSERT(offsetof(DraftJoint, az) == 12);
FL_STATIC_ASSERT(offsetof(DraftJoint, aw) == 16);
FL_STATIC_ASSERT(offsetof(DraftJoint, bx) == 20);
FL_STATIC_ASSERT(offsetof(DraftJoint, by) == 24);
FL_STATIC_ASSERT(offsetof(DraftJoint, bz) == 28);
FL_STATIC_ASSERT(offsetof(DraftJoint, bw) == 32);
FL_STATIC_ASSERT(offsetof(DraftJoint, cx) == 36);
FL_STATIC_ASSERT(offsetof(DraftJoint, cy) == 40);
FL_STATIC_ASSERT(offsetof(DraftJoint, cz) == 44);
FL_STATIC_ASSERT(offsetof(DraftJoint, cw) == 48);
FL_STATIC_ASSERT(offsetof(DraftJoint, dx) == 52);
FL_STATIC_ASSERT(offsetof(DraftJoint, dy) == 56);
FL_STATIC_ASSERT(offsetof(DraftJoint, dz) == 60);
FL_STATIC_ASSERT(offsetof(DraftJoint, dw) == 64);
typedef struct DraftChannel { int32_t node; int32_t path; int32_t times; int32_t values; int32_t join; } DraftChannel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftChannel) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftChannel) == 4);
FL_STATIC_ASSERT(offsetof(DraftChannel, node) == 0);
FL_STATIC_ASSERT(offsetof(DraftChannel, path) == 4);
FL_STATIC_ASSERT(offsetof(DraftChannel, times) == 8);
FL_STATIC_ASSERT(offsetof(DraftChannel, values) == 12);
FL_STATIC_ASSERT(offsetof(DraftChannel, join) == 16);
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
#ifndef FL_TYPE_fl_arr_Stop__349
#define FL_TYPE_fl_arr_Stop__349
typedef struct { Stop__349 *ptr; int64_t len; } fl_arr_Stop__349;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop__349) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Room
#define FL_TYPE_fl_arr_Room
typedef struct { Room *ptr; int64_t len; } fl_arr_Room;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Room) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Door__350
#define FL_TYPE_fl_arr_Door__350
typedef struct { Door__350 *ptr; int64_t len; } fl_arr_Door__350;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Door__350) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Hop__351
#define FL_TYPE_fl_arr_Hop__351
typedef struct { Hop__351 *ptr; int64_t len; } fl_arr_Hop__351;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Hop__351) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mark__352
#define FL_TYPE_fl_arr_Mark__352
typedef struct { Mark__352 *ptr; int64_t len; } fl_arr_Mark__352;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mark__352) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Answer__354
#define FL_TYPE_fl_arr_Answer__354
typedef struct { Answer__354 *ptr; int64_t len; } fl_arr_Answer__354;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Answer__354) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Stop__355
#define FL_TYPE_fl_arr_Stop__355
typedef struct { Stop__355 *ptr; int64_t len; } fl_arr_Stop__355;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop__355) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Door__356
#define FL_TYPE_fl_arr_Door__356
typedef struct { Door__356 *ptr; int64_t len; } fl_arr_Door__356;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Door__356) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Hop__357
#define FL_TYPE_fl_arr_Hop__357
typedef struct { Hop__357 *ptr; int64_t len; } fl_arr_Hop__357;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Hop__357) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mark__358
#define FL_TYPE_fl_arr_Mark__358
typedef struct { Mark__358 *ptr; int64_t len; } fl_arr_Mark__358;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mark__358) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Answer__360
#define FL_TYPE_fl_arr_Answer__360
typedef struct { Answer__360 *ptr; int64_t len; } fl_arr_Answer__360;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Answer__360) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_Way__361
#define FL_TYPE_fl_arr_Way__361
typedef struct { Way__361 *ptr; int64_t len; } fl_arr_Way__361;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Way__361) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Way__362
#define FL_TYPE_fl_arr_Way__362
typedef struct { Way__362 *ptr; int64_t len; } fl_arr_Way__362;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Way__362) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Gate__363
#define FL_TYPE_fl_arr_Gate__363
typedef struct { Gate__363 *ptr; int64_t len; } fl_arr_Gate__363;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Gate__363) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Gate__364
#define FL_TYPE_fl_arr_Gate__364
typedef struct { Gate__364 *ptr; int64_t len; } fl_arr_Gate__364;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Gate__364) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_DraftVertex
#define FL_TYPE_fl_arr_DraftVertex
typedef struct { DraftVertex *ptr; int64_t len; } fl_arr_DraftVertex;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DraftVertex) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str_bool__int
#define FL_TYPE_fl_fn_str_bool__int
typedef struct { int32_t (*fn)(void *ctx, fl_str, bool); void *ctx; } fl_fn_str_bool__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_bool__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__bool
#define FL_TYPE_fl_fn_str__bool
typedef struct { bool (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__str
#define FL_TYPE_fl_fn_void__str
typedef struct { fl_str (*fn)(void *ctx); void *ctx; } fl_fn_void__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__int
#define FL_TYPE_fl_fn_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__str
#define FL_TYPE_fl_fn_int__str
typedef struct { fl_str (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str__void
#define FL_TYPE_fl_fn_int_str__void
typedef struct { void (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_int_bool_str__int
#define FL_TYPE_fl_fn_str_int_bool_str__int
typedef struct { int32_t (*fn)(void *ctx, fl_str, int32_t, bool, fl_str); void *ctx; } fl_fn_str_int_bool_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_int_bool_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__void
#define FL_TYPE_fl_fn_int__void
typedef struct { void (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftPart__void
#define FL_TYPE_fl_fn_DraftPart__void
typedef struct { void (*fn)(void *ctx, DraftPart); void *ctx; } fl_fn_DraftPart__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftPart__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftNode_str__void
#define FL_TYPE_fl_fn_DraftNode_str__void
typedef struct { void (*fn)(void *ctx, DraftNode, fl_str); void *ctx; } fl_fn_DraftNode_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftNode_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftMaterial_str__void
#define FL_TYPE_fl_fn_DraftMaterial_str__void
typedef struct { void (*fn)(void *ctx, DraftMaterial, fl_str); void *ctx; } fl_fn_DraftMaterial_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftMaterial_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftJoint__void
#define FL_TYPE_fl_fn_DraftJoint__void
typedef struct { void (*fn)(void *ctx, DraftJoint); void *ctx; } fl_fn_DraftJoint__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftJoint__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f32_str__void
#define FL_TYPE_fl_fn_f32_str__void
typedef struct { void (*fn)(void *ctx, float, fl_str); void *ctx; } fl_fn_f32_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftChannel__void
#define FL_TYPE_fl_fn_DraftChannel__void
typedef struct { void (*fn)(void *ctx, DraftChannel); void *ctx; } fl_fn_DraftChannel__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftChannel__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f32__void
#define FL_TYPE_fl_fn_f32__void
typedef struct { void (*fn)(void *ctx, float); void *ctx; } fl_fn_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32__void) == FL_ALIGNOF(void *));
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
fl_arr_Stop__349 nemi_fdg_nav_find(fl_arr_Room rooms, fl_arr_Door__350 doors, fl_arr_Fix spot, fl_arr_Fix prices, uint64_t areas, Stop__349 from, Stop__349 to, int32_t start, int32_t end, fl_arr_Hop__351 hops, int64_t most, bool by_doors, fl_arr_Mark__352 marks, fl_arr_int state, int32_t turn, fl_arr_int row, fl_arr_int ways, fl_arr_Answer__354 answer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__355 nemi_fdg_nav_find_float(fl_arr_Room rooms, fl_arr_Door__356 doors, fl_arr_Float spot, fl_arr_Float prices, uint64_t areas, Stop__355 from, Stop__355 to, int32_t start, int32_t end, fl_arr_Hop__357 hops, int64_t most, bool by_doors, fl_arr_Mark__358 marks, fl_arr_int state, int32_t turn, fl_arr_int row, fl_arr_int ways, fl_arr_Answer__360 answer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__349 nemi_fdg_nav_pull(fl_arr_Room rooms, fl_arr_Door__350 doors, fl_arr_Fix spot, Stop__349 from, Stop__349 to, fl_arr_int ways, fl_arr_int row);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__355 nemi_fdg_nav_pull_float(fl_arr_Room rooms, fl_arr_Door__356 doors, fl_arr_Float spot, Stop__355 from, Stop__355 to, fl_arr_int ways, fl_arr_int row);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Rect nemi_fdg_nav_rooms(int32_t w, int32_t d, fl_arr_int first, fl_arr_Fix y, fl_arr_int area, bool flat, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Rect nemi_fdg_nav_rooms_float(int32_t w, int32_t d, fl_arr_int first, fl_arr_Float y, fl_arr_int area, bool flat, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Way__361 nemi_fdg_nav_ways(int32_t w, int32_t d, fl_arr_int first, fl_arr_Fix y, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link, fl_arr_Rect rooms, int32_t own);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Way__362 nemi_fdg_nav_ways_float(int32_t w, int32_t d, fl_arr_int first, fl_arr_Float y, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link, fl_arr_Rect rooms, int32_t own);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_nav_bends(fl_arr_Gate__363 gates);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_nav_bends_float(fl_arr_Gate__364 gates);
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
fl_arr_u8 nemi_fdg_road_cells(fl_arr_Fix net, fl_arr_str kinds, int32_t wide, int32_t high);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_road_cells_float(fl_arr_Float net, fl_arr_str kinds, int32_t wide, int32_t high);
bool nemi_fdg_texture_block(Format format, fl_arr_u8 data, fl_arr_u8 a2);
bool nemi_fdg_texture_picture(Format format, fl_arr_u8 data, int32_t width, int32_t height, bool solid, fl_arr_u8 a5);
int32_t nemi_fdg_ktx2_open(fl_arr_u8 file, Texture *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_ktx2_level(fl_arr_u8 file, Texture t, int32_t level, fl_arr_u8 a3); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_dds_open(fl_arr_u8 file, Texture *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_dds_level(fl_arr_u8 file, Texture t, int32_t level, fl_arr_u8 a3); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int64_t nemi_fdg_texture_level_size(Texture t, int32_t level);
int32_t nemi_fdg_dds_picture_open(fl_arr_u8 file, Texture *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_dds_picture(fl_arr_u8 file, Texture t, fl_arr_u8 a2, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_blp(fl_arr_u8 file, fl_arr_int size);
bool nemi_fdg_texture_pack_level(fl_arr_u8 rgba, int32_t width, int32_t height, Format format, fl_arr_u8 a4);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_texture_half(fl_arr_u8 rgba, int32_t width, int32_t height, bool colour, bool normal);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_texture_pack(fl_arr_u8 rgba, int32_t width, int32_t height, Format format, bool colour, bool normal, bool mips, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_texture_wrap(int32_t width, int32_t height, Format format, bool colour, int32_t levels, fl_arr_u8 data, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
float nemi_fdg_texture_light(float v);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_3do(fl_str file, fl_str path, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int__void index, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_3ds(fl_str file, fl_str path, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int__void index, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_mdl(fl_str file, fl_str path, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int__void index, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_mdx(fl_str file, fl_str path, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int__void index, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_obj(fl_str file, fl_str path, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int__void index, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_ply(fl_str file, fl_str path, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int__void index, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_stl(fl_str file, fl_str path, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int__void index, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_vox(fl_str file, fl_str path, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int__void index, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_vxl(fl_str file, fl_str path, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int__void index, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_model_tangents(fl_arr_DraftVertex vertices, fl_arr_int indices, int32_t first, int32_t count);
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
