/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    US0 action-command slot 18. The original source filename is unknown.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/eff/eff_spm_hit.h>
#include <spm/icondrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/spmario.h>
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
    // The trail swap copies members only. Alignment gaps after the byte fields are implicit.
/* 0x00 */ u8 active;
/* 0x04 */ s32 age;
/* 0x08 */ f32 x;
/* 0x0C */ f32 y;
/* 0x10 */ f32 angle;
/* 0x14 */ f32 scale;
/* 0x18 */ u8 flipped;
} ShellTrail;
SIZE_ASSERT(ShellTrail, 0x1c)

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 counter;
/* 0x08 */ s32 inputTimer;
/* 0x0C */ u8 success;
/* 0x0D */ u8 padding[3];
/* 0x10 */ f32 pointerX;
/* 0x14 */ f32 pointerY;
/* 0x18 */ u8 pointing;
/* 0x19 */ u8 padding2[3];
/* 0x1C */ s32 poseId;
/* 0x20 */ f32 x;
/* 0x24 */ f32 y;
/* 0x28 */ f32 speedX;
/* 0x2C */ f32 speedY;
/* 0x30 */ f32 scale;
/* 0x34 */ f32 angle;
/* 0x38 */ u8 alpha;
/* 0x39 */ u8 flipped;
/* 0x3A */ u8 trailEnabled;
/* 0x3B */ u8 padding3;
/* 0x3C */ s32 trailTimer;
/* 0x40 */ ShellTrail trail[3];
} ShellWork;
SIZE_ASSERT(ShellWork, 0x94)

EffEntry * fn_800BDEE0(s32 type, f32 x, f32 y, f32 z);
void fn_80249FB0(AcEntry * entry);
void fn_8024A040(AcEntry * entry);
void fn_8024AE40(s32 cameraId, void * param);
void fn_8024A9D8(AcEntry * entry);
void fn_8024AA24(s32 cameraId, void * param);
void fn_8024AB24(s32 cameraId, void * param);
void fn_8024ACB8(ShellWork * work);

void fn_80249FB0(AcEntry * entry)
{
    entry->results = 0;
    entry->flags |= AC_FLAG_POINTER;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(ShellWork));
    ShellWork * work = (ShellWork *) entry->acDefEntry;
    memset(work, 0, sizeof(ShellWork));
    work->state = 0;
    work->poseId = -1;
    work->scale = 1.0f;
    work->alpha = 0;
    work->speedX = 15.0f;
    work->y = 0.0f;
    work->success = 0;
}

static inline void updatePointer(ShellWork * work, WpadWork * pad)
{
    if (pad->statuses[0][0].dpdStatus >= 2)
    {
        work->pointing = 1;
        f32 width = gp->framebufferHeight * camGetPtr(CAM_ID_2D)->aspect;
        work->pointerX = pad->statuses[0][0].pointingPos.x * width / 2.0f;
        work->pointerY = pad->statuses[0][0].pointingPos.y * -gp->framebufferHeight / 2.0f;
    }
}

