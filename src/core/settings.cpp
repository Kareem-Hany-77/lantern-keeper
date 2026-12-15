#include <stdio.h>
#include "settings.h"
#include "sound.h"
#include "window.h"

static int  music = VOLUME_STEPS;           // full volume = how the sounds were balanced
static int  sfx   = VOLUME_STEPS;
static bool fullscreen = true;            // the game starts fullscreen (F11 toggles it)
static const char *FILE_NAME = "settings.dat";

// Squared, so the slider feels even: half way is about -12 dB, not "almost as loud".
static float Gain(int v) {
	float t = (float)v / VOLUME_STEPS;
	return t * t;
}

static int Clamp(int v) { return v < 0 ? 0 : (v > VOLUME_STEPS ? VOLUME_STEPS : v); }

// File: music sfx fullscreen version   (a file without the version came from before fullscreen
// was the default: its fullscreen value is ignored once, so everybody starts fullscreen)
static void Save() {
	FILE *f = fopen(FILE_NAME, "w");
	if (!f) return;
	fprintf(f, "%d %d %d 2", music, sfx, fullscreen ? 1 : 0);
	fclose(f);
}

void SettingsLoad() {
	FILE *f = fopen(FILE_NAME, "r");
	if (!f) return;
	int m = music, s = sfx, fs = 1, ver = 0;
	int n = fscanf(f, "%d %d %d %d", &m, &s, &fs, &ver);
	if (n >= 3) { music = Clamp(m);  sfx = Clamp(s); }
	if (n >= 4 && ver >= 2) fullscreen = (fs != 0);
	fclose(f);
}

void SettingsApply() {
	SoundSetMusicGain(Gain(music));
	SoundSetSfxGain(Gain(sfx));
}

int  SettingsMusic()      { return music; }
int  SettingsSfx()        { return sfx; }
bool SettingsFullscreen() { return fullscreen; }

void SettingsSetMusic(int v) { music = Clamp(v);  SoundSetMusicGain(Gain(music));  Save(); }
void SettingsSetSfx(int v)   { sfx = Clamp(v);    SoundSetSfxGain(Gain(sfx));      Save(); }
void SettingsSetFullscreen(bool on) { fullscreen = on;  WindowSetFullscreen(on);   Save(); }
