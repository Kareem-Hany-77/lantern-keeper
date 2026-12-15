#ifndef GAME_WINDOW_H
#define GAME_WINDOW_H

// The game window: fullscreen switch + keeping the 16:9 picture undistorted.
// On a 16:9 display this fills the whole screen with no bars; other aspect ratios keep
// clean black bars instead of stretching or squashing the sprites and levels.
void WindowOnReshape(int w, int h);                          // GLUT reshape callback
void WindowToWorld(int mx, int my, float &wx, float &wy);    // window pixels -> world (y up)
// The window minus a strip at the bottom (for the video box), in pixels with the origin top-left.
void WindowVideoArea(float stripWorld, int &px, int &py, int &pw, int &ph);
int  WindowWidth();                                          // window client size in pixels
int  WindowHeight();
void WindowFullViewport();                                   // draw over the whole window, 1 unit = 1 pixel (origin bottom-left)
void WindowGameViewport();                                   // back to the 16:9 world area
void WindowSetFullscreen(bool on);
bool WindowIsFullscreen();

#endif
