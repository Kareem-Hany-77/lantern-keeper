#ifndef MENU_H
#define MENU_H

// ---- main menu (Survival / Levels / Settings) ----
void MenuInit();                    // also sets up the level select
void MenuDraw();
void MenuKey(unsigned char key);
void MenuSpecialKey(int key);
void MenuMouseMove(float wx, float wy);
void MenuMouseClick(float wx, float wy);

// ---- level select (10 levels) ----
void LevelSelectInit();
void LevelSelectOpen();             // switches to the level select screen
void LevelSelectDraw();
void LevelSelectKey(unsigned char key);
void LevelSelectSpecialKey(int key);
void LevelSelectMouseMove(float wx, float wy);
void LevelSelectMouseClick(float wx, float wy);

#endif
