#include "sprite.h"

// Crawler 15x11, bat 13x8, oil drop 7x11 pixels (drawn at 2x)
// One character = one pixel ("." transparent). Colours are in sprite.cpp.

static const char *const CRAWLER_A_ROWS[11] = {
	"...k...k...k...",
	"..kkk.kkk.kkk..",
	".kkkkkkkkkkkkk.",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	".kkkkkkkkkkkkk.",
	".kk..kk..kk..k.",
	".k...k...k...k.",
	"kk..kk..kk..kk.",
};
const Sprite SPR_CRAWLER_A = { 15, 11, CRAWLER_A_ROWS };

static const char *const CRAWLER_B_ROWS[11] = {
	"...k...k...k...",
	"..kkk.kkk.kkk..",
	".kkkkkkkkkkkkk.",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	".kkkkkkkkkkkkk.",
	"..kk..kk..kk..k",
	"..k...k...k...k",
	".kk..kk..kk..kk",
};
const Sprite SPR_CRAWLER_B = { 15, 11, CRAWLER_B_ROWS };

static const char *const BAT_UP_ROWS[8] = {
	"v...........v",
	"vv....k....vv",
	"vvvv.kkk.vvvv",
	".vvvvkkkvvvv.",
	"..vvvkkkvvv..",
	"....kkkkk....",
	".....k.k.....",
	".............",
};
const Sprite SPR_BAT_UP = { 13, 8, BAT_UP_ROWS };

static const char *const BAT_DOWN_ROWS[8] = {
	".............",
	".....k.k.....",
	"....kkkkk....",
	"..vvvkkkvvv..",
	".vvvvkkkvvvv.",
	"vvvvv.k.vvvvv",
	"vv.........vv",
	"v...........v",
};
const Sprite SPR_BAT_DOWN = { 13, 8, BAT_DOWN_ROWS };

static const char *const OIL_DROP_ROWS[11] = {
	"...o...",
	"...o...",
	"..ooo..",
	"..ooo..",
	".oOooo.",
	".oOooo.",
	"oOooood",
	"oOooood",
	"ooooodd",
	".ooodd.",
	"..ddd..",
};
const Sprite SPR_OIL_DROP = { 7, 11, OIL_DROP_ROWS };