void fn_8024A040(AcEntry * entry)
{
    ShellWork * work = (ShellWork *) entry->acDefEntry;
    WpadWork * pad = wpadGetWork();
    work->pointing = 0;

    switch (work->state)
    {
        case 0:
            updatePointer(work, pad);
            if (!animGroupBaseAsync("e_koura", 0, NULL))
                break;
            work->poseId = animPoseEntry("e_koura", 0);
            animPoseSetMaterialFlagOn(work->poseId, 0x60000000);
            animPoseSetAnim(work->poseId, "Z_1", true);
            entry->results = 1;
            work->state = 10;
            break;

        case 10:
            updatePointer(work, pad);
            if (work->alpha > 247)
                work->alpha = 255;
            else
                work->alpha += 8;
            if (work->alpha == 255)
                work->state++;
            break;

        case 11:
            updatePointer(work, pad);
            if (++work->counter > 30)
            {
                work->counter = 0;
                work->state = 20;
                for (s32 i = 0; i < 3; i++)
                {
                    ShellTrail * trail = &work->trail[i];
                    trail->x = work->x;
                    trail->y = work->y;
                    trail->angle = work->angle;
                    trail->scale = work->scale;
                    trail->flipped = work->flipped;
                }
                work->trailTimer = 0;
                work->trailEnabled = 1;
            }
            break;

        case 20:
            // During movement the shared counter records wall hits.
            if (work->counter > 10)
            {
                work->angle = 0.0f;
                work->state = 50;
                spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                break;
            }

            work->x += work->speedX;
            if (work->speedX > 0.0f)
            {
                f32 edge = 20.0f + work->x;
                f32 wall = gp->framebufferHeight * camGetPtr(CAM_ID_2D)->aspect / 2.0f;
                if (edge >= wall)
                {
                    work->x = wall - (edge - wall) - 20.0f;
                    work->speedX *= -1.0f;
                    work->counter++;
                    spsndSFXOn("SFX_E_HIT_WALL1");
                }
            }
            else
            {
                f32 edge = work->x - 20.0f;
                f32 wall = -(gp->framebufferHeight * camGetPtr(CAM_ID_2D)->aspect) / 2.0f;
                if (edge <= wall)
                {
                    work->x = 20.0f + (wall - (edge - wall));
                    work->speedX *= -1.0f;
                    work->counter++;
                    spsndSFXOn("SFX_E_HIT_WALL1");
                }
            }
            work->angle += 36.0f;
            updatePointer(work, pad);
            if (work->inputTimer < 10)
            {
                work->inputTimer++;
                break;
            }
            if (wpadGetButtonsPressed(0) & WPAD_BTN_A)
            {
                f32 left = work->pointerX - 25.0f;
                f32 right = 25.0f + work->pointerX;
                f32 top = 25.0f + work->pointerY;
                f32 bottom = work->pointerY - 25.0f;
                f32 x1 = work->x - 20.0f;
                f32 x2 = 20.0f + work->x;
                f32 y1 = 40.0f;
                f32 y2 = 0.0f;
                // Test both rectangles, including points exactly on an edge.
                s32 overlap = 0;
                if (((x1 <= left && left <= x2) || (x1 <= right && right <= x2)) &&
                    ((y2 <= top && top <= y1) || (y2 <= bottom && bottom <= y1)))
                    overlap = 1;
                if (((left <= x1 && x1 <= right) || (left <= x2 && x2 <= right)) &&
                    ((bottom <= y1 && y1 <= top) || (bottom <= y2 && y2 <= top)))
                    overlap = 1;
                if (overlap)
                {
                    EffEntry * effect = effSpmHitEntry(work->pointerX, work->pointerY, 0.0f, 0, 0);
                    fn_80094438(effect, CAM_ID_2D);
                    work->success = 1;
                    work->state = 30;
                    work->trailEnabled = 0;
                    spsndSFXOn("SFX_I_AC_BUTTON_OK1");
                }
                else
                {
                    fn_800BDEE0(2, work->pointerX, work->pointerY, 0.0f);
                    work->state = 50;
                    spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                }
                work->angle = 0.0f;
            }
            break;

        case 30:
            spsndSFXOn_3D("SFX_I_OBAKE_BIG1", &marioGetPtr()->position);
            work->counter = 0;
            work->state++;
            // fall through
        case 31:
        {
            f32 start = 1.0f;
            f32 end = 4.0f;
            work->counter++;
            s32 step = work->counter / 10;
            s32 frame = work->counter % 10;
            if (frame == 4)
                work->scale = start + (step + 1) * (end - start) / 3.0f;
            else if (frame == 9)
                work->scale = start + step * (end - start) / 3.0f;
            else if (frame == 0 && step >= 4)
            {
                work->scale = end;
                work->counter = 0;
                work->state++;
            }
            break;
        }

        case 32:
            if (++work->counter > 30)
                work->state = 40;
            break;

        case 40:
            if (work->alpha < 8)
                work->alpha = 0;
            else
                work->alpha -= 8;
            if (work->alpha == 0)
                work->state = 60;
            break;

        case 50:
            work->pointing = 1;
            work->speedY = 10.0f;
            work->flipped = 1;
            work->state++;
            break;

        case 51:
            work->pointing = 1;
            work->speedY -= 1.0f;
            work->x += work->speedX;
            work->y += work->speedY;
            if (work->y < -260.0f)
                work->state = 60;
            break;

        case 60:
            entry->results = work->success + 2;
            work->state++;
            break;
        case 61:
        case 62:
            break;
    }
    fn_8024ACB8(work);
    if (work->alpha == 255)
        dispEntry(CAM_ID_2D, 4, 601.0f, fn_8024AB24, entry);
    else
        dispEntry(CAM_ID_2D, 10, 601.0f, fn_8024AB24, entry);
    dispEntry(CAM_ID_2D, 10, 601.0f, fn_8024AE40, entry);
}

void fn_8024A9D8(AcEntry * entry)
{
    ShellWork * work = (ShellWork *) entry->acDefEntry;
    if (work->poseId >= 0)
    {
        animPoseRelease(work->poseId);
        work->poseId = -1;
    }
    __memFree(HEAP_MAP, work);
}

void fn_8024AA24(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    ShellWork * work = (ShellWork *) entry->acDefEntry;
    Vec3 pos;
    f32 offsets[] = {-20.0f, 20.0f, -20.0f, 20.0f};
    u16 flags[] = {0, 4, 8, 12};

    if (work->pointing)
    {
        for (s32 i = 0; i < 4; i++)
        {
            pos.x = work->pointerX + offsets[i];
            pos.y = work->pointerY;
            pos.z = 0.0f;
            iconDispGxAlpha(1.0f, &pos, 0x10UL | flags[i], 0x20, 255);
        }
    }
}

