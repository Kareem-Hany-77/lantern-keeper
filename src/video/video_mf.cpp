#include <windows.h>
#include <mfplay.h>
#include "video_backend.h"

#pragma comment(lib, "mfplay.lib")     // Media Foundation: the player Windows itself uses for MP4
#pragma comment(lib, "ole32.lib")

// Media Foundation tells us about the video through this callback (on the main thread).
static volatile bool ended = false, failed = false, started = false;

class PlayerCallback : public IMFPMediaPlayerCallback {
public:
	STDMETHODIMP QueryInterface(REFIID riid, void **ppv) {
		if (riid == __uuidof(IUnknown) || riid == __uuidof(IMFPMediaPlayerCallback)) { *ppv = this;  return S_OK; }
		*ppv = 0;  return E_NOINTERFACE;
	}
	STDMETHODIMP_(ULONG) AddRef()  { return 2; }          // one static object: never deleted
	STDMETHODIMP_(ULONG) Release() { return 1; }
	void STDMETHODCALLTYPE OnMediaPlayerEvent(MFP_EVENT_HEADER *h) {
		if (FAILED(h->hrEvent)) { VideoLog("Media Foundation error 0x%08lX (event %d)", (unsigned long)h->hrEvent, (int)h->eEventType);  failed = true;  return; }
		if (h->eEventType == MFP_EVENT_TYPE_MEDIAITEM_SET)  started = true;
		if (h->eEventType == MFP_EVENT_TYPE_PLAYBACK_ENDED) ended = true;
	}
};

static PlayerCallback callback;
static IMFPMediaPlayer *player = 0;
static DWORD openedAt = 0;

bool MfOpen(const wchar_t *path, HWND box) {
	ended = failed = started = false;
	HRESULT co = CoInitializeEx(0, COINIT_APARTMENTTHREADED);     // fine if it was already done
	(void)co;
	HRESULT hr = MFPCreateMediaPlayer(path, TRUE, MFP_OPTION_NONE, &callback, box, &player);
	if (FAILED(hr) || !player) { VideoLog("MFPCreateMediaPlayer failed: 0x%08lX", (unsigned long)hr);  player = 0;  return false; }
	openedAt = GetTickCount();
	return true;
}

bool MfEnded() {
	if (ended || failed) return true;
	if (!started && GetTickCount() - openedAt > 8000) {            // it never started: give up
		VideoLog("Media Foundation: the video never started");
		return true;
	}
	return false;
}

void MfResize()                 { if (player) player->UpdateVideo(); }
void MfSetVolume(float gain)    { if (player) player->SetVolume(gain); }

void MfClose() {
	if (!player) return;
	player->Shutdown();
	player->Release();
	player = 0;
}
