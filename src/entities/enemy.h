#ifndef ENEMY_H
#define ENEMY_H

enum EnemyType { ENEMY_CRAWLER, ENEMY_BAT, ENEMY_GHOST };

struct Enemy {
	float x, y, w, h;      // bottom-left corner + size
	float vy;
	int   dir;             // +1 right, -1 left
	bool  onGround;
	bool  frozen;          // true while inside the lantern light
	int   frozenFrames;    // how long it has been frozen in a row
	float phase;           // animation timer
	EnemyType type;
};

const int MAX_ENEMIES = 16;
extern Enemy gEnemies[MAX_ENEMIES];
extern int   gEnemyCount;

void EnemiesClear();
int  EnemyAdd(EnemyType type, float x, float y);   // returns its index, or -1 if full
int  EnemiesCount(EnemyType type);   // how many of this type are alive
int  EnemiesPurgeFrozen(int frames);   // removes enemies frozen for >= frames, returns how many
void EnemiesDraw();            // bodies: drawn BEFORE the darkness, so they hide in it
void EnemiesDrawEyes();        // glowing eyes: drawn AFTER the darkness, so they show in it

#endif
