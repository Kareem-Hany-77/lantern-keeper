#ifndef BUTTON_LIST_H
#define BUTTON_LIST_H

#include "ui.h"

const int LIST_MAX = 4;

// A row or column of buttons with one highlighted
struct ButtonList {
	Button b[LIST_MAX];
	int count;
	int sel;
};

// Column: y = bottom edge of the TOP button. Row: y = bottom edge of the buttons.
void ListInit(ButtonList &l, const char *const *labels, int count,
              float cx, float y, float w, float h, float gap, bool horizontal);
void ListDraw(const ButtonList &l);
void ListStep(ButtonList &l, int dir);                  // move the highlight (wraps)
void ListHover(ButtonList &l, float x, float y);        // highlight the button under the mouse
int  ListClick(const ButtonList &l, float x, float y);  // index of the clicked button or -1

#endif
