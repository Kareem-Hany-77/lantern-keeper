#ifndef GAME_WINDOW_H
#define GAME_WINDOW_H

// The game window: fullscreen switch + keeping the 4:3 picture undistorted.
// The world is always drawn in a 4:3 area centred in the window (dark bars on the sides
// of a wide screen), and mouse positions are converted to world coordinates here.
void WindowOnReshape(int w, int h);                          // GLUT reshape callback
void WindowToWorld(int mx, int my, float &wx, float &wy);    // window pixels -> world (y up)
// The window minus a strip at the bottom (for the video box), in pixels with the origin top-left.
void WindowVideoArea(float stripWorld, int &px, int &py, int &pw, int &ph);
void WindowSetFullscreen(bool on);
bool WindowIsFullscreen();

#endif
