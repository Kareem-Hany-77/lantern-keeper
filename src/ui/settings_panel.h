#ifndef SETTINGS_PANEL_H
#define SETTINGS_PANEL_H

// The settings screen (music, sound effects, fullscreen, controls). It is drawn over whatever
// is behind it, so the main menu and the pause panel share it. The ...Key / ...Click functions
// return true when the player closes it (BACK or ESC).
void SettingsPanelOpen();
void SettingsPanelDraw();
bool SettingsPanelKey(unsigned char key);
bool SettingsPanelSpecialKey(int key);
void SettingsPanelMouseMove(float wx, float wy);
bool SettingsPanelMouseClick(float wx, float wy);
void SettingsPanelMouseDrag(float wx, float wy);   // button held: slides a volume bar
void SettingsPanelMouseRelease();

#endif
