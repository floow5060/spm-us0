/*
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/mario.h>
#include <spm/spmario.h>

extern "C" {

typedef struct
{
/* 0x00 */ f32 shift; // moves towards target
/* 0x04 */ f32 target; // signed shift target or zero
/* 0x08 */ f32 rate; // 0 to 1, share of the remaining distance per frame
/* 0x0C */ f32 moveAmount; // signed motion accumulated over time
/* 0x10 */ f32 rateGrowing; // 0 or 1
/* 0x14 */ u8 unknown_0x14[0x18 - 0x14];
/* 0x18 */ OSTime time;
/* 0x20 */ f32 moveThreshold; // moveAmount that changes the target
/* 0x24 */ f32 maxSpeed;
/* 0x28 */ f32 rateStep;
/* 0x2C */ f32 previousX; // last position sampled during directional movement
/* 0x30 */ f32 previousZ;
} ShiftWork;
SIZE_ASSERT(ShiftWork, 0x38)

extern f32 lbl_8056CF94; // Shift target distance, initially 25.0f

static ShiftWork work;
static ShiftWork * wp = &work;

static inline void resetShift()
{
    wp->shift = 0.0f;
    wp->target = 0.0f;
    wp->rate = 0.0f;
    wp->moveAmount = 0.0f;
    wp->rateGrowing = 0.0f;
    wp->moveThreshold = 300.0f;
    wp->maxSpeed = 3.0f;
    wp->rateStep = 0.002f;
    wp->previousX = 0.0f;
    wp->previousZ = 0.0f;
}

// Scales a value per frame at 60 fps by the time since the last update.
static inline f32 shiftStep(f32 value)
{
    u64 previous = (u64) OSTicksToMilliseconds(wp->time);
    u64 now = (u64) OSTicksToMilliseconds(gp->time);
    u64 elapsed;
    if (now >= previous)
        elapsed = now - previous;
    else
        // US0 subtracts from the last counter value and does not add a rollover tick.
        elapsed = 0xffffffffffffffffULL - previous + now;
    return 60.0f * value * (f32) elapsed / 1000.0f;
}

void fn_80053F68(CamEntry * cam, MarioWork * mp, f32 * out);
void fn_80053F04();
void fn_80054688();
void fn_8005466C();

void fn_80053F04()
{
    resetShift();
}

// Shifts the view to the side in which the player keeps moving.
void fn_80053F68(CamEntry * cam, MarioWork * mp, f32 * out)
{
    f32 delta;
    f32 targetShift = lbl_8056CF94;
    bool direct = false;
    if (cam->flag & 0x10000)
        direct = true;

    if (direct)
    {
        wp->rate = 1.0f;
        delta = 0.0f;
        wp->target = 0.0f;
        wp->rateGrowing = 1.0f;
    }
    else
    {
        delta = mp->pseudoJoystickX;
        if (delta > 0.0f)
            delta = 25.0f;
        if (delta < 0.0f)
            delta = -25.0f;
        // No movement, for example against a wall
        if (mp->position.x == wp->previousX && mp->position.z == wp->previousZ)
            delta = 0.0f;
        wp->previousX = mp->position.x;
        wp->previousZ = mp->position.z;
    }

    if (delta)
    {
        if (delta < 0.0f)
        {
            if (wp->moveAmount > 0.0f)
                wp->moveAmount = shiftStep(delta);
            else
                wp->moveAmount += shiftStep(delta);
            if (wp->moveAmount <= -wp->moveThreshold)
            {
                wp->rateGrowing = 1.0f;
                if (wp->target > 0.0f)
                    wp->rate = 0.0f;
                wp->target = -targetShift;
                wp->moveAmount = -wp->moveThreshold;
            }
        }
        else
        {
            if (wp->moveAmount < 0.0f)
                wp->moveAmount = shiftStep(delta);
            else
                wp->moveAmount += shiftStep(delta);
            if (wp->moveAmount >= wp->moveThreshold)
            {
                wp->rateGrowing = 1.0f;
                if (wp->target < 0.0f)
                    wp->rate = 0.0f;
                wp->target = targetShift;
                wp->moveAmount = wp->moveThreshold;
            }
        }
    }

    if (wp->rateGrowing)
    {
        wp->rate += shiftStep(wp->rateStep);
        if (wp->rate > 1.0f)
            wp->rate = 1.0f;
    }
    if (wp->target - wp->shift == 0.0f)
    {
        wp->rate = 0.0f;
        wp->rateGrowing = 0.0f;
    }

    f32 distance = wp->target - wp->shift;
    f32 speed = wp->rate * distance;
    if (distance > 0.0f)
    {
        if (distance < 0.0001f)
            speed = distance;
        if (speed > wp->maxSpeed)
            speed = wp->maxSpeed;
    }
    else
    {
        if (distance > -0.0001f)
            speed = distance;
        if (speed < -wp->maxSpeed)
            speed = -wp->maxSpeed;
    }

    if (delta || direct)
    {
        wp->shift += shiftStep(speed);
        if (wp->target < 0.0f)
        {
            if (wp->shift < wp->target)
                wp->shift = wp->target;
        }
        else
        {
            if (wp->shift > wp->target)
                wp->shift = wp->target;
        }
    }
    else
    {
        wp->rate = 0.0f;
    }
    *out = wp->shift;
}

void fn_8005466C()
{
    wp->time = gp->time;
}

void fn_80054688()
{
    resetShift();
}

}
