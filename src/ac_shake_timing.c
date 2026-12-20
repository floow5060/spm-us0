/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Reconstructed from US0 action-command callbacks and the existing acdrv interfaces.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/wpadmgr.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/mtx.h>

extern "C" {

typedef struct
{
    u32 flags;
    s32 position;
} ShakeTarget;
SIZE_ASSERT(ShakeTarget, 8)

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ f32 position;
/* 0x08 */ s32 gap;
/* 0x0C */ f32 displayProgress;
/* 0x10 */ s32 hits;
/* 0x14 */ s32 current;
/* 0x18 */ ShakeTarget targets[4];
/* 0x38 */ s32 soundId;
/* 0x3C */ s32 directionX;
/* 0x40 */ s32 directionY;
/* 0x44 */ s32 directionZ;
} ShakeTimingWork;
SIZE_ASSERT(ShakeTimingWork, 0x48)

void fn_8001DA60(AcEntry * entry);
void fn_8001DE68(AcEntry * entry);

// NOT_DECOMPILED fn_8001D9C8

static inline void checkAxis(const f32 & value, s32 * direction, s32 * shook)
{
    if (fabs(value) > 1.0)
    {
        if (value > 1.0f && *direction > 0)
        {
            *direction = -*direction;
            *shook = 1;
        }
        else if (value < -1.0f && *direction < 0)
        {
            *direction = -*direction;
            *shook = 1;
        }
    }
}

void fn_8001DA60(AcEntry * entry)
{
    ShakeTimingWork * work = (ShakeTimingWork *) entry->acDefEntry;
    WpadWork * pad = wpadGetWork();

    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            work->soundId = spsndSFXOn("SFX_I_AC_GAGE_UP_LP1");
            break;

        case 10:
        {
            work->position += 1.5f;
            if (work->position > 302.0f)
            {
                work->current = 4;
                work->state++;
                break;
            }

            ShakeTarget * target = &work->targets[work->current];
            if (work->position > target->position + 24)
            {
                if (!(target->flags & 1))
                    spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                work->current++;
                break;
            }

            s32 inRange = work->position >= target->position - 24;
            if (target->flags & 1)
                break;

            KPADStatus * status = pad->pastStatuses[0];
            s32 shook = 0;
            if (status->extensionType <= KPAD_EXTENSION_FS)
            {
                Vec3 acc = {0};
                for (s32 i = 0; i < pad->kpadReadRet[0]; i++, status++)
                {
                    acc.x += status->acceleration.x;
                    acc.y += status->acceleration.y;
                    acc.z += status->acceleration.z;
                    acc.x *= 0.5f;
                    acc.y *= 0.5f;
                    acc.z *= 0.5f;
                }
                checkAxis(acc.x, &work->directionX, &shook);
                checkAxis(acc.y, &work->directionY, &shook);
                checkAxis(acc.z, &work->directionZ, &shook);
            }

            if (!shook || work->position < target->position - 24 - work->gap * 35 / 100)
                break;

            target->flags |= 1;
            if (inRange)
            {
                target->flags |= 2;
                work->hits++;
                spsndSFXOn("SFX_I_AC_BUTTON_OK1");
            }
            else
                spsndSFXOn("SFX_I_AC_BUTTON_NG1");
            break;
        }

        case 11:
            work->position += 1.0f;
            if (work->position > 312.0f)
                work->state = 20;
            break;

        case 20:
            spsndSFXOff(work->soundId);
            entry->results = work->hits + 3;
            work->state++;
            break;

        case 21:
            break;
    }
}

void fn_8001DE68(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

// NOT_DECOMPILED fn_8001DE78

}
