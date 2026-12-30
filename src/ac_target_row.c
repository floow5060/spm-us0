/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Reconstructed from US0 action-command callbacks and the existing acdrv interfaces.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/eff/eff_spm_hit.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <msl/string.h>
#include <wii/mtx.h>
#include <wii/wpad.h>

extern "C" {

typedef struct
{
    s32 state;
    s32 timer;
    f32 x;
    f32 y;
    u8 alpha;
    u8 padding[3];
    f32 angle;
    f32 scale;
} RowTarget;
SIZE_ASSERT(RowTarget, 0x1c)

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 timer;
/* 0x08 */ f32 score;
/* 0x0C */ s32 spawnTimer;
/* 0x10 */ f32 displayProgress;
/* 0x14 */ s32 pointerState;
/* 0x18 */ u8 pointing;
/* 0x19 */ u8 padding[3];
/* 0x1C */ f32 x;
/* 0x20 */ f32 y;
/* 0x24 */ f32 scale;
/* 0x28 */ RowTarget targets[5];
/* 0xB4 */ s32 soundId;
/* 0xB8 */ s32 rumbleTimer;
/* 0xBC */ s32 flashTimer;
} TargetRowWork;
SIZE_ASSERT(TargetRowWork, 0xc0)

EffEntry * fn_800BDEE0(s32 type, f32 x, f32 y, f32 z);
void fn_800235BC(AcEntry * entry);
void fn_800236C0(AcEntry * entry);
void fn_800238B8(AcEntry * entry);
void fn_80023C14(AcEntry * entry);
void fn_800240E4(s32 cameraId, void * param);
void fn_8002402C(AcEntry * entry);
void fn_8002403C(s32 cameraId, void * param);

void fn_800235BC(AcEntry * entry)
{
    entry->results = 0;
    entry->flags |= AC_FLAG_POINTER;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(TargetRowWork));
    TargetRowWork * work = (TargetRowWork *) entry->acDefEntry;
    memset(work, 0, sizeof(TargetRowWork));
    work->state = 0;
    work->timer = 600;
    work->spawnTimer = 10;
    f32 x = -220.0f;
    f32 y = 60.0f;
    for (s32 i = 0; i < 5; i++)
    {
        RowTarget * target = &work->targets[i];
        target->state = 0;
        target->x = x;
        target->y = y;
        target->scale = 1.0f;
        x += 110.0f;
    }
    work->pointerState = 0;
    work->x = work->targets[0].x;
    work->y = work->targets[0].y;
    work->scale = 1.0f;
    work->pointing = 0;
}

void fn_800236C0(AcEntry * entry)
{
    TargetRowWork * work = (TargetRowWork *) entry->acDefEntry;
    if (work->flashTimer > 0)
        work->flashTimer--;
    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            work->soundId = spsndSFXOn("SFX_I_AC_GAGE_UP_LP1");
            break;
        case 10:
            spsndSFX_pit(work->soundId, (s16) (4096.0f * work->score / 16.0f));
            fn_800238B8(entry);
            fn_80023C14(entry);
            if (work->rumbleTimer > 0 && --work->rumbleTimer <= 0)
                wpadRumbleOff(0);
            if (--work->timer < 0)
                work->state = 20;
            break;
        case 20:
            spsndSFXOff(work->soundId);
            if (wpadGetRumbleStatus(0))
                wpadRumbleOff(0);
            if (work->score < 16.0f)
            {
                f32 value = work->score / 16.0f;
                if (value < 0.2f)
                    entry->results = 3;
                else if (value < 0.4f)
                    entry->results = 4;
                else if (value < 0.6f)
                    entry->results = 5;
                else if (value < 0.8f)
                    entry->results = 6;
                else
                    entry->results = 7;
            }
            else
                entry->results = 7;
            work->state++;
            break;
        case 21:
            break;
    }
    if (work->state < 20)
        dispEntry(CAM_ID_2D, 10, 0.0f, fn_800240E4, entry);
}

