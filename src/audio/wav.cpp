// fopen is the plain C way to read a file and is what the rest of the project
// already uses; this only silences MSVC's C4996 "unsafe CRT" note for it.
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <string.h>
#include <new>
#include "wav.h"

// A WAV file is a RIFF header followed by chunks: "fmt " says what the samples
// look like, "data" holds them. Anything else (LIST, fact, ...) is skipped.

#pragma pack(push, 1)
struct RiffHead  { char riff[4]; unsigned int size; char wave[4]; };
struct ChunkHead { char id[4];   unsigned int size; };
struct FmtChunk  { unsigned short format, channels; unsigned int rate, byteRate;
                   unsigned short blockAlign, bits; };
#pragma pack(pop)

bool WavLoad(const char *path, WavData &out) {
	out.samples = 0;  out.frames = 0;  out.channels = 0;
	FILE *f = fopen(path, "rb");
	if (!f) return false;

	RiffHead rh;
	if (fread(&rh, sizeof(rh), 1, f) != 1 ||
	    memcmp(rh.riff, "RIFF", 4) || memcmp(rh.wave, "WAVE", 4)) { fclose(f); return false; }

	FmtChunk fmt;
	bool haveFmt = false;
	for (int guard = 0; guard < 32; guard++) {          // walk the chunks
		ChunkHead ch;
		if (fread(&ch, sizeof(ch), 1, f) != 1) break;
		if (!memcmp(ch.id, "fmt ", 4)) {
			if (ch.size < sizeof(FmtChunk) || fread(&fmt, sizeof(fmt), 1, f) != 1) break;
			if (ch.size > sizeof(FmtChunk)) fseek(f, (long)(ch.size - sizeof(FmtChunk)), SEEK_CUR);
			haveFmt = true;
		} else if (!memcmp(ch.id, "data", 4)) {
			if (!haveFmt || fmt.format != 1 || fmt.bits != 16) break;      // PCM 16 only
			if (fmt.channels < 1 || fmt.channels > 2 || ch.size < 2) break;
			int count = (int)(ch.size / 2);
			out.samples = new (std::nothrow) short[count];
			if (!out.samples) break;
			size_t got = fread(out.samples, 2, (size_t)count, f);
			out.frames = (int)(got / (size_t)fmt.channels);
			out.channels = fmt.channels;
			fclose(f);
			if (out.frames > 0) return true;
			WavFree(out);
			return false;
		} else {
			fseek(f, (long)(ch.size + (ch.size & 1)), SEEK_CUR);           // chunks are word aligned
		}
	}
	fclose(f);
	WavFree(out);
	return false;
}

void WavFree(WavData &w) {
	delete[] w.samples;
	w.samples = 0;  w.frames = 0;  w.channels = 0;
}
