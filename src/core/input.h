#ifndef INPUT_H
#define INPUT_H

// Raw key state, fed by GLUT callbacks (see game.cpp)
void InputKeyDown(unsigned char key);
void InputKeyUp(unsigned char key);
void InputSpecialDown(int key);
void InputSpecialUp(int key);
void InputReset();
void InputInit();      // finds the game window (so keys are ignored when it is not focused)

// Game actions (arrows or A/D, SPACE or W or UP to jump)
bool InputLeft();
bool InputRight();
bool InputJump();

#endif
