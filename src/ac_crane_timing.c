/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Reconstructed from US0 action-command callbacks and the existing acdrv interfaces.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/effdrv.h>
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

EffEntry * fn_800BDEE0(s32 type, f32 x, f32 y, f32 z);

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 timer;
/* 0x08 */ f32 progress;
/* 0x0C */ f32 angle;
/* 0x10 */ f32 x;
/* 0x14 */ f32 speed;
/* 0x18 */ f32 startSpeed;
/* 0x1C */ s32 speedTimer;
/* 0x20 */ s32 pressed;
/* 0x24 */ s32 inRange;
/* 0x28 */ s32 soundId;
} CraneWork;
SIZE_ASSERT(CraneWork, 0x2c)

void fn_80022420(AcEntry * entry);
void fn_800224A0(AcEntry * entry);
void fn_80022894(AcEntry * entry);
void fn_800228A4(s32 cameraId, void * param);

void fn_80022420(AcEntry * entry)
{
    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(CraneWork));
    CraneWork * work = (CraneWork *) entry->acDefEntry;
    memset(work, 0, sizeof(CraneWork));
    work->state = 0;
    work->angle = 270.0f;
    work->x = 100.0f * sinf(DEG_TO_RAD(work->angle));
}

void fn_800224A0(AcEntry * entry)
{
    CraneWork * work = (CraneWork *) entry->acDefEntry;
    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            work->soundId = spsndSFXOn("SFX_I_AC_GAGE_UP_LP1");
            break;

        case 10:
        {
            if (++work->timer > 600)
            {
                work->state = 20;
                break;
            }

            f32 speed;
            if (work->progress < 25.0f)
                speed = 4.0f;
            else if (work->progress < 50.0f)
                speed = 4.5f;
            else if (work->progress < 75.0f)
                speed = 5.0f;
            else
                speed = 5.5f;

            if (work->speed != speed)
            {
                work->speedTimer++;
                if (work->speedTimer >= 10)
                {
                    work->speed = speed;
                    work->startSpeed = speed;
                    work->speedTimer = 0;
                }
                else
                    work->speed = intplGetValue(0, work->startSpeed, speed, work->speedTimer, 10);
            }

            f32 angle = work->angle;
            work->angle = reviseAngle(angle + work->speed);
            work->x = 100.0f * sinf(DEG_TO_RAD(work->angle));

            f32 offset;
            if (speed < 5.0f)
                offset = 5.0f;
            else if (speed < 6.0f)
                offset = 2.0f;
            else
                offset = 0.0f;
            if ((angle < 90.0f + offset && work->angle >= 90.0f + offset) ||
                (angle < 270.0f + offset && work->angle >= 270.0f + offset))
                spsndSFXOn("SFX_I_AC_GAUGE_MOVE1");

            s32 wasInRange = work->inRange;
            // US0 measures the distance from the centre by subtracting the moving x.
            if (fabsf(-work->x) < 40.0f)
                work->inRange = 1;
            else
            {
                work->inRange = 0;
                if (wasInRange)
                    work->pressed = 0;
            }

            if ((wpadGetButtonsPressed(0) & WPAD_BTN_2) && !work->pressed)
            {
                if (work->inRange)
                {
                    if (work->progress < 25.0f)
                        work->progress += 13.5f;
                    else if (work->progress < 50.0f)
                        work->progress += 9.0f;
                    else if (work->progress < 75.0f)
                        work->progress += 6.75f;
                    else
                        work->progress += 5.4f;

                    if (work->progress > 100.0f)
                        work->progress = 100.0f;
                    spsndSFXOn("SFX_I_AC_BUTTON_OK1");
                    fn_800BDEE0(0, 0.0f, 80.0f, 0.0f);
                }
                else
                    spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                work->pressed = 1;
            }
            work->progress -= 1.0f / 15;
            if (work->progress < 0.0f)
                work->progress = 0.0f;
            spsndSFX_pit(work->soundId, (s16) (4096.0f * work->progress / 100.0f));
            break;
        }

        case 20:
            spsndSFXOff(work->soundId);
            if (work->progress < 25.0f)
                entry->results = 2;
            else if (work->progress < 50.0f)
                entry->results = 3;
            else if (work->progress < 75.0f)
                entry->results = 4;
            else if (work->progress < 100.0f)
                entry->results = 5;
            else
                entry->results = 6;
            work->state++;
            break;

        case 21:
            break;
    }
}

void fn_80022894(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void fn_800228A4(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    CraneWork * work = (CraneWork *) entry->acDefEntry;
    Vec3 pos, center;
    f32 offsets[] = {-20.0f, 20.0f, -20.0f, 20.0f};
    u16 flags[] = {0, 4, 8, 12};

    fn_8003F81C(0, 4, 0.0f, 0.0f, work->progress / 100.0f, 25.0f, 50.0f, 75.0f,
                entry->colour.a, 1.0f);
    pos.x = 0.0f;
    pos.y = 60.0f;
    pos.z = 0.0f;
    iconDispGxAlpha(0.8f, &pos, 0x10, work->inRange ? 0x1b : 0x17, entry->colour.a);

    center.x = work->x;
    center.y = 80.0f;
    center.z = 0.0f;
    for (s32 i = 0; i < 4; i++)
    {
        pos.x = center.x + offsets[i];
        pos.y = center.y;
        pos.z = center.z;
        iconDispGxAlpha(1.0f, &pos, 0x10UL | flags[i], 0x20, entry->colour.a);
    }
}

}
