#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <math.h>
#include <stdlib.h>
#include "boss.h"
#include "config.h"
#include "enemy.h"
#include "objects.h"
#include "platform.h"
#include "shapes.h"
#include "sound.h"
#include "sprite.h"
#include "text.h"

static const float MAX_HP      = 100.0f;
static const float BW          = 64.0f;
static const float BH          = 76.0f;
static const float ARENA_FLOOR = 40.0f;
static const int   MAX_BOLTS   = 8;

enum BossPhaseState { BS_HOVER, BS_TELEGRAPH, BS_DASH, BS_STAGGER };

struct ShadowBolt {
	float x, y, vx, vy;
	bool  active;
};

static float bx = 760, by = 260, vx = 0, vy = 0;
static float hp = MAX_HP, shownHp = MAX_HP;
static int   dir = -1, timer = 0, boltTimer = 0, oilTimer = 0, minionTimer = 0, fightFrames = 0;
static int   nextStaggerHp = 75;
static bool  active = false, defeated = false, burning = false, phase2 = false;
static float phaseAnim = 0.0f;
static BossPhaseState state = BS_HOVER;
static ShadowBolt bolts[MAX_BOLTS];

static int Rand(int a, int b) { return a + rand() % (b - a + 1); }

static void SpawnArenaOil() {
	if (gPlatformCount == 0 || ObjectsOilCount() >= 5) return;
	const Platform &p = gPlatforms[Rand(0, gPlatformCount - 1)];
	if (p.w < 40.0f) return;
	float x = p.x + 20.0f + Rand(0, (int)p.w - 40);
	ObjectAddOil(x, p.y + p.h + 20.0f);
}

static void FireBolts(const Player &p) {
	float cx = bx + BW / 2, cy = by + BH / 2;
	float px = p.x + p.w / 2, py = p.y + p.h / 2;
	float baseAng = atan2f(py - cy, px - cx);
	int count = phase2 ? 3 : 2;
	float spd = phase2 ? 3.2f : 2.7f;
	for (int k = 0; k < count; k++) {
		float offset = (count == 2) ? (k == 0 ? -0.18f : 0.18f) : (k - 1) * 0.24f;
		float a = baseAng + offset;
		for (int i = 0; i < MAX_BOLTS; i++) {
			if (bolts[i].active) continue;
			bolts[i].x = cx;
			bolts[i].y = cy;
			bolts[i].vx = cosf(a) * spd;
			bolts[i].vy = sinf(a) * spd;
			bolts[i].active = true;
			break;
		}
	}
}

void BossInit() {
	bx = WORLD_W - 160.0f;
	by = 260.0f;
	vx = vy = 0.0f;
	hp = MAX_HP;
	shownHp = MAX_HP;
	dir = -1;
	state = BS_HOVER;
	timer = 130;
	boltTimer = 110;
	oilTimer = 190;
	minionTimer = 300;
	fightFrames = 0;
	nextStaggerHp = 75;
	phaseAnim = 0.0f;
	active = true;
	defeated = false;
	burning = false;
	phase2 = false;
	for (int i = 0; i < MAX_BOLTS; i++) bolts[i].active = false;
	for (int i = 0; i < 3; i++) SpawnArenaOil();
}

static void ClampBoss() {
	if (bx < 20.0f) bx = 20.0f;
	if (bx + BW > WORLD_W - 20.0f) bx = WORLD_W - 20.0f - BW;
	if (by < ARENA_FLOOR + 6.0f) by = ARENA_FLOOR + 6.0f;
	if (by + BH > WORLD_H - 64.0f) by = WORLD_H - 64.0f - BH;
}

static void EnterPhase2() {
	phase2 = true;
	if (EnemiesCount(ENEMY_BAT) < 2) {
		EnemyAdd(ENEMY_BAT, 60.0f, WORLD_H - 95.0f);
		EnemyAdd(ENEMY_BAT, WORLD_W - 90.0f, WORLD_H - 95.0f);
	}
}

