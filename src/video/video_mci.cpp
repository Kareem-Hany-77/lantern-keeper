#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "video_backend.h"
#include "config.h"

#pragma comment(lib, "winmm.lib")      // the old MCI player: only used if Media Foundation fails

static int srcW = 16, srcH = 9, lengthMs = 0;
static bool isOpen = false;

static bool Mci(const wchar_t *cmd, wchar_t *out = 0, int outLen = 0) {
	if (out && outLen > 0) out[0] = 0;
	MCIERROR e = mciSendStringW(cmd, out, outLen, 0);
	if (e) {
		wchar_t msg[200] = L"";
		mciGetErrorStringW(e, msg, 200);
		VideoLog("MCI '%ls' failed: %ls", cmd, msg);
	}
	return e == 0;
}

bool MciOpen(const wchar_t *path, HWND box, int boxW, int boxH) {
	wchar_t cmd[MAX_PATH + 200], buf[128];
	_snwprintf(cmd, MAX_PATH + 200, L"open \"%ls\" type mpegvideo alias lkvideo parent %lu style child", path, (unsigned long)(UINT_PTR)box);
	if (!Mci(cmd)) {
		_snwprintf(cmd, MAX_PATH + 200, L"open \"%ls\" alias lkvideo parent %lu style child", path, (unsigned long)(UINT_PTR)box);
		if (!Mci(cmd)) return false;
	}
	isOpen = true;
	srcW = 16;  srcH = 9;  lengthMs = 0;
	if (Mci(L"where lkvideo source", buf, 128)) {
		int a, b, w, h;
		if (swscanf(buf, L"%d %d %d %d", &a, &b, &w, &h) == 4 && w > 0 && h > 0) { srcW = w;  srcH = h; }
	}
	if (Mci(L"status lkvideo length", buf, 128)) lengthMs = _wtoi(buf);
	MciResize(boxW, boxH);
	if (!Mci(L"play lkvideo")) { MciClose();  return false; }
	return true;
}

void MciResize(int w, int h) {
	if (!isOpen) return;
	float scale = (float)w / srcW;
	if ((float)h / srcH < scale) scale = (float)h / srcH;
	int dw = (int)(srcW * scale), dh = (int)(srcH * scale), dx = (w - dw) / 2, dy = (h - dh) / 2;
	wchar_t cmd[160];
	_snwprintf(cmd, 160, L"put lkvideo window at %d %d %d %d", dx, dy, dw, dh);
	if (Mci(cmd)) _snwprintf(cmd, 160, L"put lkvideo destination at 0 0 %d %d", dw, dh);
	else          _snwprintf(cmd, 160, L"put lkvideo destination at %d %d %d %d", dx, dy, dw, dh);
	Mci(cmd);
}

void MciSetVolume(float gain) {
	wchar_t cmd[80];
	_snwprintf(cmd, 80, L"setaudio lkvideo volume to %d", (int)(gain * 1000));
	if (isOpen) Mci(cmd);
}

bool MciEnded(int frames) {
	if (frames < 30) return false;
	wchar_t mode[64];
	if (!Mci(L"status lkvideo mode", mode, 64)) return true;
	if (wcscmp(mode, L"stopped") == 0) return true;
	return lengthMs > 0 && frames * FRAME_MS > lengthMs + 4000;
}

void MciClose() {
	if (!isOpen) return;
	Mci(L"stop lkvideo");
	Mci(L"close lkvideo");
	isOpen = false;
}
