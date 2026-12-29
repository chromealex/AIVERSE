// The numbers and layouts of Windows that window_win32.fdg, pads.fdg and vitals.fdg (engine/system/fledge) have by heart, held against the headers.
#if defined(_WIN64)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <psapi.h>
#include <xinput.h>
#include <cstddef>

#define AT(type, field, place) static_assert(offsetof(type, field) == place)
static_assert(WS_OVERLAPPEDWINDOW == 0xcf0000 && (WS_THICKFRAME | WS_MAXIMIZEBOX) == 0x50000 && WS_EX_NOACTIVATE == 0x8000000 && GWL_STYLE == -16 && GWL_EXSTYLE == -20 &&
              CW_USEDEFAULT == int(0x80000000) && (CS_OWNDC | CS_HREDRAW | CS_VREDRAW) == 0x23);
static_assert(sizeof(WNDCLASSEXW) == 80); AT(WNDCLASSEXW, style, 4); AT(WNDCLASSEXW, lpfnWndProc, 8); AT(WNDCLASSEXW, hInstance, 24); AT(WNDCLASSEXW, hIcon, 32);
AT(WNDCLASSEXW, hCursor, 40); AT(WNDCLASSEXW, hbrBackground, 48); AT(WNDCLASSEXW, lpszClassName, 64);
static_assert(SW_SHOWNOACTIVATE == 4 && SW_SHOWMAXIMIZED == 3 && SW_SHOW == 5 && SW_SHOWNORMAL == 1 && PM_REMOVE == 1 && WM_QUIT == 0x12 && sizeof(MSG) == 48); AT(MSG, message, 8);
static_assert(WM_MOUSEMOVE == 0x200 && WM_LBUTTONDOWN == 0x201 && WM_LBUTTONUP == 0x202 && WM_RBUTTONDOWN == 0x204 && WM_RBUTTONUP == 0x205 && WM_MBUTTONDOWN == 0x207 &&
              WM_MBUTTONUP == 0x208 && WM_MOUSEWHEEL == 0x20a && WM_MOUSEHWHEEL == 0x20e && WHEEL_DELTA == 120 && WM_INPUT == 0xff && WM_KEYDOWN == 0x100 && WM_KEYUP == 0x101 &&
              WM_CHAR == 0x102 && WM_SYSKEYDOWN == 0x104 && WM_SYSKEYUP == 0x105 && WM_SETCURSOR == 0x20 && HTCLIENT == 1 && WM_SIZE == 5 && WM_DPICHANGED == 0x2e0 &&
              WM_GETMINMAXINFO == 0x24 && WM_SIZING == 0x214 && WM_SETFOCUS == 7 && WM_KILLFOCUS == 8 && WM_CLOSE == 0x10);
static_assert(VK_SHIFT == 0x10 && VK_CONTROL == 0x11 && VK_MENU == 0x12 && VK_RSHIFT == 0xa1 && VK_LWIN == 0x5b && VK_RWIN == 0x5c && VK_F4 == 0x73 && VK_F11 == 0x7a && VK_RETURN == 0x0d);
AT(MINMAXINFO, ptMinTrackSize, 24);
static_assert((SWP_NOZORDER | SWP_NOACTIVATE) == 0x14 && (SWP_NOOWNERZORDER | SWP_FRAMECHANGED) == 0x220 &&
              (SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED) == 0x227 && MONITOR_DEFAULTTOPRIMARY == 1);
static_assert(sizeof(MONITORINFO) == 40 && sizeof(WINDOWPLACEMENT) == 44); AT(MONITORINFO, rcMonitor, 4);
static_assert(sizeof(RAWINPUTHEADER) == 24 && sizeof(RAWINPUT) == 48 && RID_INPUT == 0x10000003 && RIM_TYPEMOUSE == 0 && sizeof(RAWINPUTDEVICE) == 16 && RIDEV_REMOVE == 1);
AT(RAWINPUT, data.mouse.lLastX, 36); AT(RAWINPUT, data.mouse.lLastY, 40); AT(RAWINPUTDEVICE, dwFlags, 4); AT(RAWINPUTDEVICE, hwndTarget, 8);
static_assert(sizeof(BITMAPINFOHEADER) == 40 && sizeof(ICONINFO) == 32); AT(BITMAPINFOHEADER, biPlanes, 12); AT(BITMAPINFOHEADER, biBitCount, 14);
AT(ICONINFO, xHotspot, 4); AT(ICONINFO, yHotspot, 8); AT(ICONINFO, hbmMask, 16); AT(ICONINFO, hbmColor, 24);
static_assert(CF_UNICODETEXT == 13 && GMEM_MOVEABLE == 2 && MB_ICONERROR == 0x10 && CP_UTF8 == 65001);

static_assert(sizeof(XINPUT_STATE) == 16 && sizeof(XINPUT_VIBRATION) == 4); AT(XINPUT_STATE, Gamepad.wButtons, 4); AT(XINPUT_STATE, Gamepad.bLeftTrigger, 6);
AT(XINPUT_STATE, Gamepad.sThumbLX, 8); AT(XINPUT_STATE, Gamepad.sThumbRX, 12);
static_assert(XINPUT_GAMEPAD_DPAD_UP == 1 && XINPUT_GAMEPAD_DPAD_DOWN == 2 && XINPUT_GAMEPAD_DPAD_LEFT == 4 && XINPUT_GAMEPAD_DPAD_RIGHT == 8 && XINPUT_GAMEPAD_START == 0x10 &&
              XINPUT_GAMEPAD_BACK == 0x20 && XINPUT_GAMEPAD_LEFT_THUMB == 0x40 && XINPUT_GAMEPAD_RIGHT_THUMB == 0x80 && XINPUT_GAMEPAD_LEFT_SHOULDER == 0x100 &&
              XINPUT_GAMEPAD_RIGHT_SHOULDER == 0x200 && XINPUT_GAMEPAD_A == 0x1000 && XINPUT_GAMEPAD_B == 0x2000 && XINPUT_GAMEPAD_X == 0x4000 && XINPUT_GAMEPAD_Y == 0x8000);
static_assert(sizeof(PROCESS_MEMORY_COUNTERS) == 72 && sizeof(MEMORYSTATUSEX) == 64 && sizeof(OSVERSIONINFOW) == 276);
AT(PROCESS_MEMORY_COUNTERS, WorkingSetSize, 16); AT(MEMORYSTATUSEX, ullTotalPhys, 8); AT(MEMORYSTATUSEX, ullAvailPhys, 16); AT(OSVERSIONINFOW, dwMajorVersion, 4);
#endif
int main() { return 0; }
