// One touchpad of a PlayStation controller as the two trackpads of a Steam Deck: its left half is the left one, its right half the right one.
#pragma once
#include <stdbool.h>
#include "../wine/Pads.h"

typedef struct { int side[2]; int last, clicked; } Touchpad;  // the trackpad each finger is on, that of the newest finger, and the pressed one: 1 left, 2 right, 0 none

static inline int16_t touchpad_axis(float v) { return (int16_t)((v < -1 ? -1 : v > 1 ? 1 : v) * 32767); }
// at: both fingers, -1 to 1 over the whole touchpad, up is positive, and 0,0 for a finger that is not there, as GameController has them.
// A finger stays with the trackpad it came down on, so a swipe over the middle ends at that one's edge. A second one on the same half does nothing.
static inline void touchpad_split(Touchpad *t, const float at[2][2], bool pressed, Pad *p) {
    for (int i = 0; i < 2; i++) {
        float x = at[i][0], y = at[i][1];
        if (x == 0 && y == 0) { t->side[i] = 0; continue; }
        if (!t->side[i] && x != 0) {  // y can come before x, and does not tell the half
            int side = x < 0 ? 1 : 2;
            if (t->side[!i] == side) continue;
            t->side[i] = t->last = side;
        }
        if (t->side[i] == 1) { p->low |= PAD_LEFT_TOUCH; p->left_x = touchpad_axis(x * 2 + 1); p->left_y = touchpad_axis(y); }
        if (t->side[i] == 2) { p->low |= PAD_RIGHT_TOUCH; p->right_x = touchpad_axis(x * 2 - 1); p->right_y = touchpad_axis(y); }
    }
    // There is one switch under the touchpad. It counts for the newest finger that is still there, until it is let go.
    if (!pressed) t->clicked = 0;
    else if (!t->clicked) t->clicked = t->side[0] == t->last || t->side[1] == t->last ? t->last : t->side[0] ? t->side[0] : t->side[1];
    if (t->clicked) p->low |= t->clicked == 1 ? PAD_LEFT_CLICK : PAD_RIGHT_CLICK;
}
