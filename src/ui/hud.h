#ifndef HUD_H
#define HUD_H

void HudReset();                                   // new run: the controls tip shows again
void HudUpdate();                                  // once per game frame (pauses with the game)
void HudDraw(const char *title, const char *subtitle);   // top bar, oil bar, controls tip

#endif
