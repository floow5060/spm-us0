/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Reconstructed from US0 action-command callbacks and the existing acdrv interfaces.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/mtx.h>
#include <wii/wpad.h>

extern "C" {

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 timer;
/* 0x08 */ s32 flashTimer;
/* 0x0C */ f32 angle;
/* 0x10 */ s32 pressed;
} PendulumWork;
SIZE_ASSERT(PendulumWork, 0x14)

void fn_8001E248(AcEntry * entry);
void fn_8001E2AC(AcEntry * entry);
void fn_8001E520(AcEntry * entry);
void fn_8001E530(s32 cameraId, void * param);

void fn_8001E248(AcEntry * entry)
{
    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(PendulumWork));
    PendulumWork * work = (PendulumWork *) entry->acDefEntry;
    memset(work, 0, sizeof(PendulumWork));
    work->state = 0;
    work->angle = 265.0f;
}

void fn_8001E2AC(AcEntry * entry)
{
    PendulumWork * work = (PendulumWork *) entry->acDefEntry;
    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            break;
        case 10:
        {
            if (++work->timer >= 300)
            {
                work->pressed = 0;
                work->state = 20;
                break;
            }
            if (wpadGetButtonsPressed(0) & WPAD_BTN_2)
            {
                work->pressed = 1;
                work->state = 20;
                break;
            }

            f32 angle = work->angle;
            work->angle = reviseAngle(angle + 5.0f);
            if ((angle < 90.0f && work->angle >= 90.0f) ||
                (angle < 270.0f && work->angle >= 270.0f))
                spsndSFXOn("SFX_I_AC_GAUGE_MOVE1");
            break;
        }
        case 20:
            if (work->pressed)
            {
                work->timer = 0;
                work->flashTimer = 4;
                spsndSFXOn("SFX_I_AC_BUTTON_OK1");
                work->state++;
            }
            else
            {
                spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                work->state = 30;
            }
            break;
        case 21:
            if (work->flashTimer > 0)
                work->flashTimer--;
            if (++work->timer >= 48)
                work->state = 30;
            break;
        case 30:
            if (work->pressed)
            {
                f32 value = 1.0f - fabsf(sinf(DEG_TO_RAD(work->angle)));
                if (value < 0.25f)
                    entry->results = 2;
                else if (value < 0.4f)
                    entry->results = 3;
                else if (value < 0.55f)
                    entry->results = 4;
                else if (value < 0.7f)
                    entry->results = 5;
                else if (value < 0.85f)
                    entry->results = 6;
                else
                    entry->results = 7;
            }
            else
                entry->results = 2;
            work->state++;
            break;
        case 31:
            break;
    }
}

void fn_8001E520(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void fn_8001E530(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    PendulumWork * work = (PendulumWork *) entry->acDefEntry;
    u32 flags = 0;
    if (work->flashTimer > 0)
        flags |= 4;
    fn_80040664(flags, 0.0f, 0.0f, 30.0f, 60.0f, 90.0f, entry->colour.a);

    Vec3 pos;
    pos.x = 88.0f * sinf(DEG_TO_RAD(work->angle));
    pos.y = 30.0f;
    pos.z = 0.0f;
    iconDispGxAlpha(1.0f, &pos, 0x10, 0x1c, entry->colour.a);
}

}
