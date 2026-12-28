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
typedef struct Stop__302 { Fix x; Fix y; Fix z; int32_t part; } Stop__302; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop__302) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop__302) == 8);
FL_STATIC_ASSERT(offsetof(Stop__302, x) == 0);
FL_STATIC_ASSERT(offsetof(Stop__302, y) == 8);
FL_STATIC_ASSERT(offsetof(Stop__302, z) == 16);
FL_STATIC_ASSERT(offsetof(Stop__302, part) == 24);
typedef struct Room { int32_t x0; int32_t z0; int32_t x1; int32_t z1; int32_t area; int32_t first; } Room; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Room) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Room) == 4);
FL_STATIC_ASSERT(offsetof(Room, x0) == 0);
FL_STATIC_ASSERT(offsetof(Room, z0) == 4);
FL_STATIC_ASSERT(offsetof(Room, x1) == 8);
FL_STATIC_ASSERT(offsetof(Room, z1) == 12);
FL_STATIC_ASSERT(offsetof(Room, area) == 16);
FL_STATIC_ASSERT(offsetof(Room, first) == 20);
typedef struct Door__303 { Fix line; Fix low; Fix high; Fix y; int32_t owner; int32_t to; int32_t marks; int32_t push_low; int32_t push_high; } Door__303; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Door__303) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Door__303) == 8);
FL_STATIC_ASSERT(offsetof(Door__303, line) == 0);
FL_STATIC_ASSERT(offsetof(Door__303, low) == 8);
FL_STATIC_ASSERT(offsetof(Door__303, high) == 16);
FL_STATIC_ASSERT(offsetof(Door__303, y) == 24);
FL_STATIC_ASSERT(offsetof(Door__303, owner) == 32);
FL_STATIC_ASSERT(offsetof(Door__303, to) == 36);
FL_STATIC_ASSERT(offsetof(Door__303, marks) == 40);
FL_STATIC_ASSERT(offsetof(Door__303, push_low) == 44);
FL_STATIC_ASSERT(offsetof(Door__303, push_high) == 48);
typedef struct Hop__304 { Fix x; Fix y; Fix z; Fix to_x; Fix to_y; Fix to_z; Fix cost; int32_t room; int32_t land; } Hop__304; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hop__304) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(Hop__304) == 8);
FL_STATIC_ASSERT(offsetof(Hop__304, x) == 0);
FL_STATIC_ASSERT(offsetof(Hop__304, y) == 8);
FL_STATIC_ASSERT(offsetof(Hop__304, z) == 16);
FL_STATIC_ASSERT(offsetof(Hop__304, to_x) == 24);
FL_STATIC_ASSERT(offsetof(Hop__304, to_y) == 32);
FL_STATIC_ASSERT(offsetof(Hop__304, to_z) == 40);
FL_STATIC_ASSERT(offsetof(Hop__304, cost) == 48);
FL_STATIC_ASSERT(offsetof(Hop__304, room) == 56);
FL_STATIC_ASSERT(offsetof(Hop__304, land) == 60);
typedef struct Flat__306 { Fix x; Fix y; } Flat__306; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__306) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__306) == 8);
FL_STATIC_ASSERT(offsetof(Flat__306, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__306, y) == 8);
typedef struct Mark__305 { Fix cost; Flat__306 at; int32_t from; int32_t by; } Mark__305; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mark__305) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Mark__305) == 8);
FL_STATIC_ASSERT(offsetof(Mark__305, cost) == 0);
FL_STATIC_ASSERT(offsetof(Mark__305, at) == 8);
FL_STATIC_ASSERT(offsetof(Mark__305, from) == 24);
FL_STATIC_ASSERT(offsetof(Mark__305, by) == 28);
typedef struct Answer__307 { Fix cost; int32_t rooms; int32_t visits; } Answer__307; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Answer__307) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Answer__307) == 8);
FL_STATIC_ASSERT(offsetof(Answer__307, cost) == 0);
FL_STATIC_ASSERT(offsetof(Answer__307, rooms) == 8);
FL_STATIC_ASSERT(offsetof(Answer__307, visits) == 12);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct Stop__308 { Float x; Float y; Float z; int32_t part; } Stop__308; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop__308) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop__308) == 8);
FL_STATIC_ASSERT(offsetof(Stop__308, x) == 0);
FL_STATIC_ASSERT(offsetof(Stop__308, y) == 8);
FL_STATIC_ASSERT(offsetof(Stop__308, z) == 16);
FL_STATIC_ASSERT(offsetof(Stop__308, part) == 24);
typedef struct Door__309 { Float line; Float low; Float high; Float y; int32_t owner; int32_t to; int32_t marks; int32_t push_low; int32_t push_high; } Door__309; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Door__309) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Door__309) == 8);
FL_STATIC_ASSERT(offsetof(Door__309, line) == 0);
FL_STATIC_ASSERT(offsetof(Door__309, low) == 8);
FL_STATIC_ASSERT(offsetof(Door__309, high) == 16);
FL_STATIC_ASSERT(offsetof(Door__309, y) == 24);
FL_STATIC_ASSERT(offsetof(Door__309, owner) == 32);
FL_STATIC_ASSERT(offsetof(Door__309, to) == 36);
FL_STATIC_ASSERT(offsetof(Door__309, marks) == 40);
FL_STATIC_ASSERT(offsetof(Door__309, push_low) == 44);
FL_STATIC_ASSERT(offsetof(Door__309, push_high) == 48);
typedef struct Hop__310 { Float x; Float y; Float z; Float to_x; Float to_y; Float to_z; Float cost; int32_t room; int32_t land; } Hop__310; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hop__310) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(Hop__310) == 8);
FL_STATIC_ASSERT(offsetof(Hop__310, x) == 0);
FL_STATIC_ASSERT(offsetof(Hop__310, y) == 8);
FL_STATIC_ASSERT(offsetof(Hop__310, z) == 16);
FL_STATIC_ASSERT(offsetof(Hop__310, to_x) == 24);
FL_STATIC_ASSERT(offsetof(Hop__310, to_y) == 32);
FL_STATIC_ASSERT(offsetof(Hop__310, to_z) == 40);
FL_STATIC_ASSERT(offsetof(Hop__310, cost) == 48);
FL_STATIC_ASSERT(offsetof(Hop__310, room) == 56);
FL_STATIC_ASSERT(offsetof(Hop__310, land) == 60);
typedef struct Flat__312 { Float x; Float y; } Flat__312; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__312) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__312) == 8);
FL_STATIC_ASSERT(offsetof(Flat__312, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__312, y) == 8);
typedef struct Mark__311 { Float cost; Flat__312 at; int32_t from; int32_t by; } Mark__311; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mark__311) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Mark__311) == 8);
FL_STATIC_ASSERT(offsetof(Mark__311, cost) == 0);
FL_STATIC_ASSERT(offsetof(Mark__311, at) == 8);
FL_STATIC_ASSERT(offsetof(Mark__311, from) == 24);
FL_STATIC_ASSERT(offsetof(Mark__311, by) == 28);
typedef struct Answer__313 { Float cost; int32_t rooms; int32_t visits; } Answer__313; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Answer__313) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Answer__313) == 8);
FL_STATIC_ASSERT(offsetof(Answer__313, cost) == 0);
FL_STATIC_ASSERT(offsetof(Answer__313, rooms) == 8);
FL_STATIC_ASSERT(offsetof(Answer__313, visits) == 12);
typedef struct Rect { int32_t x0; int32_t z0; int32_t x1; int32_t z1; int32_t span; } Rect; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Rect) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Rect) == 4);
FL_STATIC_ASSERT(offsetof(Rect, x0) == 0);
FL_STATIC_ASSERT(offsetof(Rect, z0) == 4);
FL_STATIC_ASSERT(offsetof(Rect, x1) == 8);
FL_STATIC_ASSERT(offsetof(Rect, z1) == 12);
FL_STATIC_ASSERT(offsetof(Rect, span) == 16);
typedef struct Way__314 { Fix y; int32_t room; int32_t owner; int32_t low; int32_t high; int32_t marks; int32_t push_low; int32_t push_high; } Way__314; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way__314) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Way__314) == 8);
FL_STATIC_ASSERT(offsetof(Way__314, y) == 0);
FL_STATIC_ASSERT(offsetof(Way__314, room) == 8);
FL_STATIC_ASSERT(offsetof(Way__314, owner) == 12);
FL_STATIC_ASSERT(offsetof(Way__314, low) == 16);
FL_STATIC_ASSERT(offsetof(Way__314, high) == 20);
FL_STATIC_ASSERT(offsetof(Way__314, marks) == 24);
FL_STATIC_ASSERT(offsetof(Way__314, push_low) == 28);
FL_STATIC_ASSERT(offsetof(Way__314, push_high) == 32);
typedef struct Way__315 { Float y; int32_t room; int32_t owner; int32_t low; int32_t high; int32_t marks; int32_t push_low; int32_t push_high; } Way__315; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way__315) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Way__315) == 8);
FL_STATIC_ASSERT(offsetof(Way__315, y) == 0);
FL_STATIC_ASSERT(offsetof(Way__315, room) == 8);
FL_STATIC_ASSERT(offsetof(Way__315, owner) == 12);
FL_STATIC_ASSERT(offsetof(Way__315, low) == 16);
FL_STATIC_ASSERT(offsetof(Way__315, high) == 20);
FL_STATIC_ASSERT(offsetof(Way__315, marks) == 24);
FL_STATIC_ASSERT(offsetof(Way__315, push_low) == 28);
FL_STATIC_ASSERT(offsetof(Way__315, push_high) == 32);
typedef struct Gate__316 { Flat__306 left; Flat__306 right; } Gate__316; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Gate__316) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Gate__316) == 8);
FL_STATIC_ASSERT(offsetof(Gate__316, left) == 0);
FL_STATIC_ASSERT(offsetof(Gate__316, right) == 16);
typedef struct Gate__317 { Flat__312 left; Flat__312 right; } Gate__317; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Gate__317) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Gate__317) == 8);
FL_STATIC_ASSERT(offsetof(Gate__317, left) == 0);
FL_STATIC_ASSERT(offsetof(Gate__317, right) == 16);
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
typedef struct heat_Traits { float capacity; float liquid_capacity; float melts; float latent; float boils; float vapour; float conducts; float liquid_conducts; int32_t stiff; int32_t colour; int32_t liquid_colour; } heat_Traits; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(heat_Traits) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(heat_Traits) == 4);
FL_STATIC_ASSERT(offsetof(heat_Traits, capacity) == 0);
FL_STATIC_ASSERT(offsetof(heat_Traits, liquid_capacity) == 4);
FL_STATIC_ASSERT(offsetof(heat_Traits, melts) == 8);
FL_STATIC_ASSERT(offsetof(heat_Traits, latent) == 12);
FL_STATIC_ASSERT(offsetof(heat_Traits, boils) == 16);
FL_STATIC_ASSERT(offsetof(heat_Traits, vapour) == 20);
FL_STATIC_ASSERT(offsetof(heat_Traits, conducts) == 24);
FL_STATIC_ASSERT(offsetof(heat_Traits, liquid_conducts) == 28);
FL_STATIC_ASSERT(offsetof(heat_Traits, stiff) == 32);
FL_STATIC_ASSERT(offsetof(heat_Traits, colour) == 36);
FL_STATIC_ASSERT(offsetof(heat_Traits, liquid_colour) == 40);
typedef struct heat_Config { int32_t nx; int32_t ny; int32_t nz; float cell; float seconds; float speed; float ambient; float exchange; bool warm_ground; bool drains; } heat_Config; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(heat_Config) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(heat_Config) == 4);
FL_STATIC_ASSERT(offsetof(heat_Config, nx) == 0);
FL_STATIC_ASSERT(offsetof(heat_Config, ny) == 4);
FL_STATIC_ASSERT(offsetof(heat_Config, nz) == 8);
FL_STATIC_ASSERT(offsetof(heat_Config, cell) == 12);
FL_STATIC_ASSERT(offsetof(heat_Config, seconds) == 16);
FL_STATIC_ASSERT(offsetof(heat_Config, speed) == 20);
FL_STATIC_ASSERT(offsetof(heat_Config, ambient) == 24);
FL_STATIC_ASSERT(offsetof(heat_Config, exchange) == 28);
FL_STATIC_ASSERT(offsetof(heat_Config, warm_ground) == 32);
FL_STATIC_ASSERT(offsetof(heat_Config, drains) == 33);
typedef struct Law { int32_t solid_rate; int32_t liquid_rate; int32_t melts; int32_t melt_from; int32_t melt_to; int32_t boils; int32_t boil_from; int32_t boil_to; int32_t solid_flow; int32_t liquid_flow; } Law; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(Law) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Law) == 4);
FL_STATIC_ASSERT(offsetof(Law, solid_rate) == 0);
FL_STATIC_ASSERT(offsetof(Law, liquid_rate) == 4);
FL_STATIC_ASSERT(offsetof(Law, melts) == 8);
FL_STATIC_ASSERT(offsetof(Law, melt_from) == 12);
FL_STATIC_ASSERT(offsetof(Law, melt_to) == 16);
FL_STATIC_ASSERT(offsetof(Law, boils) == 20);
FL_STATIC_ASSERT(offsetof(Law, boil_from) == 24);
FL_STATIC_ASSERT(offsetof(Law, boil_to) == 28);
FL_STATIC_ASSERT(offsetof(Law, solid_flow) == 32);
FL_STATIC_ASSERT(offsetof(Law, liquid_flow) == 36);
typedef struct soft_ground_Traits { float soft; float stiff; float aside; float slope; float wall; int32_t lazy; int32_t colour; int32_t packed_colour; } soft_ground_Traits; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(soft_ground_Traits) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(soft_ground_Traits) == 4);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, soft) == 0);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, stiff) == 4);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, aside) == 8);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, slope) == 12);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, wall) == 16);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, lazy) == 20);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, colour) == 24);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, packed_colour) == 28);
typedef struct Track { float height; float sink; int32_t cells; bool carried; } Track; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(Track) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Track) == 4);
FL_STATIC_ASSERT(offsetof(Track, height) == 0);
FL_STATIC_ASSERT(offsetof(Track, sink) == 4);
FL_STATIC_ASSERT(offsetof(Track, cells) == 8);
FL_STATIC_ASSERT(offsetof(Track, carried) == 12);
typedef struct Tool { uint8_t shape; float x; float z; float ax; float az; float width; float length; float radius; float load; float lowest; } Tool; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(Tool) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Tool) == 4);
FL_STATIC_ASSERT(offsetof(Tool, shape) == 0);
FL_STATIC_ASSERT(offsetof(Tool, x) == 4);
FL_STATIC_ASSERT(offsetof(Tool, z) == 8);
FL_STATIC_ASSERT(offsetof(Tool, ax) == 12);
FL_STATIC_ASSERT(offsetof(Tool, az) == 16);
FL_STATIC_ASSERT(offsetof(Tool, width) == 20);
FL_STATIC_ASSERT(offsetof(Tool, length) == 24);
FL_STATIC_ASSERT(offsetof(Tool, radius) == 28);
FL_STATIC_ASSERT(offsetof(Tool, load) == 32);
FL_STATIC_ASSERT(offsetof(Tool, lowest) == 36);
typedef struct soft_body_Traits { float density; float stiff; float damping; float yield; float creep; float friction; int32_t colour; } soft_body_Traits; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(soft_body_Traits) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(soft_body_Traits) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, density) == 0);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, stiff) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, damping) == 8);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, yield) == 12);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, creep) == 16);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, friction) == 20);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, colour) == 24);
typedef struct soft_body_Config { float x; float y; float z; float width; float height; float length; int32_t nx; int32_t ny; int32_t nz; float sx; float sy; float sz; } soft_body_Config; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(soft_body_Config) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(soft_body_Config) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Config, x) == 0);
FL_STATIC_ASSERT(offsetof(soft_body_Config, y) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Config, z) == 8);
FL_STATIC_ASSERT(offsetof(soft_body_Config, width) == 12);
FL_STATIC_ASSERT(offsetof(soft_body_Config, height) == 16);
FL_STATIC_ASSERT(offsetof(soft_body_Config, length) == 20);
FL_STATIC_ASSERT(offsetof(soft_body_Config, nx) == 24);
FL_STATIC_ASSERT(offsetof(soft_body_Config, ny) == 28);
FL_STATIC_ASSERT(offsetof(soft_body_Config, nz) == 32);
FL_STATIC_ASSERT(offsetof(soft_body_Config, sx) == 36);
FL_STATIC_ASSERT(offsetof(soft_body_Config, sy) == 40);
FL_STATIC_ASSERT(offsetof(soft_body_Config, sz) == 44);
typedef struct soft_body_Link { int32_t a; int32_t b; int32_t first; int32_t rest; } soft_body_Link; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(soft_body_Link) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(soft_body_Link) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Link, a) == 0);
FL_STATIC_ASSERT(offsetof(soft_body_Link, b) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Link, first) == 8);
FL_STATIC_ASSERT(offsetof(soft_body_Link, rest) == 12);
typedef struct soft_body_Point { int32_t x; int32_t y; int32_t z; } soft_body_Point; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(soft_body_Point) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(soft_body_Point) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Point, x) == 0);
FL_STATIC_ASSERT(offsetof(soft_body_Point, y) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Point, z) == 8);
typedef struct Press { uint8_t shape; float x; float y; float z; float a; float b; float c; } Press; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(Press) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Press) == 4);
FL_STATIC_ASSERT(offsetof(Press, shape) == 0);
FL_STATIC_ASSERT(offsetof(Press, x) == 4);
FL_STATIC_ASSERT(offsetof(Press, y) == 8);
FL_STATIC_ASSERT(offsetof(Press, z) == 12);
FL_STATIC_ASSERT(offsetof(Press, a) == 16);
FL_STATIC_ASSERT(offsetof(Press, b) == 20);
FL_STATIC_ASSERT(offsetof(Press, c) == 24);
typedef struct Three__318 { Fix x; Fix y; Fix z; } Three__318; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Three__318) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Three__318) == 8);
FL_STATIC_ASSERT(offsetof(Three__318, x) == 0);
FL_STATIC_ASSERT(offsetof(Three__318, y) == 8);
FL_STATIC_ASSERT(offsetof(Three__318, z) == 16);
typedef struct Three__319 { Float x; Float y; Float z; } Three__319; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Three__319) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Three__319) == 8);
FL_STATIC_ASSERT(offsetof(Three__319, x) == 0);
FL_STATIC_ASSERT(offsetof(Three__319, y) == 8);
FL_STATIC_ASSERT(offsetof(Three__319, z) == 16);
typedef struct Samples { int32_t nx; int32_t ny; int32_t nz; float x; float y; float z; float step; float iso; } Samples; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Samples) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Samples) == 4);
FL_STATIC_ASSERT(offsetof(Samples, nx) == 0);
FL_STATIC_ASSERT(offsetof(Samples, ny) == 4);
FL_STATIC_ASSERT(offsetof(Samples, nz) == 8);
FL_STATIC_ASSERT(offsetof(Samples, x) == 12);
FL_STATIC_ASSERT(offsetof(Samples, y) == 16);
FL_STATIC_ASSERT(offsetof(Samples, z) == 20);
FL_STATIC_ASSERT(offsetof(Samples, step) == 24);
FL_STATIC_ASSERT(offsetof(Samples, iso) == 28);
typedef struct cloth_Traits { int32_t cells; int32_t substeps; int32_t rounds; float width; float height; float mass; float stretch; float bend; float damping; float thickness; } cloth_Traits; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(cloth_Traits) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(cloth_Traits) == 4);
FL_STATIC_ASSERT(offsetof(cloth_Traits, cells) == 0);
FL_STATIC_ASSERT(offsetof(cloth_Traits, substeps) == 4);
FL_STATIC_ASSERT(offsetof(cloth_Traits, rounds) == 8);
FL_STATIC_ASSERT(offsetof(cloth_Traits, width) == 12);
FL_STATIC_ASSERT(offsetof(cloth_Traits, height) == 16);
FL_STATIC_ASSERT(offsetof(cloth_Traits, mass) == 20);
FL_STATIC_ASSERT(offsetof(cloth_Traits, stretch) == 24);
FL_STATIC_ASSERT(offsetof(cloth_Traits, bend) == 28);
FL_STATIC_ASSERT(offsetof(cloth_Traits, damping) == 32);
FL_STATIC_ASSERT(offsetof(cloth_Traits, thickness) == 36);
typedef struct cloth_Link { uint32_t a; uint32_t b; float rest; float softness; bool over; } cloth_Link; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(cloth_Link) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(cloth_Link) == 4);
FL_STATIC_ASSERT(offsetof(cloth_Link, a) == 0);
FL_STATIC_ASSERT(offsetof(cloth_Link, b) == 4);
FL_STATIC_ASSERT(offsetof(cloth_Link, rest) == 8);
FL_STATIC_ASSERT(offsetof(cloth_Link, softness) == 12);
FL_STATIC_ASSERT(offsetof(cloth_Link, over) == 16);
typedef struct Air { float pull_x; float pull_y; float pull_z; float pin_x; float pin_y; float pin_z; float floor; } Air; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Air) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Air) == 4);
FL_STATIC_ASSERT(offsetof(Air, pull_x) == 0);
FL_STATIC_ASSERT(offsetof(Air, pull_y) == 4);
FL_STATIC_ASSERT(offsetof(Air, pull_z) == 8);
FL_STATIC_ASSERT(offsetof(Air, pin_x) == 12);
FL_STATIC_ASSERT(offsetof(Air, pin_y) == 16);
FL_STATIC_ASSERT(offsetof(Air, pin_z) == 20);
FL_STATIC_ASSERT(offsetof(Air, floor) == 24);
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
#ifndef FL_TYPE_fl_arr_Stop__302
#define FL_TYPE_fl_arr_Stop__302
typedef struct { Stop__302 *ptr; int64_t len; } fl_arr_Stop__302;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop__302) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Room
#define FL_TYPE_fl_arr_Room
typedef struct { Room *ptr; int64_t len; } fl_arr_Room;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Room) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Door__303
#define FL_TYPE_fl_arr_Door__303
typedef struct { Door__303 *ptr; int64_t len; } fl_arr_Door__303;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Door__303) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Hop__304
#define FL_TYPE_fl_arr_Hop__304
typedef struct { Hop__304 *ptr; int64_t len; } fl_arr_Hop__304;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Hop__304) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mark__305
#define FL_TYPE_fl_arr_Mark__305
typedef struct { Mark__305 *ptr; int64_t len; } fl_arr_Mark__305;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mark__305) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Answer__307
#define FL_TYPE_fl_arr_Answer__307
typedef struct { Answer__307 *ptr; int64_t len; } fl_arr_Answer__307;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Answer__307) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Stop__308
#define FL_TYPE_fl_arr_Stop__308
typedef struct { Stop__308 *ptr; int64_t len; } fl_arr_Stop__308;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop__308) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Door__309
#define FL_TYPE_fl_arr_Door__309
typedef struct { Door__309 *ptr; int64_t len; } fl_arr_Door__309;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Door__309) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Hop__310
#define FL_TYPE_fl_arr_Hop__310
typedef struct { Hop__310 *ptr; int64_t len; } fl_arr_Hop__310;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Hop__310) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mark__311
#define FL_TYPE_fl_arr_Mark__311
typedef struct { Mark__311 *ptr; int64_t len; } fl_arr_Mark__311;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mark__311) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Answer__313
#define FL_TYPE_fl_arr_Answer__313
typedef struct { Answer__313 *ptr; int64_t len; } fl_arr_Answer__313;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Answer__313) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_Way__314
#define FL_TYPE_fl_arr_Way__314
typedef struct { Way__314 *ptr; int64_t len; } fl_arr_Way__314;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Way__314) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Way__315
#define FL_TYPE_fl_arr_Way__315
typedef struct { Way__315 *ptr; int64_t len; } fl_arr_Way__315;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Way__315) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Gate__316
#define FL_TYPE_fl_arr_Gate__316
typedef struct { Gate__316 *ptr; int64_t len; } fl_arr_Gate__316;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Gate__316) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Gate__317
#define FL_TYPE_fl_arr_Gate__317
typedef struct { Gate__317 *ptr; int64_t len; } fl_arr_Gate__317;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Gate__317) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_heat_Traits
#define FL_TYPE_fl_arr_heat_Traits
typedef struct { heat_Traits *ptr; int64_t len; } fl_arr_heat_Traits;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_heat_Traits) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Law
#define FL_TYPE_fl_arr_Law
typedef struct { Law *ptr; int64_t len; } fl_arr_Law;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Law) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_soft_ground_Traits
#define FL_TYPE_fl_arr_soft_ground_Traits
typedef struct { soft_ground_Traits *ptr; int64_t len; } fl_arr_soft_ground_Traits;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_soft_ground_Traits) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_soft_body_Traits
#define FL_TYPE_fl_arr_soft_body_Traits
typedef struct { soft_body_Traits *ptr; int64_t len; } fl_arr_soft_body_Traits;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_soft_body_Traits) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_soft_body_Link
#define FL_TYPE_fl_arr_soft_body_Link
typedef struct { soft_body_Link *ptr; int64_t len; } fl_arr_soft_body_Link;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_soft_body_Link) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_soft_body_Point
#define FL_TYPE_fl_arr_soft_body_Point
typedef struct { soft_body_Point *ptr; int64_t len; } fl_arr_soft_body_Point;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_soft_body_Point) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Press
#define FL_TYPE_fl_arr_Press
typedef struct { Press *ptr; int64_t len; } fl_arr_Press;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Press) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_cloth_Link
#define FL_TYPE_fl_arr_cloth_Link
typedef struct { cloth_Link *ptr; int64_t len; } fl_arr_cloth_Link;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_cloth_Link) == FL_ALIGNOF(int64_t));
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
fl_arr_Stop__302 nemi_fdg_nav_find(fl_arr_Room rooms, fl_arr_Door__303 doors, fl_arr_Fix spot, fl_arr_Fix prices, uint64_t areas, Stop__302 from, Stop__302 to, int32_t start, int32_t end, fl_arr_Hop__304 hops, int64_t most, bool by_doors, fl_arr_Mark__305 marks, fl_arr_int state, int32_t turn, fl_arr_int row, fl_arr_int ways, fl_arr_Answer__307 answer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__308 nemi_fdg_nav_find_float(fl_arr_Room rooms, fl_arr_Door__309 doors, fl_arr_Float spot, fl_arr_Float prices, uint64_t areas, Stop__308 from, Stop__308 to, int32_t start, int32_t end, fl_arr_Hop__310 hops, int64_t most, bool by_doors, fl_arr_Mark__311 marks, fl_arr_int state, int32_t turn, fl_arr_int row, fl_arr_int ways, fl_arr_Answer__313 answer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__302 nemi_fdg_nav_pull(fl_arr_Room rooms, fl_arr_Door__303 doors, fl_arr_Fix spot, Stop__302 from, Stop__302 to, fl_arr_int ways, fl_arr_int row);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__308 nemi_fdg_nav_pull_float(fl_arr_Room rooms, fl_arr_Door__309 doors, fl_arr_Float spot, Stop__308 from, Stop__308 to, fl_arr_int ways, fl_arr_int row);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Rect nemi_fdg_nav_rooms(int32_t w, int32_t d, fl_arr_int first, fl_arr_Fix y, fl_arr_int area, bool flat, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Rect nemi_fdg_nav_rooms_float(int32_t w, int32_t d, fl_arr_int first, fl_arr_Float y, fl_arr_int area, bool flat, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Way__314 nemi_fdg_nav_ways(int32_t w, int32_t d, fl_arr_int first, fl_arr_Fix y, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link, fl_arr_Rect rooms, int32_t own);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Way__315 nemi_fdg_nav_ways_float(int32_t w, int32_t d, fl_arr_int first, fl_arr_Float y, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link, fl_arr_Rect rooms, int32_t own);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_nav_bends(fl_arr_Gate__316 gates);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_nav_bends_float(fl_arr_Gate__317 gates);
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
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_heat_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_heat_Traits nemi_fdg_heat_traits(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_heat_problem(heat_Config c);
bool nemi_fdg_heat_sound(fl_arr_u8 matter, fl_arr_int energy);
uint64_t nemi_fdg_heat_checksum(fl_arr_u8 matter, fl_arr_int energy);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Law nemi_fdg_heat_rates(heat_Config c, int32_t used, fl_arr_int info);
void nemi_fdg_heat_fill(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, fl_arr_int from, fl_arr_int to, int32_t material, float kelvin);
void nemi_fdg_heat_blow(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, int32_t still, float x, float y, float z, float radius, float kelvin, float wind);
int32_t nemi_fdg_heat_temperature(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, int32_t i);
void nemi_fdg_heat_temperatures(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, fl_arr_int a7);
void nemi_fdg_heat_conduct(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, int32_t passes, int32_t still);
void nemi_fdg_heat_settle(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, int64_t tick, fl_arr_int report);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_ground_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_soft_ground_Traits nemi_fdg_ground_traits(void);
int32_t nemi_fdg_ground_fixed(double metres);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_ground_limits(soft_ground_Traits m, float cell);
bool nemi_fdg_ground_sound(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state);
uint64_t nemi_fdg_ground_checksum(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state);
void nemi_fdg_ground_heap(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state, float x, float z, float radius, float up);
void nemi_fdg_ground_fall(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state, float up);
float nemi_fdg_ground_height(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state, float x, float z);
Track nemi_fdg_ground_press(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state, Tool t);
bool nemi_fdg_ground_step(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_soft_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_soft_body_Traits nemi_fdg_soft_traits(void);
bool nemi_fdg_soft_possible(soft_body_Config c);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_soft_body_Link nemi_fdg_soft_build(soft_body_Config c, fl_arr_soft_body_Point points, fl_arr_soft_body_Point speed);
bool nemi_fdg_soft_sound(fl_arr_soft_body_Link links);
float nemi_fdg_soft_dent(fl_arr_soft_body_Link links);
uint64_t nemi_fdg_soft_checksum(fl_arr_soft_body_Point points, fl_arr_soft_body_Point speed, fl_arr_soft_body_Link links);
float nemi_fdg_soft_step(soft_body_Config c, soft_body_Traits m, fl_arr_soft_body_Point points, fl_arr_soft_body_Point speed, fl_arr_soft_body_Link links, fl_arr_long carried, float seconds, fl_arr_Press presses, fl_arr_long weight, fl_arr_int size, float cell, soft_ground_Traits ground, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state);
void nemi_fdg_lattice_step(fl_arr_int size, Fix omega, fl_arr_u32 solid, fl_arr_Fix cells, fl_arr_Fix smoke, fl_arr_Fix next);
void nemi_fdg_lattice_step_float(fl_arr_int size, Float omega, fl_arr_u32 solid, fl_arr_Float cells, fl_arr_Float smoke, fl_arr_Float next);
void nemi_fdg_lattice_blow(fl_arr_int size, Fix omega, fl_arr_u32 solid, fl_arr_Fix cells, fl_arr_Fix smoke, fl_arr_Fix next);
void nemi_fdg_lattice_blow_float(fl_arr_int size, Float omega, fl_arr_u32 solid, fl_arr_Float cells, fl_arr_Float smoke, fl_arr_Float next);
void nemi_fdg_lattice_rest(Fix density, Three__318 u, fl_arr_Fix a2);
void nemi_fdg_lattice_rest_float(Float density, Three__319 u, fl_arr_Float a2);
bool nemi_fdg_liquid_possible(fl_arr_Fix setup, fl_arr_int counts);
bool nemi_fdg_liquid_possible_float(fl_arr_Float setup, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_liquid_numbers(fl_arr_Fix setup, fl_arr_int counts, fl_arr_int cells);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_liquid_numbers_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_int cells);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_liquid_zone(fl_arr_Fix setup, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_liquid_zone_float(fl_arr_Float setup, fl_arr_int counts);
Three__318 nemi_fdg_liquid_placed(fl_arr_Fix setup, fl_arr_int counts, fl_arr_Fix numbers, Three__318 world);
Three__319 nemi_fdg_liquid_placed_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_Float numbers, Three__319 world);
void nemi_fdg_liquid_kept(fl_arr_Fix numbers, fl_arr_Fix places);
void nemi_fdg_liquid_kept_float(fl_arr_Float numbers, fl_arr_Float places);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_liquid_fill(fl_arr_Fix setup, fl_arr_int counts, Three__318 low, Three__318 high, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_liquid_fill_float(fl_arr_Float setup, fl_arr_int counts, Three__319 low, Three__319 high, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_liquid_emit(fl_arr_Fix setup, fl_arr_int counts, Three__318 at, Three__318 speed, Fix radius, fl_arr_Fix travel);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_liquid_emit_float(fl_arr_Float setup, fl_arr_int counts, Three__319 at, Three__319 speed, Float radius, fl_arr_Float travel);
bool nemi_fdg_liquid_ground(fl_arr_int solid, fl_arr_Fix solid_at, fl_arr_Fix solid_values, Three__318 k, fl_arr_Fix a4);
bool nemi_fdg_liquid_ground_float(fl_arr_int solid, fl_arr_Float solid_at, fl_arr_Float solid_values, Three__319 k, fl_arr_Float a4);
void nemi_fdg_liquid_predict(fl_arr_Fix setup, fl_arr_int counts, fl_arr_Fix numbers, fl_arr_Fix place, fl_arr_Fix speed, fl_arr_u32 material, fl_arr_Fix warmth, fl_arr_Fix next, fl_arr_u32 rows, fl_arr_int solid, fl_arr_Fix solid_at, fl_arr_Fix solid_values, fl_arr_u32 shapes, fl_arr_Fix bodies, fl_arr_Fix push, fl_arr_u32 pushed, fl_arr_Fix pressure, fl_arr_Fix ratio, fl_arr_Fix pairs, fl_arr_Fix slopes, fl_arr_int points);
void nemi_fdg_liquid_predict_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_Float numbers, fl_arr_Float place, fl_arr_Float speed, fl_arr_u32 material, fl_arr_Float warmth, fl_arr_Float next, fl_arr_u32 rows, fl_arr_int solid, fl_arr_Float solid_at, fl_arr_Float solid_values, fl_arr_u32 shapes, fl_arr_Float bodies, fl_arr_Float push, fl_arr_u32 pushed, fl_arr_Float pressure, fl_arr_Float ratio, fl_arr_Float pairs, fl_arr_Float slopes, fl_arr_int points);
void nemi_fdg_liquid_solve(fl_arr_Fix setup, fl_arr_int counts, fl_arr_Fix numbers, fl_arr_Fix place, fl_arr_Fix speed, fl_arr_u32 material, fl_arr_Fix warmth, fl_arr_Fix next, fl_arr_u32 rows, fl_arr_int solid, fl_arr_Fix solid_at, fl_arr_Fix solid_values, fl_arr_u32 shapes, fl_arr_Fix bodies, fl_arr_Fix push, fl_arr_u32 pushed, fl_arr_Fix pressure, fl_arr_Fix ratio, fl_arr_Fix pairs, fl_arr_Fix slopes, fl_arr_Fix body_push);
void nemi_fdg_liquid_solve_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_Float numbers, fl_arr_Float place, fl_arr_Float speed, fl_arr_u32 material, fl_arr_Float warmth, fl_arr_Float next, fl_arr_u32 rows, fl_arr_int solid, fl_arr_Float solid_at, fl_arr_Float solid_values, fl_arr_u32 shapes, fl_arr_Float bodies, fl_arr_Float push, fl_arr_u32 pushed, fl_arr_Float pressure, fl_arr_Float ratio, fl_arr_Float pairs, fl_arr_Float slopes, fl_arr_Float body_push);
bool nemi_fdg_flip_water(fl_arr_Fix setup, fl_arr_int counts, int32_t kind);
bool nemi_fdg_flip_water_float(fl_arr_Float setup, fl_arr_int counts, int32_t kind);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_flip_cells(fl_arr_Fix setup, fl_arr_int counts, fl_arr_Fix numbers, fl_arr_Fix place, fl_arr_u32 material);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_flip_cells_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_Float numbers, fl_arr_Float place, fl_arr_u32 material);
bool nemi_fdg_flip_step(fl_arr_int size, fl_arr_Fix place, fl_arr_Fix speed, fl_arr_Fix twist, fl_arr_Fix pull, fl_arr_Fix low, fl_arr_Fix high, Fix dt, fl_arr_Fix faces, fl_arr_u32 wet, fl_arr_Fix pressure, int32_t rounds);
bool nemi_fdg_flip_step_float(fl_arr_int size, fl_arr_Float place, fl_arr_Float speed, fl_arr_Float twist, fl_arr_Float pull, fl_arr_Float low, fl_arr_Float high, Float dt, fl_arr_Float faces, fl_arr_u32 wet, fl_arr_Float pressure, int32_t rounds);
int32_t nemi_fdg_liquid_mesh_nodes(Samples grid, int64_t particles);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_liquid_mesh_cases(void);
bool nemi_fdg_liquid_mesh_build(Samples grid, fl_arr_f32 points, fl_arr_u32 table, fl_arr_f32 vertices, fl_arr_u32 cells);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_cloth_points(cloth_Traits t);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_cloth_Link nemi_fdg_cloth_links(cloth_Traits t, fl_arr_f32 rest);
float nemi_fdg_cloth_stretch(fl_arr_cloth_Link links, fl_arr_f32 place);
bool nemi_fdg_cloth_healthy(fl_arr_f32 place);
float nemi_fdg_cloth_step(cloth_Traits t, Air air, fl_arr_f32 capsules, fl_arr_cloth_Link links, fl_arr_f32 rest, fl_arr_f32 place, fl_arr_f32 before, fl_arr_f32 speed, fl_arr_f32 forces, fl_arr_f32 weights, float seconds);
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
