#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdio.h>
#include "play.h"
#include "config.h"
#include "player.h"
#include "movement.h"
#include "platform.h"
#include "background.h"
#include "objects.h"
#include "door.h"
#include "level.h"
#include "level_data.h"
#include "level_tuning.h"
#include "progress.h"
#include "enemy.h"
#include "enemy_ai.h"
#include "boss.h"
#include "oil.h"
#include "hit_fx.h"
#include "death_fx.h"
#include "light.h"
#include "survival.h"
#include "hud.h"
#include "pause.h"
#include "results.h"
#include "input.h"
#include "sound.h"
#include "settings_panel.h"
#include "video.h"

static Player player;
static int    invuln = 0;            // frames of protection left after a hit
static bool   paused = false, won = false, lost = false;
static bool   inSettings = false;    // the settings panel is open over the pause panel
static bool   inBoss = false, bossDone = false;
static bool   dying = false;         // the lantern just went out: the death animation is playing
static float  startX = 60, startY = 40;
static int    runFrames = 0, dropsGot = 0, dropsTotal = 0;

static float LightX() { return player.x + player.w / 2; }
static float LightY() { return player.y + player.h * 0.55f; }

static void StartBossFight() {
	inBoss = true;  bossDone = false;
	SoundMusic(MUSIC_SURVIVAL);
	SoundMusicMood(MOOD_NORMAL);
	LevelTuningApply(MODE_LEVELS, LEVEL_COUNT);
	OilSetDrainMul(0.85f);           // slightly gentler passive drain during the boss fight
	LevelLoad(-1, startX, startY);
	OilInit();
	PlayerInit(player, startX, startY);
	BossInit();
	invuln = 0;  paused = won = lost = false;
	inSettings = false;
	dying = false;  DeathFxReset();
	HitFxReset();
	InputReset();
}

void PlayInit(GameMode mode, int level) {
	inBoss = false;  bossDone = false;
	SoundMusicMood(MOOD_NORMAL);     // a fresh run: the music back to where it was
	LevelTuningApply(mode, level);   // per-level oil drain + enemy speed
	if (mode == MODE_LEVELS) {
		LevelLoad(level, startX, startY);
	} else {
		LevelLoad(0, startX, startY);    // map 0 = survival arena
		SurvivalInit();
	}
	OilInit();
	PlayerInit(player, startX, startY);
	invuln = 0;  runFrames = 0;  dropsGot = 0;  dropsTotal = ObjectsOilCount();
	paused = won = lost = false;
	inSettings = false;
	dying = false;  DeathFxReset();
	HitFxReset();
	InputReset();
}

// Opens the result panel (right away, or after the outro video)
static ResultInfo pendingResult;

static void ShowResults() {
	SoundMusic(gMode == MODE_SURVIVAL ? MUSIC_SURVIVAL : MUSIC_THEME);   // back after a video (no restart if it never stopped)
	SoundMusicMood(won ? MOOD_LIFTED : MOOD_SINKING);          // the music opens, or it sinks
	if (won) SoundPlay(SFX_LEVEL_WIN);
	// (a lost run already played its sound during the death animation)
	ResultsOpen(pendingResult);
	gState = STATE_PLAYING;
}

// The run is over: fill in the result and open the panel
static void Finish(bool reachedDoor) {
	ResultInfo r = {};
	r.seconds = runFrames / 60;
	r.oilPercent = (int)(OilLevel() * 100 + 0.5f);
	r.dropsGot = dropsGot;  r.dropsTotal = dropsTotal;
	r.lastLevel = (gLevel >= LEVEL_COUNT);
	r.levelName = (gMode == MODE_LEVELS) ? LEVEL_NAMES[gLevel - 1] : "";
	if (gMode == MODE_SURVIVAL) {
		SurvivalFinish();
		r.kind = RESULT_SURVIVAL;  r.seconds = SurvivalSeconds();
		r.best = ProgressBestSurvival();  r.newBest = SurvivalNewBest();  r.danger = SurvivalDanger();
	} else if (reachedDoor) {
		r.kind = RESULT_WON;  r.stars = ProgressStarsFor(OilLevel());
		ProgressComplete(gLevel, r.stars);
	} else {
		r.kind = RESULT_LOST;
	}
	won = reachedDoor;  lost = !reachedDoor;
	pendingResult = r;
	// The last level ends with the outro video; the result panel opens when it is over.
	if (reachedDoor && gMode == MODE_LEVELS && gLevel >= LEVEL_COUNT && VideoPlay(VIDEO_OUTRO, ShowResults)) {
		gState = STATE_VIDEO;
		return;
	}
	ShowResults();
}

