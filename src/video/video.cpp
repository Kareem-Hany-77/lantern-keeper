#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>
#include "video.h"
#include "video_backend.h"
#include "window.h"
#include "settings.h"
#include "config.h"
#include "sound.h"
#include "text.h"

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")     // GetStockObject (the black video box)

static const float HINT_STRIP = 44;     // the picture fills the window except this strip (skip hint)
static const int   SKIP_GRACE = 20;     // frames before a skip is accepted (a held ENTER must not skip)
static const wchar_t *NAMES[2]      = { L"intro", L"outro" };
static const wchar_t *EXTENSIONS[4] = { L"mp4", L"wmv", L"avi", L"mpg" };

enum Backend { BACK_NONE, BACK_MF, BACK_MCI };
static Backend backend = BACK_NONE;
static bool   active = false;
static HWND   parent = 0, box = 0;
static int    frames = 0;
static int    boxX = -1, boxY = -1, boxW = -1, boxH = -1;
static bool   prevDown = true;
static void (*done)() = 0;

// Problems go to video_log.txt (next to the exe) so a video that will not play can be diagnosed.
void VideoLog(const char *fmt, ...) {
	FILE *f = fopen("video_log.txt", "a");
	if (!f) return;
	va_list args;
	va_start(args, fmt);
	vfprintf(f, fmt, args);
	va_end(args);
	fputc('\n', f);
	fclose(f);
}

static bool FindFile(VideoId id, wchar_t *path, int len) {
	for (int e = 0; e < 4; e++) {
		wchar_t rel[MAX_PATH];
		_snwprintf(rel, MAX_PATH, L"assets\\video\\%ls.%ls", NAMES[id], EXTENSIONS[e]);
		if (GetFileAttributesW(rel) == INVALID_FILE_ATTRIBUTES) continue;
		return GetFullPathNameW(rel, len, path, 0) > 0;
	}
	VideoLog("No file found: assets\\video\\%ls.mp4 (or .wmv / .avi / .mpg). Put the video there.", NAMES[id]);
	return false;
}

// The black box the video is shown in. Clicks pass through it to the game window.
static LRESULT CALLBACK BoxProc(HWND h, UINT msg, WPARAM w, LPARAM l) {
	if (msg == WM_NCHITTEST) return HTTRANSPARENT;
	return DefWindowProcA(h, msg, w, l);
}

static HWND CreateBox() {
	static bool registered = false;
	if (!registered) {
		WNDCLASSA wc = {};
		wc.lpfnWndProc = BoxProc;
		wc.hInstance = GetModuleHandleA(0);
		wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
		wc.lpszClassName = "LanternKeeperVideoBox";
		RegisterClassA(&wc);
		registered = true;
	}
	return CreateWindowExA(0, "LanternKeeperVideoBox", 0, WS_CHILD | WS_VISIBLE, 0, 0, 16, 16,
	                       parent, 0, GetModuleHandleA(0), 0);
}

static void Layout() {
	int x, y, w, h;
	WindowVideoArea(HINT_STRIP, x, y, w, h);
	if (x == boxX && y == boxY && w == boxW && h == boxH) return;
	boxX = x;  boxY = y;  boxW = w;  boxH = h;
	SetWindowPos(box, HWND_TOP, x, y, w, h, SWP_SHOWWINDOW);
	if (backend == BACK_MF)  MfResize();
	if (backend == BACK_MCI) MciResize(w, h);
}

static void Stop() {
	if (backend == BACK_MF)  MfClose();
	if (backend == BACK_MCI) MciClose();
	backend = BACK_NONE;
	if (box) DestroyWindow(box);
	box = 0;  active = false;
}

static void Finish() {
	Stop();
	void (*cb)() = done;  done = 0;
	if (cb) cb();                                  // the game decides what comes next (and the music)
}

bool VideoPlay(VideoId id, void (*onDone)()) {
	wchar_t path[MAX_PATH];
	if (active || !FindFile(id, path, MAX_PATH)) return false;
	parent = FindWindowA(0, "Lantern Keeper");
	if (!parent) { VideoLog("Game window not found");  return false; }
	SetWindowLongA(parent, GWL_STYLE, GetWindowLongA(parent, GWL_STYLE) | WS_CLIPCHILDREN | WS_CLIPSIBLINGS);
	box = CreateBox();
	if (!box) { VideoLog("Could not create the video window");  return false; }

	boxX = boxY = boxW = boxH = -1;
	int x, y, w, h;
	WindowVideoArea(HINT_STRIP, x, y, w, h);
	SetWindowPos(box, HWND_TOP, x, y, w, h, SWP_SHOWWINDOW);
	boxX = x;  boxY = y;  boxW = w;  boxH = h;

	float gain = (float)SettingsMusic() / VOLUME_STEPS;          // follows the music slider
	gain *= gain;
	if (MfOpen(path, box))                     { backend = BACK_MF;  MfSetVolume(gain); }
	else if (MciOpen(path, box, w, h))         { backend = BACK_MCI; MciSetVolume(gain); }
	else { VideoLog("Could not play %ls with either player. Try an H.264 + AAC .mp4 or a .wmv.", path);  DestroyWindow(box);  box = 0;  return false; }

	SoundMusic(MUSIC_NONE);                        // the video has its own music
	active = true;  frames = 0;  prevDown = true;  done = onDone;
	return true;
}

static bool KeyDown(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

void VideoUpdate() {
	if (!active) return;
	frames++;
	Layout();                                      // follows window resizes and F11

	bool focus = (GetForegroundWindow() == parent);
	bool down = focus && (KeyDown(VK_SPACE) || KeyDown(VK_RETURN) || KeyDown(VK_ESCAPE) || KeyDown(VK_LBUTTON));
	bool skip = down && !prevDown && frames > SKIP_GRACE;
	prevDown = down;

	bool ended = (backend == BACK_MF) ? MfEnded() : MciEnded(frames);
	if (frames * FRAME_MS > 20 * 60 * 1000) ended = true;          // nothing lasts 20 minutes
	if (skip || ended) Finish();
}

void VideoDraw() {
	if (!active) return;
	glColor3f(0.55f, 0.55f, 0.60f);
	DrawTextCentered(WORLD_W / 2, 16, "SPACE / ENTER / ESC  -  skip", GLUT_BITMAP_HELVETICA_12);
}
