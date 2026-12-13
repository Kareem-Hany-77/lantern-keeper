#ifndef PAUSE_H
#define PAUSE_H

#include "panel_action.h"

void PauseOpen();
void PauseDraw();
PanelAction PauseKey(unsigned char key);
PanelAction PauseSpecialKey(int key);
void        PauseMouseMove(float wx, float wy);
PanelAction PauseMouseClick(float wx, float wy);

#endif
