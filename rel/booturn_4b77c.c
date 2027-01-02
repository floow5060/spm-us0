// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling.h>
#include <spm/wpadmgr.h>
#include <spm/mapdrv.h>
#include <msl/math.h>

extern "C" {

extern const char lbl_1_rodata_480B4[];
enum
{
    FLOOR = 89, QUARTER_TURN = 1, MAX_TILT = 9, MIN_TILT, SENSITIVITY,
    FAST_RATE = 16, SLOW_RATE = 29, FAST_FACTOR
};

void fn_1_4B77C();

void fn_1_4B77C()
{
    WpadWork * pad = wpadGetWork();
    f32 step;
    if (lbl_1_bss_E7C->state <= 0x4000000)
        step = lbl_1_rodata_484C8[SLOW_RATE] * lbl_1_bss_E7C->delta;
    else
        step = lbl_1_rodata_484C8[FAST_FACTOR] * (lbl_1_rodata_484C8[FAST_RATE] * lbl_1_bss_E7C->delta);

    f32 tilt = -pad->statuses[0][0].verticalPos.y;
    if (tilt > lbl_1_rodata_484C8[MAX_TILT])
        tilt = lbl_1_rodata_484C8[MAX_TILT];
    if (tilt < lbl_1_rodata_484C8[MIN_TILT])
        tilt = lbl_1_rodata_484C8[MIN_TILT];
    tilt *= lbl_1_rodata_484C8[SENSITIVITY];
    lbl_1_bss_E7C->targetAngle = lbl_1_rodata_484C8[QUARTER_TURN] * tilt;
    if (fabsf(lbl_1_bss_E7C->targetAngle - lbl_1_bss_E7C->platformAngle) < step)
        lbl_1_bss_E7C->platformAngle = lbl_1_bss_E7C->targetAngle;
    else if (lbl_1_bss_E7C->targetAngle - lbl_1_bss_E7C->platformAngle >= lbl_1_rodata_484C8[ZERO])
        lbl_1_bss_E7C->platformAngle += step;
    else
        lbl_1_bss_E7C->platformAngle -= step;

    mapObjRotate(lbl_1_rodata_480B4 + FLOOR, lbl_1_rodata_484C8[ZERO], lbl_1_rodata_484C8[ZERO], lbl_1_bss_E7C->platformAngle);
}

}
