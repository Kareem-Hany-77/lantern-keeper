#ifndef CONFIG_H
#define CONFIG_H

// ---- window / world ----
const int   WINDOW_W = 960;      // 16:9 windowed size (fullscreen uses the display resolution)
const int   WINDOW_H = 540;
const float WORLD_W  = 960.0f;   // 16:9 ortho world size (24 x 14 tiles at 40 px)
const float WORLD_H  = 540.0f;
const int   FRAME_MS = 16;       // ~60 FPS
const int   LEVEL_COUNT = 10;

// ---- physics (units per frame at 60 FPS) ----
const float GRAVITY    = 0.6f;
const float JUMP_SPEED = 12.0f;  // jump height = ~114 px (clears 2 tiles = 80 px)
const float MOVE_SPEED = 4.5f;
const float MAX_FALL   = 15.0f;

// ---- player ----
const float PLAYER_WIDTH = 28.0f;
const float PLAYER_HEIGHT = 40.0f;

// ---- oil + light ----
const float OIL_MAX      = 100.0f;
const float OIL_DRAIN    = 0.052f;   // per frame (~32 s from full to empty)
const float OIL_PICKUP   = 20.0f;    // oil gained per drop
const float LIGHT_MIN_R  = 45.0f;    // light radius when almost empty
const float LIGHT_MAX_R  = 260.0f;   // light radius when full

// ---- enemies ----
const float CRAWLER_SPEED  = 1.8f;
const float BAT_SPEED      = 1.8f;
const float GHOST_SPEED    = 1.3f;     // ghosts are slow, but only stop while you LOOK at them
const float BAT_RANGE      = 400.0f;   // bats chase the player inside this distance
const float FREEZE_FACTOR  = 0.6f;     // enemy freezes when closer than radius * this (smaller = they get closer)
const float ENEMY_HIT_OIL  = 20.0f;    // oil lost per hit (frozen enemies hurt too)
const float KNOCK_SPEED    = 3.5f;     // sideways push when hit
const float KNOCK_HOP      = 5.0f;     // little hop when hit
const int   KNOCK_FRAMES   = 6;        // how long the push lasts
const int   HIT_INVULN     = 90;       // frames of protection after a hit
const float FALL_OIL       = 25.0f;    // oil lost when falling into a pit
const int   DISSOLVE_FRAMES = 240;     // survival: an enemy frozen this long dissolves

// ---- level rating (oil left when reaching the door) ----
const float STAR3_OIL = 0.60f;     // 3 stars at 60% oil or more
const float STAR2_OIL = 0.30f;     // 2 stars at 30% oil or more, otherwise 1

#endif
