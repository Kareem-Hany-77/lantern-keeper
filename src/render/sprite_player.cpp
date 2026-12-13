#include "sprite.h"

// Player sprites (14 x 20 pixels, drawn at 2x = the 28 x 40 hitbox)
// One character = one pixel ("." transparent). Colours are in sprite.cpp.

static const char *const PLAYER_IDLE_ROWS[20] = {
	"....hhhhhh....",
	"...hhhhhhhhh..",
	"..hhhhhhhhhh..",
	"..hhsssssss...",
	"..hhssssess...",
	"...hsssssss...",
	"....ssssss....",
	".....ssss.....",
	"....pppppp....",
	"...pppppppp...",
	"...ppppppppsm.",
	"...ppppppp.yy.",
	"...ppppppp.yw.",
	"...qqqqqqq.yy.",
	"....nnnnnn....",
	"....nnnnnn....",
	"....nn..nn....",
	"....nn..nn....",
	"....bb..bb....",
	"...bbb..bbb...",
};
const Sprite SPR_PLAYER_IDLE = { 14, 20, PLAYER_IDLE_ROWS };

static const char *const PLAYER_WALK_ROWS[20] = {
	"....hhhhhh....",
	"...hhhhhhhhh..",
	"..hhhhhhhhhh..",
	"..hhsssssss...",
	"..hhssssess...",
	"...hsssssss...",
	"....ssssss....",
	".....ssss.....",
	"....pppppp....",
	"...pppppppp...",
	"...ppppppppsm.",
	"...ppppppp.yy.",
	"...ppppppp.yw.",
	"...qqqqqqq.yy.",
	"....nnnnnn....",
	"....nnnnnn....",
	"...nn....nn...",
	"...nn....nn...",
	"..bbb....bbb..",
	"..bb......bb..",
};
const Sprite SPR_PLAYER_WALK = { 14, 20, PLAYER_WALK_ROWS };

static const char *const PLAYER_JUMP_ROWS[20] = {
	"....hhhhhh....",
	"...hhhhhhhhh..",
	"..hhhhhhhhhh..",
	"..hhsssssss...",
	"..hhssssess...",
	"...hsssssss...",
	"....ssssss....",
	".....ssss.....",
	"....pppppp.sm.",
	"...pppppppsyy.",
	"...pppppppyyw.",
	"...ppppppp.yy.",
	"...ppppppp....",
	"...qqqqqqq....",
	"....nnnnnn....",
	"....nnnnnn....",
	"....nn..nn....",
	"...nn....nn...",
	"...bb....bb...",
	"...bb....bb...",
};
const Sprite SPR_PLAYER_JUMP = { 14, 20, PLAYER_JUMP_ROWS };
