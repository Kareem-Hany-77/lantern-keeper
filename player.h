#ifndef PLAYER_H
#define PLAYER_H

struct Player {
	float x, y;        // bottom-left corner
	float w, h;
	float vx, vy;
	bool  onGround;
	int   facing;      // +1 right, -1 left
};

void PlayerInit(Player &p, float x, float y);
void PlayerDraw(const Player &p);

#endif