void fn_800238B8(AcEntry * entry)
{
    TargetRowWork * work = (TargetRowWork *) entry->acDefEntry;
    WpadWork * pad = wpadGetWork();

    switch (work->pointerState)
    {
        case 0:
            if (work->state == 10)
                work->pointerState = 10;
            break;

        case 10:
            if (pad->statuses[0][0].dpdStatus > 1 && (wpadGetButtonsPressed(0) & WPAD_BTN_A))
            {
                RowTarget * target;
                s32 hit = 0;
                f32 left = work->x - 20.0f;
                f32 right = work->x + 20.0f;
                f32 top = work->y + 20.0f;
                f32 bottom = work->y - 20.0f;
                for (s32 i = 0; i < 5; i++)
                {
                    target = &work->targets[i];
                    f32 x1 = target->x - 15.0f;
                    f32 x2 = target->x + 15.0f;
                    f32 y1 = target->y + 15.0f;
                    f32 y2 = target->y - 15.0f;
                    s32 overlap = 0;
                    // US0 tests both sets of edges, preserving the inclusive corner checks.
                    if (((x1 <= left && left <= x2) || (x1 <= right && right <= x2)) &&
                        ((y2 <= top && top <= y1) || (y2 <= bottom && bottom <= y1)))
                        overlap = 1;
                    if (((left <= x1 && x1 <= right) || (left <= x2 && x2 <= right)) &&
                        ((bottom <= y1 && y1 <= top) || (bottom <= y2 && y2 <= top)))
                        overlap = 1;
                    if (overlap && target->state >= 10 && target->state < 40 && target->alpha >= 64)
                    {
                        hit = 1;
                        break;
                    }
                }
                if (hit)
                {
                    EffEntry * effect = effSpmHitEntry(target->x, target->y, 0.0f, 0, 0);
                    fn_80094438(effect, CAM_ID_2D);
                    work->score += 16.0f / 12;
                    if (work->score > 16.0f)
                        work->score = 16.0f;
                    target->state = 40;
                    spsndSFXOn("SFX_I_AC_BUTTON_OK1");
                    work->flashTimer = 4;
                    work->rumbleTimer = 5;
                    wpadRumbleOn(0);
                }
                else if (work->score < 16.0f)
                {
                    work->score -= 16.0f / 24;
                    if (work->score < 0.0f)
                        work->score = 0.0f;
                    spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                    fn_800BDEE0(2, work->x, work->y, 0.0f);
                }
            }

            work->pointing = 0;
            if (pad->statuses[0][0].extensionType <= KPAD_EXTENSION_FS &&
                pad->statuses[0][0].dpdStatus > 1)
            {
                CamEntry * camera = camGetPtr(CAM_ID_2D);
                f32 aspect = camera->aspect;
                f32 width = gp->framebufferHeight * aspect;
                work->x = pad->statuses[0][0].pointingPos.x * width / 2.0f;
                work->y = pad->statuses[0][0].pointingPos.y * -gp->framebufferHeight / 2.0f;
                work->pointing = 1;
            }
            break;
    }
}

void fn_80023C14(AcEntry * entry)
{
    s32 count, max, start, i;
    TargetRowWork * work = (TargetRowWork *) entry->acDefEntry;
    if (--work->spawnTimer < 0)
    {
        if (work->score < 16.0f)
            max = 3;
        else
            max = 0;
        count = 0;
        for (i = 0; i < 5; i++)
        {
            if (work->targets[i].state >= 10)
                count++;
        }
        if (max > count)
        {
            start = irand(4);
            for (i = 0; i < 5; i++)
            {
                RowTarget * target = &work->targets[(start + i) % 5];
                if (target->state == 0)
                {
                    target->state = 10;
                    break;
                }
            }
        }
        work->spawnTimer = irand(5) + 10;
    }

    RowTarget * target = work->targets;
    for (i = 0; i < 5; i++, target++)
    {
        switch (target->state)
        {
            case 0:
                break;

            case 10:
                target->timer = 0;
                target->angle = 0.0f;
                target->state++;
                // fall through
            case 11:
                target->timer++;
                target->angle = intplGetValue(4, 180.0f, 1080.0f, target->timer, 30);
                target->alpha = (u8) intplGetValue(0, 0.0f, 255.0f, target->timer, 30);
                if (target->timer >= 30)
                {
                    target->alpha = 255;
                    target->angle = 0.0f;
                    target->state = 20;
                }
                break;

            case 20:
            {
                f32 progress = work->score / 16.0f;
                if (progress < 0.5f)
                    target->timer = 90;
                else if (progress < 0.8f)
                    target->timer = 60;
                else
                    target->timer = 45;
                target->state++;
            }
                // fall through
            case 21:
                if (--target->timer < 0)
                    target->state = 30;
                break;

            case 30:
                target->timer = 0;
                target->state++;
                // fall through
            case 31:
                target->timer++;
                target->angle = intplGetValue(1, 0.0f, 900.0f, target->timer, 30);
                target->alpha = (u8) intplGetValue(0, 255.0f, 0.0f, target->timer, 30);
                if (target->timer >= 30)
                {
                    target->alpha = 0;
                    target->angle = 0.0f;
                    target->state = 40;
                }
                break;

            case 40:
                target->alpha = 0;
                target->angle = 0.0f;
                target->timer = 30;
                target->state++;
                // fall through
            case 41:
                if (--target->timer < 0)
                    target->state = 0;
                break;
        }
    }
}

void fn_8002402C(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void fn_8002403C(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    TargetRowWork * work = (TargetRowWork *) entry->acDefEntry;
    u32 flags = 0;
    f32 progress = work->score / 16.0f;
    if (work->displayProgress < progress)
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
    if (work->displayProgress >= 1.0f)
        flags |= 1;
    if (work->flashTimer > 0)
        flags |= 4;
    fn_8003F81C(flags, 4, 0.0f, -40.0f, work->displayProgress, 25.0f, 50.0f, 75.0f,
                entry->colour.a, 1.0f);
}

// NOT_DECOMPILED fn_800240E4

}