void BossUpdate(const Player &p, float lx, float ly, float lr) {
	if (!active) return;
	fightFrames++;
	phaseAnim += 0.1f;

	// Ease trailing damage indicator bar toward current HP
	if (shownHp > hp) {
		shownHp -= 0.35f;
		if (shownHp < hp) shownHp = hp;
	} else {
		shownHp = hp;
	}

	// Arena oil + occasional Phase 2 bat reinforcements
	if (--oilTimer <= 0) {
		SpawnArenaOil();
		oilTimer = 200;
	}
	if (phase2 && --minionTimer <= 0) {
		if (gEnemyCount < 2) {
			float sx = (p.x < WORLD_W / 2) ? WORLD_W - 80.0f : 50.0f;
			EnemyAdd(ENEMY_BAT, sx, WORLD_H - 95.0f);
		}
		minionTimer = 420;
	}

	// Update shadow bolts
	for (int i = 0; i < MAX_BOLTS; i++) {
		if (!bolts[i].active) continue;
		bolts[i].x += bolts[i].vx;
		bolts[i].y += bolts[i].vy;
		if (bolts[i].x < -20 || bolts[i].x > WORLD_W + 20 || bolts[i].y < ARENA_FLOOR || bolts[i].y > WORLD_H) {
			bolts[i].active = false;
		}
	}

	// Lantern light burn
	float cx = bx + BW / 2, cy = by + BH / 2;
	float dx = cx - lx, dy = cy - ly;
	float dist = sqrtf(dx * dx + dy * dy);
	float burnR = lr * 0.72f;
	if (burnR < 95.0f) burnR = 95.0f;
	burning = (dist < burnR);
	if (burning) {
		hp -= 0.16f;
		if (!phase2 && hp <= 50.0f) EnterPhase2();
		if (hp > 0.0f && hp <= (float)nextStaggerHp) {
			nextStaggerHp -= 25;
			state = BS_STAGGER;
			timer = 38;
			float push = (cx >= lx) ? 1.0f : -1.0f;
			vx = push * 4.5f;
			vy = 1.6f;
		}
		if (hp <= 0.0f) {
			hp = 0.0f;
			active = false;
			defeated = true;
			for (int i = 0; i < MAX_BOLTS; i++) bolts[i].active = false;
			EnemiesClear();
			SoundPlay(SFX_LEVEL_WIN);
			SoundMusicMood(MOOD_LIFTED);
			return;
		}
	}

	// Boss movement state machine
	float px = p.x + p.w / 2, py = p.y + p.h / 2;
	float pdx = px - cx, pdy = py - cy;
	float pdist = sqrtf(pdx * pdx + pdy * pdy);

	if (state == BS_HOVER) {
		float spd = (phase2 ? 2.05f : 1.55f) * (burning ? 0.55f : 1.0f);
		if (pdist > 1.0f) {
			bx += pdx / pdist * spd;
			by += pdy / pdist * spd;
			dir = (pdx >= 0) ? 1 : -1;
		}
		if (--boltTimer <= 0) {
			FireBolts(p);
			boltTimer = phase2 ? 125 : 175;
		}
		if (--timer <= 0) {
			state = BS_TELEGRAPH;
			timer = phase2 ? 28 : 38;
			dir = (pdx >= 0) ? 1 : -1;
		}
	} else if (state == BS_TELEGRAPH) {
		if (--timer <= 0) {
			state = BS_DASH;
			timer = 30;
			float dashSpd = phase2 ? 7.2f : 6.0f;
			if (pdist > 1.0f) { vx = pdx / pdist * dashSpd;  vy = pdy / pdist * dashSpd; }
			else              { vx = dir * dashSpd;          vy = 0.0f; }
		}
	} else if (state == BS_DASH) {
		bx += vx;
		by += vy;
		if (--timer <= 0) {
			state = BS_HOVER;
			timer = phase2 ? 105 : 140;
		}
	} else if (state == BS_STAGGER) {
		bx += vx;
		by += vy;
		vx *= 0.94f;
		vy *= 0.94f;
		if (--timer <= 0) {
			state = BS_HOVER;
			timer = phase2 ? 95 : 120;
		}
	}
	ClampBoss();
}

static void DrawDarkCircle(float cx, float cy, float r, float cr, float cg, float cb, float aCore, float aEdge) {
	const int SEG = 28;
	glBegin(GL_TRIANGLE_FAN);
	glColor4f(cr, cg, cb, aCore);
	glVertex2f(cx, cy);
	glColor4f(cr, cg, cb, aEdge);
	for (int i = 0; i <= SEG; i++) {
		float a = i * 6.2831853f / SEG;
		glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
	}
	glEnd();
}

static void DrawDarkAura(float cx, float cy) {
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	float pulse = 1.0f + sinf(phaseAnim * 1.8f) * 0.08f;
	float ar = (phase2 ? 0.09f : 0.04f), ag = 0.01f, ab = (phase2 ? 0.05f : 0.10f);
	// Layered smoky shadow shroud around the boss (visible even inside lantern light)
	DrawDarkCircle(cx, cy, 86.0f * pulse, ar, ag, ab, 0.55f, 0.0f);
	DrawDarkCircle(cx, cy, 56.0f * pulse, 0.01f, 0.0f, 0.03f, 0.78f, 0.0f);

	// Swirling dark tendrils / smoke wisps orbiting the boss
	for (int i = 0; i < 8; i++) {
		float ang = phaseAnim * (phase2 ? 0.9f : 0.6f) + i * (6.2831853f / 8.0f);
		float dist = 34.0f + sinf(phaseAnim * 2.2f + i * 1.7f) * 10.0f;
		float wx = cx + cosf(ang) * dist;
		float wy = cy + sinf(ang) * (dist * 1.15f);
		float wr = 14.0f + sinf(phaseAnim * 3.0f + i) * 4.0f;
		DrawDarkCircle(wx, wy, wr, 0.02f, 0.01f, 0.05f, 0.72f, 0.0f);
	}
	glDisable(GL_BLEND);
}

