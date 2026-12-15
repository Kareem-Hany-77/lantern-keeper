#ifndef SPRITE_H
#define SPRITE_H

// A pixel-art picture made of text rows. rows[0] is the top row, '.' is transparent.
struct Sprite {
	int w, h;
	const char *const *rows;
};

extern const Sprite SPR_PLAYER_IDLE, SPR_PLAYER_WALK, SPR_PLAYER_WALK2, SPR_PLAYER_JUMP;
extern const Sprite SPR_CRAWLER_A, SPR_CRAWLER_B, SPR_BAT_UP, SPR_BAT_DOWN, SPR_OIL_DROP;
extern const Sprite SPR_GHOST_A, SPR_GHOST_B;
extern const Sprite SPR_BOSS_A, SPR_BOSS_B;

// (x, y) = bottom-left corner. scale = screen pixels per sprite pixel.
void DrawSprite(const Sprite &s, float x, float y, float scale, bool flipX = false, bool frozen = false);

#endif
