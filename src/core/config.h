#ifndef CONFIG_H
#define CONFIG_H

// ---- window / world ----
const int   WINDOW_W = 800;
const int   WINDOW_H = 600;
const float WORLD_W  = 800.0f;   // ortho world size (1 unit = 1 pixel)
const float WORLD_H  = 600.0f;
const int   FRAME_MS = 16;       // ~60 FPS
const int   LEVEL_COUNT = 10;

// ---- physics (units per frame at 60 FPS) ----
const float GRAVITY    = 0.6f;
const float JUMP_SPEED = 12.0f;  // jump height = v^2 / (2g) = 120 px
const float MOVE_SPEED = 4.5f;
const float MAX_FALL   = 15.0f;

// ---- player ----
const float PLAYER_WIDTH = 28.0f;
const float PLAYER_HEIGHT = 40.0f;

// ---- oil + light ----
const float OIL_MAX      = 100.0f;
const float OIL_DRAIN    = 0.025f;   // per frame (~66 s from full to empty)
const float OIL_PICKUP   = 25.0f;    // oil gained per drop
const float LIGHT_MIN_R  = 45.0f;    // light radius when almost empty
const float LIGHT_MAX_R  = 260.0f;   // light radius when full

#endif