void PlayUpdate() {
	if (!paused && DeathFxActive()) {                    // the death animation keeps playing even once the result panel is open
		if (DeathFxUpdate()) { dying = false;  Finish(false); }
	}
	if (paused || won || lost) return;
	if (dying) { HitFxUpdate();  return; }               // the world is frozen while the lantern dies
	if (OilEmpty()) { dying = true;  DeathFxStart(LightX(), LightY());  return; }
	runFrames++;

	MovePlayer(player);
	ObjectsUpdate();
	int got = ObjectsCollectOil(player);
	if (got > 0) { OilAdd(got * OIL_PICKUP);  dropsGot += got;  SoundPlay(SFX_OIL_PICKUP); }
	OilUpdate();

	EnemiesUpdate(player, LightX(), LightY(), OilLightRadius());
	if (inBoss) {
		BossUpdate(player, LightX(), LightY(), OilLightRadius());
		EnemiesPurgeFrozen(DISSOLVE_FRAMES);
		if (!bossDone && BossIsDefeated()) {
			bossDone = true;
			DoorSet(WORLD_W / 2 - 15.0f, 40.0f);   // final exit door appears
		}
	}
	if (invuln > 0) invuln--;
	else {
		int hit = EnemyTouchingPlayer(player);
		float bossHitX = 0.0f;
		if (hit >= 0) {
			OilAdd(-ENEMY_HIT_OIL);  invuln = HIT_INVULN;
			SoundPlay(SFX_ENEMY_HIT);
			HitFxTrigger(player, gEnemies[hit].x + gEnemies[hit].w / 2);
		} else if (inBoss && BossHitPlayer(player, bossHitX)) {
			OilAdd(-ENEMY_HIT_OIL);  invuln = HIT_INVULN;
			SoundPlay(SFX_ENEMY_HIT);
			HitFxTrigger(player, bossHitX);
		}
	}
	HitFxUpdate();

	if (player.y < -60) {            // fell into a pit: lose oil, restart at the start
		OilAdd(-FALL_OIL);
		PlayerInit(player, startX, startY);
		invuln = HIT_INVULN;
	}
	if (gMode == MODE_SURVIVAL) SurvivalUpdate(player);
	if (gMode == MODE_LEVELS && DoorTouched(player)) {
		if (!inBoss && gLevel >= LEVEL_COUNT) StartBossFight();
		else Finish(true);
	}
}

void PlayDraw() {
	BackgroundDraw();
	PlatformsDraw();
	DoorDraw();
	ObjectsDraw(LightX(), LightY(), OilLightRadius(), gMode == MODE_SURVIVAL);   // survival: oil hides in the dark
	EnemiesDraw();
	if (inBoss) BossDraw();
	bool blink = invuln > 0 && (invuln / 5) % 2 == 0;     // flicker after a hit
	if (!blink) PlayerDraw(player);

	float lightR = OilLightRadius();
	if (DeathFxActive()) lightR = DeathFxLightRadius(lightR);   // death animation: big, then small
	LightDraw(LightX(), LightY(), lightR);                // darkness + light
	DeathFxDraw();
	DoorDrawGlow();                                       // exit beacon shines through the dark
	EnemiesDrawEyes();                                    // eyes glow through the dark
	if (inBoss) BossDrawGlow();

	char title[48], sub[96];
	if (gMode == MODE_SURVIVAL) { sprintf(title, "SURVIVAL");  SurvivalStatus(sub); }
	else if (inBoss) {
		sprintf(title, bossDone ? "VICTORY" : "FINAL BOSS");
		sprintf(sub, "%s", bossDone ? "THE SHADOW IS BROKEN - ENTER THE DOOR!" : "HEART OF THE CAVE");
	}
	else { sprintf(title, "LEVEL %d / %d", gLevel, LEVEL_COUNT);  sprintf(sub, "%s", LEVEL_NAMES[gLevel - 1]); }
	HitFxDraw();                                          // red flash after a hit
	HudDraw(title, sub);
	if (inBoss) BossDrawHud();

	if (paused)            { PauseDraw();  if (inSettings) SettingsPanelDraw(); }
	else if (won || lost)  ResultsDraw();
}

static void Do(PanelAction a) {
	if (a == ACT_RESUME)  paused = false;
	if (a == ACT_RESTART) { if (inBoss) StartBossFight(); else PlayInit(gMode, gLevel); }
	if (a == ACT_NEXT)    StartGame(MODE_LEVELS, gLevel + 1);
	if (a == ACT_MENU)    GoToMenu();
	if (a == ACT_SETTINGS) { inSettings = true;  SettingsPanelOpen(); }
}

void PlayKey(unsigned char key) {
	if (paused && inSettings) { if (SettingsPanelKey(key)) inSettings = false;  return; }
	if (paused)       { Do(PauseKey(key));   return; }
	if (won || lost)  { Do(ResultsKey(key)); return; }
	if (key == 27 || key == 'p' || key == 'P') { paused = true;  PauseOpen(); }
	if (key == 'r' || key == 'R') { if (inBoss) StartBossFight(); else PlayInit(gMode, gLevel); }
}

void PlaySpecialKey(int key) {
	if (paused && inSettings) { if (SettingsPanelSpecialKey(key)) inSettings = false; }
	else if (paused)      Do(PauseSpecialKey(key));
	else if (won || lost) Do(ResultsSpecialKey(key));
}

void PlayMouseMove(float wx, float wy) {
	if (paused && inSettings) SettingsPanelMouseMove(wx, wy);
	else if (paused)      PauseMouseMove(wx, wy);
	else if (won || lost) ResultsMouseMove(wx, wy);
}

void PlayMouseClick(float wx, float wy) {
	if (paused && inSettings) { if (SettingsPanelMouseClick(wx, wy)) inSettings = false; }
	else if (paused)      Do(PauseMouseClick(wx, wy));
	else if (won || lost) Do(ResultsMouseClick(wx, wy));
}
