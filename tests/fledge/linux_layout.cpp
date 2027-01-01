// The numbers and layouts of Linux that camera_v4l2.fdg, pads.fdg, vitals.fdg and window_x11.fdg (engine/system/fledge) have by heart, held against
// the headers of the system.
#if defined(__linux__) && defined(__LP64__)
#include "engine/platform/Gamepad.h"
#include <dirent.h>
#include <fcntl.h>
#include <linux/input.h>
#include <linux/joystick.h>
#include <linux/videodev2.h>
#include <poll.h>
#include <sys/mman.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <EGL/egl.h>
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <cerrno>
#include <cstddef>

#define AT(type, field, place) static_assert(offsetof(type, field) == place)
static_assert(VIDIOC_QUERYCAP == 0x80685600 && VIDIOC_ENUM_FMT == 0xc0405602 && VIDIOC_S_FMT == 0xc0d05605 && VIDIOC_REQBUFS == 0xc0145608 &&
              VIDIOC_QUERYBUF == 0xc0585609 && VIDIOC_QBUF == 0xc058560f && VIDIOC_DQBUF == 0xc0585611 && VIDIOC_STREAMON == 0x40045612 &&
              VIDIOC_STREAMOFF == 0x40045613 && VIDIOC_S_PARM == 0xc0cc5616 && VIDIOC_ENUM_FRAMESIZES == 0xc02c564a && VIDIOC_ENUM_FRAMEINTERVALS == 0xc034564b);
static_assert(V4L2_PIX_FMT_NV12 == 0x3231564e && V4L2_PIX_FMT_YUYV == 0x56595559 && V4L2_PIX_FMT_MJPEG == 0x47504a4d && V4L2_BUF_TYPE_VIDEO_CAPTURE == 1 &&
              V4L2_MEMORY_MMAP == 1 && V4L2_FRMSIZE_TYPE_DISCRETE == 1 && V4L2_FRMIVAL_TYPE_DISCRETE == 1 && V4L2_FIELD_NONE == 1 && V4L2_QUANTIZATION_FULL_RANGE == 1 &&
              V4L2_CAP_VIDEO_CAPTURE == 1 && V4L2_CAP_STREAMING == 0x4000000 && V4L2_CAP_DEVICE_CAPS == 0x80000000 && V4L2_BUF_FLAG_ERROR == 0x40);
AT(v4l2_capability, card, 16); AT(v4l2_capability, capabilities, 84); AT(v4l2_capability, device_caps, 88);
AT(v4l2_fmtdesc, type, 4); AT(v4l2_fmtdesc, pixelformat, 44);
AT(v4l2_frmsizeenum, pixel_format, 4); AT(v4l2_frmsizeenum, type, 8); AT(v4l2_frmsizeenum, discrete.width, 12); AT(v4l2_frmsizeenum, discrete.height, 16);
AT(v4l2_frmsizeenum, stepwise.max_width, 16); AT(v4l2_frmsizeenum, stepwise.max_height, 28);
AT(v4l2_frmivalenum, width, 8); AT(v4l2_frmivalenum, height, 12); AT(v4l2_frmivalenum, type, 16); AT(v4l2_frmivalenum, discrete.numerator, 20);
AT(v4l2_frmivalenum, discrete.denominator, 24);
AT(v4l2_format, fmt.pix.width, 8); AT(v4l2_format, fmt.pix.height, 12); AT(v4l2_format, fmt.pix.pixelformat, 16); AT(v4l2_format, fmt.pix.field, 20);
AT(v4l2_format, fmt.pix.bytesperline, 24); AT(v4l2_format, fmt.pix.quantization, 48);
AT(v4l2_streamparm, parm.capture.timeperframe.numerator, 12); AT(v4l2_streamparm, parm.capture.timeperframe.denominator, 16);
AT(v4l2_requestbuffers, count, 0); AT(v4l2_requestbuffers, type, 4); AT(v4l2_requestbuffers, memory, 8);
AT(v4l2_buffer, type, 4); AT(v4l2_buffer, bytesused, 8); AT(v4l2_buffer, flags, 12); AT(v4l2_buffer, timestamp, 24); AT(v4l2_buffer, memory, 60);
AT(v4l2_buffer, m.offset, 64); AT(v4l2_buffer, length, 72);
static_assert((O_RDWR | O_NONBLOCK | O_CLOEXEC) == 0x80802 && O_CLOEXEC == 0x80000 && EAGAIN == 11 && EINTR == 4 && POLLIN == 1 && (PROT_READ | PROT_WRITE) == 3 && MAP_SHARED == 1);
AT(pollfd, events, 4);

