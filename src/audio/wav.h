#ifndef WAV_H
#define WAV_H

// One sound loaded from disk: 16-bit PCM, mono or stereo (the game's files are
// all 44.1 kHz, so nothing is resampled here).
struct WavData {
	short *samples;      // interleaved frames
	int    frames;       // sample frames (one frame = "channels" samples)
	int    channels;     // 1 or 2
};

bool WavLoad(const char *path, WavData &out);   // false when missing or not 16-bit PCM
void WavFree(WavData &w);

#endif
