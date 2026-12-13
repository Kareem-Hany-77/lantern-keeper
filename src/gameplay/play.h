#ifndef PLAY_H
#define PLAY_H

#include "game.h"

// The gameplay screen (STATE_PLAYING). Features plug in here.
void PlayInit(GameMode mode, int level);
void PlayUpdate();
void PlayDraw();
void PlayKey(unsigned char key);
void PlaySpecialKey(int key);
void PlayMouseMove(float wx, float wy);
void PlayMouseClick(float wx, float wy);

#endif
