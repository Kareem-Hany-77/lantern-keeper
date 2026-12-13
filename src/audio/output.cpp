#include <windows.h>
#include <mmsystem.h>
#include <string.h>
#include "mixer.h"

#pragma comment(lib, "winmm.lib")   // waveOut, part of every Windows install

// The output device: four small buffers are kept queued, the driver tells us
// when one comes back, and we refill it with the next slice of the mix. This
// runs on its own thread, so the game loop never waits for the sound card.

static const int BUF_COUNT = 4;         // 4 x 12 ms of audio queued up

static HWAVEOUT device = 0;
static WAVEHDR  headers[BUF_COUNT];
static short   *buffers[BUF_COUNT];
static HANDLE   bufferDone = 0;         // set by the driver when a buffer is free
static HANDLE   mixThread = 0;
static volatile LONG quitFlag = 0;
static bool ready = false;

bool MixerReady() { return ready; }

static DWORD WINAPI ThreadProc(LPVOID) {
	while (!quitFlag) {
		if (WaitForSingleObject(bufferDone, 100) != WAIT_OBJECT_0) continue;
		if (quitFlag) break;
		for (int i = 0; i < BUF_COUNT; i++) {
			if (!(headers[i].dwFlags & WHDR_DONE)) continue;      // still being played
			MixerMixFrames(buffers[i], MIX_CHUNK);
			headers[i].dwFlags &= ~(DWORD)WHDR_DONE;
			waveOutWrite(device, &headers[i], (UINT)sizeof(WAVEHDR));
		}
	}
	return 0;
}

void MixerInit() {
	static bool started = false;
	if (started) return;
	started = true;

	WAVEFORMATEX fmt;
	memset(&fmt, 0, sizeof(fmt));
	fmt.wFormatTag      = WAVE_FORMAT_PCM;
	fmt.nChannels       = 2;
	fmt.nSamplesPerSec  = MIX_RATE;
	fmt.wBitsPerSample  = 16;
	fmt.nBlockAlign     = 4;
	fmt.nAvgBytesPerSec = MIX_RATE * 4;

	bufferDone = CreateEventA(0, FALSE, FALSE, 0);
	if (!bufferDone) return;
	if (waveOutOpen(&device, WAVE_MAPPER, &fmt, (DWORD_PTR)bufferDone, 0, CALLBACK_EVENT) != MMSYSERR_NOERROR) {
		device = 0;                     // no sound card / no driver: the game runs silent
		return;
	}
	for (int i = 0; i < BUF_COUNT; i++) {
		buffers[i] = new short[MIX_CHUNK * 2];
		memset(buffers[i], 0, MIX_CHUNK * 2 * sizeof(short));
		memset(&headers[i], 0, sizeof(WAVEHDR));
		headers[i].lpData          = (LPSTR)buffers[i];
		headers[i].dwBufferLength  = (DWORD)(MIX_CHUNK * 2 * sizeof(short));
		waveOutPrepareHeader(device, &headers[i], (UINT)sizeof(WAVEHDR));
		waveOutWrite(device, &headers[i], (UINT)sizeof(WAVEHDR));
	}
	quitFlag = 0;
	mixThread = CreateThread(0, 0, ThreadProc, 0, 0, 0);
	ready = (mixThread != 0);
}

void MixerShutdown() {
	if (!device) return;
	quitFlag = 1;
	waveOutReset(device);               // hands every buffer back
	SetEvent(bufferDone);
	if (mixThread) { WaitForSingleObject(mixThread, 1000); CloseHandle(mixThread); mixThread = 0; }
	for (int i = 0; i < BUF_COUNT; i++) {
		waveOutUnprepareHeader(device, &headers[i], (UINT)sizeof(WAVEHDR));
		delete[] buffers[i];
		buffers[i] = 0;
	}
	waveOutClose(device);
	device = 0;
	ready = false;
	if (bufferDone) { CloseHandle(bufferDone); bufferDone = 0; }
}
