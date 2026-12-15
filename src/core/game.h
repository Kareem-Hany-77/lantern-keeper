#ifndef GAME_H
#define GAME_H

enum GameState { STATE_MENU, STATE_LEVEL_SELECT, STATE_PLAYING, STATE_VIDEO, STATE_LOADING };
enum GameMode  { MODE_SURVIVAL, MODE_LEVELS };

extern GameState gState;
extern GameMode  gMode;
extern int       gLevel;     // 1..10 (only used in MODE_LEVELS)

void GameInit();
void GameUpdate();                         // called every timer tick
void GameDraw();                           // called from OnDisplay
void GameKey(unsigned char key, int x, int y);
void GameKeyUp(unsigned char key, int x, int y);
void GameSpecialKey(int key, int x, int y);
void GameSpecialKeyUp(int key, int x, int y);
void GameMouseClick(int button, int state, int x, int y);
void GameMouseMove(int x, int y);
void GameMouseDrag(int x, int y);
void GameReshape(int w, int h);

void StartGame(GameMode mode, int level);  // switch to PLAYING
void GoToMenu();

#endif
