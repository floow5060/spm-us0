/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Reconstructed from US0 action-command callbacks and the existing acdrv interfaces.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/wpadmgr.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/mtx.h>

extern "C" {

typedef struct
{
/* 0x00 */ u16 flags;
/* 0x02 */ u8 unknown_0x2[6];
/* 0x08 */ s32 timer;
/* 0x0C */ f32 gain;
/* 0x10 */ f32 decay;
/* 0x14 */ f32 progress;
/* 0x18 */ f32 displayProgress;
/* 0x1C */ f32 targetSpeed;
/* 0x20 */ f32 target;
/* 0x24 */ s32 divisions;
/* 0x28 */ s32 state;
/* 0x2C */ s32 directionX;
/* 0x30 */ s32 directionY;
/* 0x34 */ s32 directionZ;
/* 0x38 */ s32 soundId;
} ShakeWork;
SIZE_ASSERT(ShakeWork, 0x3c)

void fn_8023DFD0(AcEntry * entry);
void fn_8023E1B4(AcEntry * entry);
void fn_8023E824(AcEntry * entry);
void fn_8023E86C(s32 cameraId, void * param);
f32 fn_8023ED2C(AcEntry * entry);

void fn_8023DFD0(AcEntry * entry)
{
    entry->results = 0;
    ShakeWork * work = (ShakeWork *) __memAlloc(HEAP_MAP, sizeof(ShakeWork));
    entry->acDefEntry = work;
    memset(work, 0, sizeof(ShakeWork));

    switch (entry->type)
    {
        case 9:
        case 10:
        case 11:
            work->divisions = 0;
            work->timer = 30;
            work->gain = 100.0f / 30;
            work->decay = 0.0f;
            work->target = 0.0f;
            work->flags |= 8;
            break;
        case 12:
            work->divisions = 5;
            work->timer = 240;
            work->gain = 100.0f / 12;
            work->decay = work->gain / 120.0f;
            work->target = 0.0f;
            break;
        case 13:
            work->divisions = 4;
            work->timer = 240;
            work->gain = 100.0f / 16;
            work->decay = work->gain / 120.0f;
            work->target = 0.0f;
            break;
        case 14:
            work->divisions = 4;
            work->timer = 240;
            work->gain = 100.0f / 20;
            work->decay = work->gain / 120.0f;
            work->target = 0.0f;
            break;
        case 15:
            work->divisions = 6;
            work->timer = 300;
            work->gain = 100.0f / 24;
            work->decay = work->gain / 120.0f;
            work->target = 0.0f;
            break;
        case 16:
            work->divisions = 0;
            work->timer = 30;
            work->gain = 100.0f / 30;
            work->decay = -work->gain / 120.0f;
            work->target = 0.0f;
            work->flags |= 8;
            break;
    }

    work->progress = 0.0f;
    work->displayProgress = 0.0f;
    work->state = 0;
    work->directionX = 1;
    work->directionY = 1;
    work->directionZ = 1;
}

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

void fn_8023E1B4(AcEntry * entry)
{
    ShakeWork * work = (ShakeWork *) entry->acDefEntry;
    WpadWork * pad = wpadGetWork();
    KPADStatus * status = pad->statuses[0];

    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->soundId = spsndSFXOn("SFX_I_AC_GAGE_UP_LP1");
            work->state = 10;
            break;

        case 10:
        {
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
                if (entry->type == 15)
                    checkAxis(acc.z, &work->directionZ, &shook);
                else
                {
                    checkAxis(acc.x, &work->directionX, &shook);
                    checkAxis(acc.y, &work->directionY, &shook);
                    checkAxis(acc.z, &work->directionZ, &shook);
                }
            }

            if (!(work->flags & 4))
            {
                if (shook)
                    work->progress += work->gain;
                if (work->progress >= 100.0f)
                {
                    work->progress = 100.0f;
                    work->flags |= 4;
                    if (work->flags & 1)
                        work->flags |= 2;
                    else
                    {
                        work->state = 20;
                        break;
                    }
                }
                else
                {
                    work->progress -= work->decay;
                    if (work->progress < 0.0f)
                        work->progress = 0.0f;
                }
            }
            else if (work->flags & 2)
            {
                work->progress -= 1.5f * work->decay;
                if (work->progress < 0.0f)
                {
                    work->progress = 0.0f;
                    work->flags &= ~6;
                }
            }

            if (work->flags & 0x10)
            {
                work->target += work->targetSpeed;
                if (work->target < 0.0f)
                {
                    work->target = 0.0f;
                    work->targetSpeed *= -1.0f;
                }
                if (work->target > 100.0f)
                {
                    work->target = 100.0f;
                    work->targetSpeed *= -1.0f;
                }
            }

            spsndSFX_pit(work->soundId, (s16) (4096.0f * work->progress / 100.0f));
            if (work->flags & 8)
            {
                if (work->flags & 4)
                    work->state = 20;
            }
            else if (--work->timer < 0)
            {
                work->timer = 24;
                work->state = 30;
            }
            break;
        }

        case 20:
            if (work->displayProgress < 1.0f)
                break;
            if (!(work->flags & 8))
                work->timer = 60;
            work->state = 30;
            break;

        case 30:
            if (--work->timer <= 0)
            {
                spsndSFXOff(work->soundId);
                work->soundId = -1;
                if (work->progress < work->target)
                    entry->results = 2;
                else if (work->divisions < 1)
                    entry->results = 3;
                else if (entry->type == 15)
                {
                    f32 step = 100.0f / work->divisions;
                    if (work->progress <= step)
                        entry->results = 2;
                    else if (work->progress <= 2.0f * step)
                        entry->results = 3;
                    else if (work->progress <= 3.0f * step)
                        entry->results = 4;
                    else if (work->progress <= 4.0f * step)
                        entry->results = 5;
                    else if (work->progress <= 5.0f * step)
                        entry->results = 6;
                    else
                        entry->results = 7;
                }
                else
                {
                    f32 step = 100.0f / work->divisions;
                    if (work->progress <= step)
                        entry->results = 3;
                    else if (work->progress <= 2.0f * step)
                        entry->results = 4;
                    else if (work->progress <= 3.0f * step)
                        entry->results = 5;
                    else if (work->progress <= 4.0f * step)
                        entry->results = 6;
                    else
                        entry->results = 7;
                }
                work->state++;
            }
            break;

        case 31:
            break;
    }
}