void BossDraw() {
	if (!active) return;
	float bob = (state == BS_DASH) ? 0.0f : sinf(phaseAnim * 1.4f) * 3.0f;
	float cx = bx + BW / 2, cy = by + BH / 2 + bob;

	DrawDarkAura(cx, cy);

	bool flicker = burning && (fightFrames % 6 < 2);
	bool wave = ((int)(phaseAnim * 1.1f)) % 2 == 1;
	DrawSprite(wave ? SPR_BOSS_B : SPR_BOSS_A, bx, by + bob, 2.0f, dir < 0, flicker);

	// Dark shadow aura + outer shell on bolts
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	for (int i = 0; i < MAX_BOLTS; i++) {
		if (!bolts[i].active) continue;
		DrawDarkCircle(bolts[i].x, bolts[i].y, 15.0f, 0.02f, 0.01f, 0.05f, 0.75f, 0.0f);
	}
	glDisable(GL_BLEND);
}

void BossDrawGlow() {
	if (!active) return;
	float bob = (state == BS_DASH) ? 0.0f : sinf(phaseAnim * 1.4f) * 3.0f;
	float cx = bx + BW / 2, cy = by + BH / 2 + bob;

	// Dark ominous energy aura visible even through pitch-black darkness
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	float pulse = 1.0f + sinf(phaseAnim * 2.0f) * 0.10f;
	DrawDarkCircle(cx, cy, 66.0f * pulse, phase2 ? 0.25f : 0.14f, 0.02f, phase2 ? 0.08f : 0.28f, 0.42f, 0.0f);
	for (int i = 0; i < 6; i++) {
		float ang = -phaseAnim * 0.75f + i * (6.2831853f / 6.0f);
		float r = 38.0f + sinf(phaseAnim * 2.5f + i) * 7.0f;
		float wx = cx + cosf(ang) * r;
		float wy = cy + sinf(ang) * (r * 1.15f);
		DrawDarkCircle(wx, wy, 12.0f, 0.0f, 0.0f, 0.02f, 0.65f, 0.0f);
	}

	// Additive telegraph flare or lantern-burn sparks
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	if (state == BS_TELEGRAPH || burning) {
		float r = (state == BS_TELEGRAPH) ? 70.0f : 48.0f;
		DrawDarkCircle(cx, cy, r,
		               burning ? 1.0f : (phase2 ? 1.0f : 0.72f),
		               burning ? 0.70f : 0.14f,
		               burning ? 0.22f : (phase2 ? 0.20f : 0.95f),
		               burning ? 0.28f : 0.36f, 0.0f);
	}
	// Faint violet/crimson glow around the chest void core
	DrawDarkCircle(cx, cy - 2.0f, 22.0f, phase2 ? 0.95f : 0.65f, 0.18f, phase2 ? 0.20f : 0.95f, 0.26f, 0.0f);
	glDisable(GL_BLEND);

	// Slanted piercing eyes aligned with the 3/4 hooded face
	if (phase2 || state == BS_TELEGRAPH) glColor3f(1.0f, 0.20f, 0.20f);
	else                                  glColor3f(0.85f, 0.42f, 1.0f);
	float eyeX = cx + dir * 6.0f;
	float eyeY = by + bob + BH - 23.0f;
	DrawRect(eyeX - 7.0f, eyeY + 1.0f, 5, 3);
	DrawRect(eyeX + 2.0f, eyeY + 1.0f, 5, 3);
	glColor3f(1.0f, 0.90f, 0.95f);
	DrawRect(eyeX - 5.0f + dir * 1.0f, eyeY + 1.0f, 2, 2);
	DrawRect(eyeX + 3.0f + dir * 1.0f, eyeY + 1.0f, 2, 2);

	// Glowing bolt cores with dark rings
	for (int i = 0; i < MAX_BOLTS; i++) {
		if (!bolts[i].active) continue;
		if (phase2) glColor3f(1.0f, 0.28f, 0.22f);
		else        glColor3f(0.82f, 0.40f, 1.0f);
		DrawRect(bolts[i].x - 5, bolts[i].y - 5, 10, 10);
		glColor3f(1.0f, 0.92f, 0.96f);
		DrawRect(bolts[i].x - 2, bolts[i].y - 2, 4, 4);
	}
}

