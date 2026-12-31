/* This file is not linked into the final DOL. */

#include <common.h>
#include <wii/mtx.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ f32 scale;
/* 0x10 */ s32 poseId;
/* 0x14 */ u8 state;
/* 0x15 */ u8 flip;
/* 0x16 */ s16 angleY;
/* 0x18 */ s16 angleZ;
} CounterWork;
SIZE_ASSERT(CounterWork, 0x1c)

EffEntry * fn_800D0094(f32 x, f32 y, f32 z, f32 scale);
void fn_800D014C(EffEntry * entry);
void fn_800D052C(s32 cameraId, void * param);

EffEntry * fn_800D0094(f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "Counter";
    entry->count = 1;
    CounterWork * work =
        (CounterWork *) __memAlloc(HEAP_EFFECT, entry->count * sizeof(CounterWork));
    entry->userWork = work;
    entry->mainFunc = fn_800D014C;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->poseId = -1;
    work->state = 0;
    work->angleY = 0;
    work->angleZ = 0;
    work->flip = 0;
    return entry;
}

static inline void setCounterAngles(EffEntry * entry)
{
    CounterWork * work = (CounterWork *) entry->userWork;
    work->flip = 0;
    EffTargetUnion target;
    fn_80063080(&target);
    fn_80063094(&target);
    f32 x, y, z, scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&target, 0, &x, &y, &z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.5f);
    work->angleY = (s16) angleY;
    work->angleZ = (s16) angleZ;
    if ((work->angleZ == -90.0f || work->angleZ == 180) && !camCheck3d(CAM_ID_3D))
        work->flip ^= 1;
}

void fn_800D014C(EffEntry * entry)
{
    CounterWork * work = (CounterWork *) entry->userWork;
    Vec3 pos;
    pos = work->position;
    setCounterAngles(entry);

    MarioWork * mp = marioGetPtr();
    f32 heights[] = {3.0f, 5.0f, 10.0f, 4.0f};
    f32 distances[] = {5.0f, 5.0f, 5.0f, 5.0f};
    f32 height = heights[mp->character];
    f32 distance = distances[mp->character];
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        height = 0.4f * height;
        distance = 0.4f * height;
    }
    Vec3 offset;
    PSVECScale(&mp->gravUnitUp, &offset, marioGetHeight() / 2.0f + height);
    PSVECAdd(&mp->position, &offset, &pos);
    f32 sine, cosine;
    sincosf(mp->unknown_0x170, &sine, &cosine);
    PSVECScale(&mp->gravUnitRight, &offset, -sine * distance);
    PSVECAdd(&pos, &offset, &pos);
    PSVECScale(&mp->gravUnitForward, &offset, -cosine * distance);
    PSVECAdd(&pos, &offset, &pos);
    work->position = pos;

    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        if (work->poseId != -1)
            animPoseRelease(work->poseId);
        effDelete(entry);
        return;
    }
    switch (work->state)
    {
        case 0:
            if (animGroupBaseAsync("EFF_counter", 0, NULL))
            {
                work->poseId = animPoseEntry("EFF_counter", 0);
                animPoseSetMaterialFlagOn(work->poseId, 0x60000000);
                animPoseSetAnim(work->poseId, "M_1", true);
                work->state++;
            }
            break;
        case 1:
            if (animPoseGetLoopTimes(work->poseId) < 1.0f)
                break;
            animPoseSetAnim(work->poseId, "M_2", true);
            work->state++;
            break;
        case 2:
            if (animPoseGetLoopTimes(work->poseId) < 1.0f)
                break;
            animPoseSetAnim(work->poseId, "M_3", true);
            work->state++;
            // fall through
        case 3:
            if (animPoseGetLoopTimes(work->poseId) < 1.0f)
                break;
            if (work->poseId != -1)
                animPoseRelease(work->poseId);
            effDelete(entry);
            return;
    }
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_800D052C, entry);
}

void fn_800D052C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    CounterWork * work = (CounterWork *) entry->userWork;
    if (work->poseId == -1)
        return;

    Mtx34 mtx, scale, rotation;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), rotation, 'z');
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), rotation, 'y');
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXConcat(mtx, scale, mtx);
    animPoseMain(work->poseId);
    animPoseDrawMtx(work->poseId, mtx, 1, 0.0f, 2.5f);
    animPoseDrawMtx(work->poseId, mtx, 2, 0.0f, 2.5f);
    animPoseDrawMtx(work->poseId, mtx, 3, 0.0f, 2.5f);
}

}
