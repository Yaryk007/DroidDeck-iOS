// cc -Wall -o /tmp/t tools/test_touchpad.c && /tmp/t
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "../app/Touchpad.h"
static Touchpad t;
static Pad go(float ax, float ay, float bx, float by, bool press) {
    Pad p = {0};
    float at[2][2] = {{ax, ay}, {bx, by}};
    touchpad_split(&t, (const float (*)[2])at, press, &p);
    return p;
}
int main(void) {
    Pad p = go(0, 0, 0, 0, false); assert(!p.low && !p.left_x && !p.right_x);
    p = go(-1, 1, 0, 0, false); assert(p.low == PAD_LEFT_TOUCH && p.left_x == -32767 && p.left_y == 32767);
    p = go(-.5, 0, 0, 0, true); assert(p.low == (PAD_LEFT_TOUCH | PAD_LEFT_CLICK) && p.left_x == 0);
    p = go(.5, 0, 0, 0, true); assert(p.low == (PAD_LEFT_TOUCH | PAD_LEFT_CLICK) && p.left_x == 32767 && !p.right_x);  // stays left over the middle
    go(0, 0, 0, 0, false);
    p = go(.5, -1, 0, 0, true); assert(p.low == (PAD_RIGHT_TOUCH | PAD_RIGHT_CLICK) && p.right_x == 0 && p.right_y == -32767);
    go(0, 0, 0, 0, false);
    p = go(0, .3, 0, 0, true); assert(!p.low);                               // y alone: no half yet, so no click either
    p = go(-.2, .3, 0, 0, true); assert(p.low == (PAD_LEFT_TOUCH | PAD_LEFT_CLICK));
    p = go(-.2, .3, .7, .1, true); assert(p.low == (PAD_LEFT_TOUCH | PAD_RIGHT_TOUCH | PAD_LEFT_CLICK));  // the click does not move
    p = go(-.2, .3, .7, .1, false); assert(p.low == (PAD_LEFT_TOUCH | PAD_RIGHT_TOUCH));
    p = go(-.2, .3, .7, .1, true); assert(p.low & PAD_RIGHT_CLICK && !(p.low & PAD_LEFT_CLICK));  // the newest finger
    go(-.2, .3, .7, .1, false);
    p = go(-.2, .3, 0, 0, true); assert(p.low == (PAD_LEFT_TOUCH | PAD_LEFT_CLICK));              // the newest one has gone
    go(0, 0, 0, 0, false);
    go(.5, 0, 0, 0, false); p = go(.5, 0, .9, .9, false); assert(p.low == PAD_RIGHT_TOUCH && p.right_x == 0);  // two on one half
    p = go(0, 0, .9, .9, false); assert(p.low == PAD_RIGHT_TOUCH && p.right_x > 26000);                        // the other one takes over
    puts("ok");
}
