#ifndef OVERLAY_H
#define OVERLAY_H

void OverlaySurvivalEnd(int seconds, int best, bool newBest);
void OverlayLost();               // lantern went out
void OverlayWon(bool lastLevel);  // level complete

#endif
