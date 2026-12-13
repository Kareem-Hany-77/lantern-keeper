#include <windows.h>
#include <gl/glut.h>
#include "input.h"

#pragma comment(lib, "user32.lib")   // for GetAsyncKeyState / FindWindow

// Keys are read straight from Windows (GetAsyncKeyState) because the old
// glut32.dll does not reliably send "key released" events (keys got stuck).
// The GLUT key callbacks below are kept so the rest of the code is unchanged.

static HWND gameWindow = 0;

// Call once after the window exists (the title must match glutCreateWindow in main.cpp)
void InputInit() { gameWindow = FindWindowA(0, "Lantern Keeper"); }

void InputKeyDown(unsigned char key)  {}
void InputKeyUp(unsigned char key)    {}
void InputSpecialDown(int key)        {}
void InputSpecialUp(int key)          {}
void InputReset()                     {}

static bool Down(int vk) {
	if (gameWindow && GetForegroundWindow() != gameWindow) return false;   // another window has focus
	return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

bool InputLeft()  { return Down(VK_LEFT)  || Down('A'); }
bool InputRight() { return Down(VK_RIGHT) || Down('D'); }
bool InputJump()  { return Down(VK_SPACE) || Down(VK_UP) || Down('W'); }
