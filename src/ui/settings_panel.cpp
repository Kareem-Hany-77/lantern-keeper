#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdio.h>
#include "settings_panel.h"
#include "settings.h"
#include "config.h"
#include "shapes.h"
#include "text.h"
#include "ui.h"
#include "sound.h"
#include "decor.h"

// Layout (world units, centred in WORLD_W x WORLD_H)
static const float PW = 420, PH = 470;
static const float PX = (WORLD_W - PW) / 2, PY = (WORLD_H - PH) / 2;
static const float ROW_X = PX + 22, ROW_W = PW - 44, ROW_H = 38;     // one selectable row
static const float ROW_Y[3] = { PY + 360, PY + 310, PY + 260 };      // music, effects, fullscreen
static const float BAR_X = PX + 200, BAR_BLOCK = 13, BAR_GAP = 2;    // 10 blocks make the volume bar
static const float BAR_W = VOLUME_STEPS * (BAR_BLOCK + BAR_GAP);

enum { ROW_MUSIC, ROW_SFX, ROW_FULLSCREEN, ROW_BACK, ROW_COUNT };
static int  sel = 0;
static int  dragging = -1;           // which volume bar the mouse is sliding, or -1
static Button back;

void SettingsPanelOpen() {
	sel = 0;  dragging = -1;
	back.label = "BACK";  back.w = 220;  back.h = 42;  back.x = WORLD_W / 2 - 110;  back.y = PY + 24;
}

static void DrawBar(float y, int value) {
	const float onTop[4]  = { 1.00f, 0.78f, 0.28f, 1.0f }, onBot[4]  = { 0.85f, 0.45f, 0.10f, 1.0f };
	const float offTop[4] = { 0.22f, 0.22f, 0.30f, 1.0f }, offBot[4] = { 0.12f, 0.12f, 0.18f, 1.0f };
	for (int i = 0; i < VOLUME_STEPS; i++) {
		float x = BAR_X + i * (BAR_BLOCK + BAR_GAP);
		if (i < value) DrawChamfered(x, y + 10, BAR_BLOCK, 20, 2.5f, onTop, onBot);
		else           DrawChamfered(x, y + 10, BAR_BLOCK, 20, 2.5f, offTop, offBot);
	}
}

static void DrawRow(int row, const char *label) {
	float y = ROW_Y[row];
	if (sel == row) {
		const float top[4] = { 0.95f, 0.55f, 0.12f, 0.30f }, bot[4] = { 0.60f, 0.30f, 0.05f, 0.16f };
		DrawChamfered(ROW_X, y, ROW_W, ROW_H, 8, top, bot);
		DrawChamferedOutline(ROW_X, y, ROW_W, ROW_H, 8, 0.95f, 0.65f, 0.25f, 0.8f, 1.5f);
	}
	glColor3f(0.96f, 0.91f, 0.80f);
	DrawText(PX + 36, y + 14, label, GLUT_BITMAP_HELVETICA_12);
}

static void ControlsBox() {
	static const char *what[4] = { "MOVE", "JUMP", "RESTART", "PAUSE" };
	static const char *keys[4] = { "ARROWS / A D", "SPACE", "R", "P / ESC" };
	DrawDivider(PX + PW / 2, PY + 245, PW / 2 - 28);
	glColor3f(0.80f, 0.62f, 0.32f);
	DrawTextSized(PX + 36, PY + 223, "CONTROLS", 15, true, 2);
	for (int i = 0; i < 4; i++) {
		float y = PY + 190 - i * 28;
		glColor3f(0.80f, 0.80f, 0.86f);
		DrawText(PX + 36, y + 7, what[i], GLUT_BITMAP_HELVETICA_12);
		DrawKeycap(BAR_X, y, keys[i]);
	}
}

