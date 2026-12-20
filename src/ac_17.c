/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    US0 action-command slot 17. The original source filename is unknown.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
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
/* 0x08 */ s32 round;
/* 0x0C */ bool correct[5];
/* 0x11 */ u8 unknown_0x11;
/* 0x12 */ u8 padding[2];
/* 0x14 */ s32 resultTimer;
/* 0x18 */ s32 poseId;
/* 0x1C */ s32 direction;
/* 0x20 */ s32 rotationFrame;
} TiltWork;
SIZE_ASSERT(TiltWork, 0x24)

void fn_80249864(AcEntry * entry);
void fn_802498C0(AcEntry * entry);
void fn_80249CBC(AcEntry * entry);

void fn_80249864(AcEntry * entry)
{
    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(TiltWork));
    TiltWork * work = (TiltWork *) entry->acDefEntry;
    memset(work, 0, sizeof(TiltWork));
    work->poseId = -1;
    work->direction = -1;
}

void fn_802498C0(AcEntry * entry)
{
    TiltWork * work = (TiltWork *) entry->acDefEntry;
    WpadWork * pad = wpadGetWork();

    switch (work->state)
    {
        case 0:
            if (!animGroupBaseAsync("n_controler", 0, NULL))
                break;
            work->poseId = animPoseEntry("n_controler", 0);
            animPoseSetMaterialFlagOn(work->poseId, 0x60000000);
            animPoseSetAnim(work->poseId, "O_1", true);
            entry->results = 1;
            work->state = 10;
            break;

        case 10:
            if (animPoseGetLoopTimes(work->poseId) < 1.0f)
                break;
            animPoseSetAnim(work->poseId, "Z_1", true);
            work->timer = 0;
            work->state++;
            break;

        case 11:
            if (++work->timer > 30)
            {
                work->timer = 0;
                work->state = 20;
                if (fabsf(pad->statuses[0][0].acceleration.z) > 0.65f)
                    work->unknown_0x11 = 1;
            }
            break;

        case 20:
            if (irand(10000) < 5000)
                work->direction = 0;
            else
                work->direction = 1;
            work->rotationFrame = 0;
            work->state++;
            // fall through
        case 21:
            if (work->rotationFrame < 15 && ++work->rotationFrame >= 15)
            {
                work->rotationFrame = 15;
                work->state++;
                work->timer = 0;
            }
            break;

        case 22:
            if (++work->timer >= 30)
            {
                work->state++;
                work->timer = 0;
            }
            break;

        case 23:
        {
            if (++work->timer >= 90)
            {
                work->correct[work->round] = false;
                work->resultTimer = 0;
                work->unknown_0x11 = 1;
                spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                work->state = 30;
                break;
            }
            s32 result = 0;
            if (pad->statuses[0][0].acceleration.z >= 0.65f)
            {
                if (work->direction == 0)
                    result = 1;
                else
                    result = 2;
            }
            else if (pad->statuses[0][0].acceleration.z <= -0.65f)
            {
                if (work->direction == 1)
                    result = 1;
                else
                    result = 2;
            }
            if (result)
            {
                work->correct[work->round] = result == 1;
                work->resultTimer = 0;
                work->unknown_0x11 = 1;
                if (result == 1)
                    spsndSFXOn("SFX_I_AC_BUTTON_OK1");
                else
                    spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                work->state = 30;
            }
            break;
        }

        case 30:
            if (++work->resultTimer >= 30)
            {
                if (++work->round >= 5)
                    work->state = 50;
                else
                {
                    work->direction = -1;
                    work->timer = 0;
                    work->state = 20;
                }
            }
            break;

        case 40:
            work->direction = -1;
            work->resultTimer = 0;
            work->state++;
            // fall through
        case 41:
            if (++work->resultTimer >= 18)
            {
                work->timer = 0;
                work->state = 20;
            }
            break;

        case 50:
            work->timer = 0;
            work->state++;
            // fall through
        case 51:
            if (++work->timer >= 30)
            {
                s32 i;
                s32 count = 0;
                for (i = 0; i < work->round; i++)
                {
                    if (work->correct[i])
                        count++;
                }
                entry->results = count + 2;
                work->state++;
            }
            break;
        case 52:
            break;
    }
}

void fn_80249CBC(AcEntry * entry)
{
    TiltWork * work = (TiltWork *) entry->acDefEntry;
    if (work->poseId >= 0)
    {
        animPoseRelease(work->poseId);
        work->poseId = -1;
    }
    __memFree(HEAP_MAP, work);
}

// NOT_DECOMPILED fn_80249D08

}
