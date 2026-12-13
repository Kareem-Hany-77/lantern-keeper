#ifndef SETTINGS_H
#define SETTINGS_H

// Player options: music volume, sound-effects volume, fullscreen.
// Saved in settings.dat next to the exe (ignored by Git).
const int VOLUME_STEPS = 10;        // volumes go 0..10

void SettingsLoad();                // reads settings.dat (defaults if it is missing)
void SettingsApply();               // pushes the saved values to the sound system / window; call after SoundInit

int  SettingsMusic();               // 0..10
int  SettingsSfx();                 // 0..10
bool SettingsFullscreen();

void SettingsSetMusic(int v);       // each of these clamps, applies right away and saves
void SettingsSetSfx(int v);
void SettingsSetFullscreen(bool on);

#endif