void SettingsPanelDraw() {
	char text[16];
	DrawRectA(0, 0, WORLD_W, WORLD_H, 0, 0, 0, 0.72f);
	DrawPanel(PX, PY, PW, PH);
	glColor3f(1.0f, 0.72f, 0.25f);
	DrawTextSizedCentered(WORLD_W / 2, PY + PH - 48, "SETTINGS", 32, true, 4);
	DrawDivider(WORLD_W / 2, PY + PH - 62, 100);

	DrawRow(ROW_MUSIC, "MUSIC");
	DrawBar(ROW_Y[ROW_MUSIC], SettingsMusic());
	DrawRow(ROW_SFX, "SOUND EFFECTS");
	DrawBar(ROW_Y[ROW_SFX], SettingsSfx());
	sprintf(text, "%d%%", SettingsMusic() * 10);
	glColor3f(0.75f, 0.75f, 0.82f);
	DrawText(BAR_X + BAR_W + 10, ROW_Y[ROW_MUSIC] + 14, text, GLUT_BITMAP_HELVETICA_12);
	sprintf(text, "%d%%", SettingsSfx() * 10);
	DrawText(BAR_X + BAR_W + 10, ROW_Y[ROW_SFX] + 14, text, GLUT_BITMAP_HELVETICA_12);

	DrawRow(ROW_FULLSCREEN, "FULLSCREEN  (F11)");
	if (SettingsFullscreen()) glColor3f(1.0f, 0.75f, 0.25f); else glColor3f(0.55f, 0.53f, 0.60f);
	DrawTextSized(BAR_X, ROW_Y[ROW_FULLSCREEN] + 12, SettingsFullscreen() ? "ON" : "OFF", 19, true, 2);

	ControlsBox();
	DrawButton(back, sel == ROW_BACK);
}

// ---- changing values ----
static void SetBar(int row, int v) {
	if (row == ROW_MUSIC) { if (v != SettingsMusic()) SettingsSetMusic(v); }
	else if (v != SettingsSfx()) { SettingsSetSfx(v);  SoundPlay(SFX_OIL_PICKUP); }   // let them hear the new level
}

static int BarValueAt(float x) {
	int v = (int)((x - BAR_X) / BAR_W * VOLUME_STEPS + 0.5f);
	return v < 0 ? 0 : (v > VOLUME_STEPS ? VOLUME_STEPS : v);
}

static void Adjust(int dir) {
	if (sel == ROW_MUSIC)      SetBar(ROW_MUSIC, SettingsMusic() + dir);
	if (sel == ROW_SFX)        SetBar(ROW_SFX, SettingsSfx() + dir);
	if (sel == ROW_FULLSCREEN) { SettingsSetFullscreen(!SettingsFullscreen());  SoundPlay(SFX_CLICK); }
}

// ---- keyboard ----
bool SettingsPanelKey(unsigned char key) {
	if (key == 27) return true;
	if (key == 13) {
		SoundPlay(SFX_CLICK);
		if (sel == ROW_BACK) return true;
		if (sel == ROW_FULLSCREEN) Adjust(1);
	}
	return false;
}

bool SettingsPanelSpecialKey(int key) {
	if (key == GLUT_KEY_UP)    { sel = (sel + ROW_COUNT - 1) % ROW_COUNT;  SoundPlay(SFX_CLICK); }
	if (key == GLUT_KEY_DOWN)  { sel = (sel + 1) % ROW_COUNT;              SoundPlay(SFX_CLICK); }
	if (key == GLUT_KEY_LEFT)  Adjust(-1);
	if (key == GLUT_KEY_RIGHT) Adjust(+1);
	return false;
}

// ---- mouse ----
static int RowAt(float x, float y) {
	for (int i = 0; i < 3; i++)
		if (x >= ROW_X && x <= ROW_X + ROW_W && y >= ROW_Y[i] && y <= ROW_Y[i] + ROW_H) return i;
	return PointInButton(back, x, y) ? ROW_BACK : -1;
}

void SettingsPanelMouseMove(float wx, float wy) {
	int r = RowAt(wx, wy);
	if (r >= 0 && r != sel) sel = r;
}

bool SettingsPanelMouseClick(float wx, float wy) {
	int r = RowAt(wx, wy);
	if (r < 0) return false;
	sel = r;
	if (r == ROW_BACK) { SoundPlay(SFX_CLICK);  return true; }
	if (r == ROW_FULLSCREEN) { Adjust(1);  return false; }
	if (wx >= BAR_X - 8 && wx <= BAR_X + BAR_W + 8) { dragging = r;  SetBar(r, BarValueAt(wx)); }
	return false;
}

void SettingsPanelMouseDrag(float wx, float wy) {
	if (dragging >= 0) SetBar(dragging, BarValueAt(wx));
}

void SettingsPanelMouseRelease() { dragging = -1; }
