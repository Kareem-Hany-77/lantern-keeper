#ifndef ENEMY_H
#define ENEMY_H

enum EnemyType { ENEMY_CRAWLER, ENEMY_BAT };

struct Enemy {
	float x, y, w, h;      // bottom-left corner + size
	float vy;
	int   dir;             // +1 right, -1 left
	bool  onGround;
	bool  frozen;          // true while inside the lantern light
	float phase;           // animation timer
	EnemyType type;
};

const int MAX_ENEMIES = 16;
extern Enemy gEnemies[MAX_ENEMIES];
extern int   gEnemyCount;

void EnemiesClear();
void EnemyAdd(EnemyType type, float x, float y);
void EnemiesLoadTest();        // temporary test enemies (levels replace this)
void EnemiesDraw();            // bodies: drawn BEFORE the darkness, so they hide in it
void EnemiesDrawEyes();        // glowing eyes: drawn AFTER the darkness, so they show in it

#endif