void BossDrawHud() {
	if (!active) return;
	const float bw = 420.0f, bh = 14.0f;
	const float x = WORLD_W / 2 - bw / 2, y = WORLD_H - 84.0f;
	float t = hp / MAX_HP;
	float st = shownHp / MAX_HP;
	float w = bw * t, sw = bw * st;

	// Dark translucent banner backing under the top HUD bar
	DrawRectA(x - 14, y - 8, bw + 28, bh + 28, 0.01f, 0.01f, 0.03f, 0.72f);

	// Boss name above the bar
	if (phase2) glColor3f(1.00f, 0.42f, 0.38f);
	else        glColor3f(0.92f, 0.84f, 0.98f);
	DrawTextCentered(WORLD_W / 2, y + bh + 6, phase2 ? "UMBRA KEEPER  -  ENRAGED" : "UMBRA KEEPER", GLUT_BITMAP_HELVETICA_12);

	// Recessed dark track
	glColor3f(0.10f, 0.09f, 0.15f);
	DrawRect(x, y, bw, bh);

	// Trailing delayed damage bar (warm gold/white)
	if (sw > w) {
		DrawRectA(x + w, y, sw - w, bh, 1.00f, 0.85f, 0.45f, 0.80f);
	}

	// Main gradient HP fill
	if (w > 0.0f) {
		glBegin(GL_QUADS);
		if (phase2) {
			glColor3f(0.58f, 0.06f, 0.10f);  glVertex2f(x,     y);
			glColor3f(0.58f, 0.06f, 0.10f);  glVertex2f(x + w, y);
			glColor3f(1.00f, 0.30f, 0.22f);  glVertex2f(x + w, y + bh);
			glColor3f(1.00f, 0.30f, 0.22f);  glVertex2f(x,     y + bh);
		} else {
			glColor3f(0.38f, 0.12f, 0.58f);  glVertex2f(x,     y);
			glColor3f(0.38f, 0.12f, 0.58f);  glVertex2f(x + w, y);
			glColor3f(0.80f, 0.36f, 0.96f);  glVertex2f(x + w, y + bh);
			glColor3f(0.80f, 0.36f, 0.96f);  glVertex2f(x,     y + bh);
		}
		glEnd();
		// Glossy upper highlight
		DrawRectA(x, y + bh * 0.55f, w, bh * 0.45f, 1.0f, 1.0f, 1.0f, 0.22f);
		// Warm burn glow at the edge while taking lantern damage
		if (burning) {
			float gx = x + w - 8.0f;
			if (gx < x) gx = x;
			DrawRectA(gx, y - 2.0f, 12.0f, bh + 4.0f, 1.0f, 0.86f, 0.35f, 0.55f);
		}
	}

	// Segment notches at 25%, 50% (enrage), and 75%
	DrawRectA(x + bw * 0.25f - 0.5f, y, 1.0f, bh, 0, 0, 0, 0.50f);
	DrawRectA(x + bw * 0.50f - 1.0f, y, 2.0f, bh, 0, 0, 0, 0.72f);
	DrawRectA(x + bw * 0.75f - 0.5f, y, 1.0f, bh, 0, 0, 0, 0.50f);

	// Metallic / glowing outer frame + end caps
	if (phase2) glColor3f(0.95f, 0.45f, 0.30f);
	else        glColor3f(0.68f, 0.52f, 0.85f);
	DrawRect(x - 2,      y + bh, bw + 4, 2);
	DrawRect(x - 2,      y - 2,  bw + 4, 2);
	DrawRect(x - 2,      y - 2,  2, bh + 4);
	DrawRect(x + bw,     y - 2,  2, bh + 4);
	DrawRect(x - 6,      y + 3,  4, bh - 6);
	DrawRect(x + bw + 2, y + 3,  4, bh - 6);

	if (fightFrames < 320) {
		glColor3f(1.0f, 0.85f, 0.45f);
		DrawTextCentered(WORLD_W / 2, y - 20.0f, "Keep the boss inside your lantern light to burn it!", GLUT_BITMAP_HELVETICA_12);
	}
}

bool BossHitPlayer(const Player &p, float &hitFromX) {
	if (!active) return false;
	// Forgiving 6 px inset on the boss body
	if (p.x < bx + BW - 6 && p.x + p.w > bx + 6 &&
	    p.y < by + BH - 6 && p.y + p.h > by + 6) {
		hitFromX = bx + BW / 2;
		return true;
	}
	for (int i = 0; i < MAX_BOLTS; i++) {
		if (!bolts[i].active) continue;
		if (p.x < bolts[i].x + 5 && p.x + p.w > bolts[i].x - 5 &&
		    p.y < bolts[i].y + 5 && p.y + p.h > bolts[i].y - 5) {
			hitFromX = bolts[i].x;
			bolts[i].active = false;
			return true;
		}
	}
	return false;
}

bool BossIsDefeated() { return defeated; }