void fn_8024AB24(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    ShellWork * work = (ShellWork *) entry->acDefEntry;
    Mtx34 mtx, rotation, translation;
    if (work->poseId < 0 || work->alpha == 0)
        return;

    f32 scale = 5.0f * work->scale;
    PSMTXScale(mtx, scale, scale, scale);
    PSMTXRotRad(DEG_TO_RAD(reviseAngle(work->angle)), rotation, 'y');
    PSMTXConcat(rotation, mtx, mtx);
    if (work->flipped)
    {
        PSMTXRotRad(3.1415927f, rotation, 'z');
        PSMTXConcat(rotation, mtx, mtx);
        PSMTXTrans(translation, work->x, 40.0f + work->y, 0.0f);
        PSMTXConcat(translation, mtx, mtx);
    }
    else
    {
        PSMTXTrans(translation, work->x, work->y, 0.0f);
        PSMTXConcat(translation, mtx, mtx);
    }

    animPoseSetMaterialFlagOn(work->poseId, 0x2000);
    animPoseSetMaterialEvtColor(work->poseId, (GXColor) {255, 255, 255, work->alpha});
    animPoseDrawMtx(work->poseId, mtx, 1, 0.0f, 1.0f);
    animPoseDrawMtx(work->poseId, mtx, 2, 0.0f, 1.0f);
    animPoseDrawMtx(work->poseId, mtx, 3, 0.0f, 1.0f);
}

void fn_8024ACB8(ShellWork * work)
{
    s32 interval = (s32) (0.1f * gp->fps);
    s32 duration = (s32) (0.2f * gp->fps);

    if (++work->trailTimer >= interval)
    {
        if (work->trailEnabled)
        {
            s32 i;
            for (i = 0; i < 3; i++)
            {
                if (!work->trail[i].active)
                    break;
            }
            if (i >= 3)
            {
                // US0 writes the interval even though it resets the timer below.
                work->trailTimer = interval;
            }
            else
            {
                ShellTrail * trail = &work->trail[i];
                trail->age = 0;
                trail->x = work->x;
                trail->y = work->y;
                trail->angle = work->angle;
                trail->scale = work->scale;
                trail->flipped = work->flipped;
                trail->active = 1;
            }
        }
        work->trailTimer = 0;
    }

    for (s32 i = 0; i < 3; i++)
    {
        ShellTrail * trail = &work->trail[i];
        if (trail->active && ++trail->age >= duration)
            trail->active = 0;
    }
}

void fn_8024AE40(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    ShellWork * work = (ShellWork *) entry->acDefEntry;
    Mtx34 mtx, rotation, translation;
    s32 duration = (s32) (0.2f * gp->fps);
    if (work->poseId < 0)
        return;

    s32 i, j;
    // US0 sorts the entries in place but draws through an unchanged index array.
    s32 order[3];
    for (i = 0; i < 3; i++)
        order[i] = i;
    for (i = 0; i < 2; i++)
    {
        for (j = i + 1; j < 3; j++)
        {
            if (work->trail[i].age < work->trail[j].age)
            {
                ShellTrail temp = work->trail[j];
                work->trail[j] = work->trail[i];
                work->trail[i] = temp;
            }
        }
    }

    for (i = 0; i < 3; i++)
    {
        s32 index = order[i];
        if (!work->trail[index].active)
            continue;
        f32 scale = 5.0f * work->trail[i].scale;
        PSMTXScale(mtx, scale, scale, scale);
        PSMTXRotRad(DEG_TO_RAD(reviseAngle(work->trail[index].angle)), rotation, 'y');
        PSMTXConcat(rotation, mtx, mtx);
        if (work->trail[index].flipped)
        {
            PSMTXRotRad(3.1415927f, rotation, 'z');
            PSMTXConcat(rotation, mtx, mtx);
            PSMTXTrans(translation, work->trail[index].x, 40.0f + work->trail[index].y, 0.0f);
            PSMTXConcat(translation, mtx, mtx);
        }
        else
        {
            PSMTXTrans(translation, work->trail[index].x, work->trail[index].y, 0.0f);
            PSMTXConcat(translation, mtx, mtx);
        }

        u8 alpha = (u8) (128.0f - 128.0f * work->trail[index].age / duration);
        animPoseSetMaterialFlagOn(work->poseId, 0x2000);
        animPoseSetMaterialEvtColor(work->poseId, (GXColor) {255, 255, 255, alpha});
        animPoseDrawMtx(work->poseId, mtx, 1, 0.0f, 1.0f);
        animPoseDrawMtx(work->poseId, mtx, 2, 0.0f, 1.0f);
        animPoseDrawMtx(work->poseId, mtx, 3, 0.0f, 1.0f);
    }
}

}