void fn_8023E824(AcEntry * entry)
{
    ShakeWork * work = (ShakeWork *) entry->acDefEntry;
    // The result path stores -1 after stopping the loop. US0 compares the full unsigned ID.
    if ((u32) work->soundId != 0xffffffff)
        spsndSFXOff(work->soundId);
    __memFree(HEAP_MAP, work);
}

void fn_8023E86C(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    ShakeWork * work = (ShakeWork *) entry->acDefEntry;
    u32 flags = 0;
    f32 progress = work->progress / 100.0f;

    if (work->displayProgress <= progress)
    {
        work->displayProgress += 0.01f;
        if (work->displayProgress > progress)
            work->displayProgress = progress;
    }
    else
    {
        work->displayProgress -= 0.01f;
        if (work->displayProgress < progress)
            work->displayProgress = progress;
    }

    if ((work->flags & 4) && work->displayProgress >= 1.0f)
        flags |= 1;
    if (work->flags & 2)
        flags |= 2;

    switch (work->divisions)
    {
        case 0:
            fn_8003F81C(flags, 0, 0.0f, 0.0f, work->displayProgress,
                        100.0f, 0.0f, 0.0f, entry->colour.a, 1.0f);
            break;
        case 1:
            fn_8003F81C(flags, 1, 0.0f, 0.0f, work->displayProgress,
                        100.0f, 0.0f, 0.0f, entry->colour.a, 1.0f);
            break;
        case 2:
            fn_8003F81C(flags, 2, 0.0f, 0.0f, work->displayProgress,
                        50.0f, 100.0f, 0.0f, entry->colour.a, 1.0f);
            break;
        case 3:
            fn_8003F81C(flags, 3, 0.0f, 0.0f, work->displayProgress,
                        33.0f, 66.0f, 100.0f, entry->colour.a, 1.0f);
            break;
        case 4:
        default:
            fn_8003F81C(flags, 4, 0.0f, 0.0f, work->displayProgress,
                        25.0f, 50.0f, 75.0f, entry->colour.a, 1.0f);
            break;
    }

    for (s32 i = 0; i < 3; i++)
    {
        Mtx34 mtx, rotation, scale;
        f32 offset = 20.0f * sinf((gp->frameCounter + 2 * i) / 2.0f);
        GXColor colour = {255, 255, 255, 0};
        colour.a = (u8) (55 + i * 100);
        PSMTXTrans(mtx, 0.0f, 85.0f + offset, 0.0f);
        if (entry->type == 15)
        {
            PSMTXScale(scale, 0.9f, 0.9f, 0.9f);
            PSMTXRotRad(4.712389f, rotation, 'z');
            PSMTXConcat(rotation, scale, rotation);
            PSMTXConcat(mtx, rotation, mtx);
        }
        colour.a = (u8) (colour.a * entry->colour.a / 255);
        iconDispGxCol(mtx, 0x4010, ICON_BTN_WII_REMOTE, colour);
    }

    if (work->flags & 0x10)
    {
        Vec3 pos = {0};
        f32 x = 0.0f, y = 0.0f;
        f32 width = 176.0f;
        pos.x = x - width / 2.0f + width * work->target / 100.0f;
        pos.y = 25.0f + y;
        iconDispGxAlpha(1.0f, &pos, 0x10, 0x1c, entry->colour.a);
    }
}

BOOL fn_8023EC00(AcEntry * entry)
{
    WpadWork * pad = wpadGetWork();
    Vec3 acc = {0};
    KPADStatus * status = pad->statuses[0];
    for (s32 i = 0; i < pad->kpadReadRet[0]; i++, status++)
    {
        acc.x += status->acceleration.x;
        acc.y += status->acceleration.y;
        acc.z += status->acceleration.z;
        acc.x *= 0.5f;
        acc.y *= 0.5f;
        acc.z *= 0.5f;
    }
    switch (entry->type)
    {
        case 9:
        case 10:
        case 11:
        case 16:
            return true;
        case 12:
        case 13:
        case 14:
            if (fabsf(acc.x) > 1.0f || fabsf(acc.y) > 1.0f || fabsf(acc.z) > 1.0f)
                return true;
            break;
        case 15:
            if (fabsf(acc.z) > 1.0f)
                return true;
            break;
    }
    return false;
}

f32 fn_8023ED2C(AcEntry * entry)
{
    ShakeWork * work = (ShakeWork *) entry->acDefEntry;
    return work->progress;
}

}
