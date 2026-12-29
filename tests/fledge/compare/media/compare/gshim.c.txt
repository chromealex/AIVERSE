#define _GNU_SOURCE
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <linux/joystick.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// pads 0 and 2; pad 2 leaves after 60 reads; its event device has no motors when NOFF is set. The device files are pipes-free numbers.
enum { J0 = 900, E0 = 910 }; static int reads, tick; static unsigned rnd = 7; static int R(void) { return (int)((rnd = rnd * 1103515245u + 12345u) >> 16); }
static int op(const char* p, int fl) { int i; if (sscanf(p, "/dev/input/js%d", &i) == 1) { if (i == 0 || (i == 2 && reads < 60)) { fprintf(stderr, "open js%d %x\n", i, fl); return J0 + i; } errno = ENOENT; return -1; } if (sscanf(p, "/dev/input/event%d", &i) == 1) { fprintf(stderr, "open event%d %x\n", i, fl); return E0 + i; } return -2; }
#define REAL(n) static __typeof__(&n) o; if (!o) o = (__typeof__(o))dlsym(RTLD_NEXT, #n)
int open(const char* p, int fl, ...) { int r = op(p, fl); if (r != -2) return r; REAL(open); va_list a; va_start(a, fl); int m = va_arg(a, int); va_end(a); return o(p, fl, m); }
int close(int fd) { if (fd >= 900 && fd < 920) { fprintf(stderr, "close %d\n", fd); return 0; } REAL(close); return o(fd); }
DIR* opendir(const char* p) { int i; if (sscanf(p, "/sys/class/input/js%d/device", &i) == 1) { tick = 0; return (DIR*)(long)(0x1000 + i); } REAL(opendir); return o(p); }
struct dirent* readdir(DIR* d) { long i = (long)d - 0x1000; if (i >= 0 && i < 4) { static struct dirent e; const char* n[] = {"id", "power", "event", "eventX"}; if (tick >= 4) return NULL; if (tick == 2) sprintf(e.d_name, "event%ld", i); else strcpy(e.d_name, n[tick]); ++tick; return &e; } REAL(readdir); return o(d); }
int closedir(DIR* d) { long i = (long)d - 0x1000; if (i >= 0 && i < 4) { fprintf(stderr, "closedir\n"); return 0; } REAL(closedir); return o(d); }
ssize_t read(int fd, void* b, size_t n) { if (fd < 900 || fd >= 904) { REAL(read); return o(fd, b, n); } ++reads; if (fd == J0 + 2 && reads > 200) { errno = ENODEV; return -1; } if (R() % 4 == 0) { errno = EAGAIN; return -1; } struct js_event e = {0, (short)R(), (unsigned char)(R() % 5 == 0 ? 3 : 1 + R() % 2), (unsigned char)(R() % 12)}; if (R() % 6 == 0) e.value = (short)(R() % 2 ? 32767 : -32768); if (R() % 5 == 0) e.type |= 0x80; if (e.type & 1) e.value &= 1; memcpy(b, &e, sizeof e); return 8; }
ssize_t write(int fd, const void* b, size_t n) { if (fd < 900 || fd >= 920) { REAL(write); return o(fd, b, n); } const struct input_event* e = b; fprintf(stderr, "write %d %zu: %d %d %d\n", fd, n, e->type, e->code, e->value); return (ssize_t)n; }
int ioctl(int fd, unsigned long q, ...) { va_list a; va_start(a, q); void* p = va_arg(a, void*); va_end(a); if (fd < 900 || fd >= 920) { REAL(ioctl); return o(fd, q, p); }
 if (q == JSIOCGNAME(128)) { if (fd == J0 + 2) return errno = ENOTTY, -1; strcpy(p, "Pad of a test"); return 14; }
 if (q == EVIOCGBIT(EV_FF, 16)) { memset(p, 0, 16); if (!getenv("NOFF")) ((unsigned char*)p)[FF_RUMBLE / 8] |= 1 << FF_RUMBLE % 8; return 16; }
 if (q == EVIOCSFF) { struct ff_effect* e = p; fprintf(stderr, "effect %x %d %d %d %d %d\n", e->type, e->id, e->replay.length, e->replay.delay, e->u.rumble.strong_magnitude, e->u.rumble.weak_magnitude); static int sets; if (getenv("SETFAIL") && ++sets == 5) return errno = EINVAL, -1; if (e->id < 0) e->id = (short)(fd - E0 + 3); return 0; }
 fprintf(stderr, "ioctl %lx\n", q); return -1; }
