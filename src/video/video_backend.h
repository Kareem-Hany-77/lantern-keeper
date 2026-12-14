#ifndef VIDEO_BACKEND_H
#define VIDEO_BACKEND_H

#include <windows.h>

// Two ways to play the file inside the black box window. video.cpp tries Media Foundation
// first (plays MP4 / H.264 on Windows 10 and 11) and falls back to the old MCI player.
// Each backend: Open() -> playing, Ended() polled each frame, Resize() after the box moved,
// Close() always at the end. Every failure is written to video_log.txt.
void VideoLog(const char *fmt, ...);

bool MfOpen(const wchar_t *path, HWND box);
bool MfEnded();                       // finished, or failed to play
void MfResize();
void MfSetVolume(float gain);         // 0..1
void MfClose();

bool MciOpen(const wchar_t *path, HWND box, int boxW, int boxH);
bool MciEnded(int frames);
void MciResize(int boxW, int boxH);
void MciSetVolume(float gain);
void MciClose();

#endif