static_assert(JSIOCGNAME(128) == 0x80806a13 && EVIOCGBIT(EV_FF, 16) == 0x80104535 && EVIOCSFF == 0x40304580 && FF_RUMBLE == 0x50 && EV_FF == 0x15);
static_assert(sizeof(js_event) == 8 && JS_EVENT_BUTTON == 1 && JS_EVENT_AXIS == 2); AT(js_event, value, 4); AT(js_event, type, 6); AT(js_event, number, 7);
static_assert(sizeof(ff_effect) == 48); AT(ff_effect, id, 2); AT(ff_effect, replay.length, 10); AT(ff_effect, u.rumble.strong_magnitude, 16);
AT(ff_effect, u.rumble.weak_magnitude, 18);
static_assert(sizeof(input_event) == 24); AT(input_event, type, 16); AT(input_event, code, 18); AT(input_event, value, 20);
AT(dirent, d_name, 19);
AT(utsname, release, 130);

using nemi::platform::PadAxis;
using nemi::platform::PadButton;
static_assert(int(PadAxis::LX) == 0 && int(PadAxis::LY) == 1 && int(PadAxis::RX) == 2 && int(PadAxis::RY) == 3 && int(PadAxis::LT) == 4 && int(PadAxis::RT) == 5);
static_assert(int(PadButton::A) == 0 && int(PadButton::B) == 1 && int(PadButton::X) == 2 && int(PadButton::Y) == 3 && int(PadButton::LB) == 4 && int(PadButton::RB) == 5 &&
              int(PadButton::Back) == 6 && int(PadButton::Start) == 7 && int(PadButton::LStick) == 8 && int(PadButton::RStick) == 9 && int(PadButton::Up) == 10 &&
              int(PadButton::Down) == 11 && int(PadButton::Left) == 12 && int(PadButton::Right) == 13 && int(PadButton::Guide) == 14 && nemi::platform::kMaxGamepads == 4);

static_assert(KeyPress == 2 && KeyRelease == 3 && ButtonPress == 4 && ButtonRelease == 5 && MotionNotify == 6 && FocusIn == 9 && FocusOut == 10 &&
              ConfigureNotify == 22 && ClientMessage == 33 && sizeof(XEvent) == 192);
static_assert((ExposureMask | KeyPressMask | KeyReleaseMask | ButtonPressMask | ButtonReleaseMask | PointerMotionMask | StructureNotifyMask | FocusChangeMask) == 0x22804f &&
              (SubstructureRedirectMask | SubstructureNotifyMask) == 0x180000 && (PointerMotionMask | ButtonPressMask | ButtonReleaseMask) == 0x4c);
static_assert(ShiftMask == 1 && ControlMask == 4 && Mod1Mask == 8 && Mod4Mask == 0x40 && Button1Mask == 0x100 && CWEventMask == 0x800 && InputOutput == 1);
static_assert(PMinSize == 0x10 && PMaxSize == 0x20 && PAspect == 0x80 && XA_CARDINAL == 6 && InputHint == 1 && (XIMPreeditNothing | XIMStatusNothing) == 0x408);
AT(XKeyEvent, x, 64); AT(XKeyEvent, y, 68); AT(XKeyEvent, state, 80); AT(XButtonEvent, x, 64); AT(XButtonEvent, state, 80); AT(XButtonEvent, button, 84);
AT(XMotionEvent, x, 64); AT(XMotionEvent, state, 80); AT(XConfigureEvent, width, 56); AT(XConfigureEvent, height, 60);
AT(XClientMessageEvent, window, 32); AT(XClientMessageEvent, message_type, 40); AT(XClientMessageEvent, format, 48); AT(XClientMessageEvent, data, 56);
AT(XSetWindowAttributes, event_mask, 72); static_assert(sizeof(XSetWindowAttributes) == 112 && sizeof(XWMHints) == 56 && sizeof(XColor) == 16);
AT(XSizeHints, min_width, 24); AT(XSizeHints, max_width, 32); AT(XSizeHints, min_aspect, 48); AT(XSizeHints, max_aspect, 56); static_assert(sizeof(XSizeHints) == 80);
AT(XWMHints, input, 8); AT(XColor, red, 8); AT(XColor, green, 10); AT(XColor, blue, 12);
static_assert(EGL_OPENGL_ES_API == 0x30a0 && EGL_OPENGL_API == 0x30a2 && EGL_RENDERABLE_TYPE == 0x3040 && EGL_OPENGL_BIT == 8 && EGL_OPENGL_ES3_BIT == 0x40 &&
              EGL_SURFACE_TYPE == 0x3033 && EGL_WINDOW_BIT == 4 && EGL_RED_SIZE == 0x3024 && EGL_GREEN_SIZE == 0x3023 && EGL_BLUE_SIZE == 0x3022 && EGL_DEPTH_SIZE == 0x3025 &&
              EGL_NONE == 0x3038 && EGL_CONTEXT_MAJOR_VERSION == 0x3098 && EGL_CONTEXT_MINOR_VERSION == 0x30fb && EGL_CONTEXT_OPENGL_PROFILE_MASK == 0x30fd &&
              EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT == 1);
#endif
int main() { return 0; }
