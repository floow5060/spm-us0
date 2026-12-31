#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
s32 fn_80062FA0(EffTargetUnion * target, s32 partId, const char * groupName, Mtx34 mtx);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ s32 animId;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // set, but the effect only ends with a soft delete
/* 0x18 */ EffTargetUnion target;
} RoboShortBeamWork;
SIZE_ASSERT(RoboShortBeamWork, 0x34)

EffEntry * fn_80250550(f32 x, f32 y, f32 z);
void fn_80250628(EffEntry * entry, s32 evtId, const char * name);
void fn_80250634(EffEntry * entry);
void fn_80250718(s32 cameraId, void * param);

EffEntry * fn_80250550(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "robo_short_beam";
    RoboShortBeamWork * work =
        (RoboShortBeamWork *) __memAlloc(HEAP_EFFECT, sizeof(RoboShortBeamWork));
    entry->userWork = work;
    entry->mainFunc = fn_80250634;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("robo_short_beam", "A");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    return entry;
}

void fn_80250628(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((RoboShortBeamWork *) entry->userWork)->target, evtId, name);
}

void fn_80250634(EffEntry * entry)
{
    RoboShortBeamWork * work = (RoboShortBeamWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_80250718, entry);
}

void fn_80250718(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    RoboShortBeamWork * work = (RoboShortBeamWork *) entry->userWork;
    Mtx34 mtx, move, result;
    if (!fn_80062FA0(&work->target, 1, NULL, mtx))
    {
        // Without the part of the target, the beam is above its position
        PSMTXTrans(mtx, work->position.x, 50.0f + work->position.y, work->position.z);
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    }
    else
    {
        PSMTXTrans(move, 0.0f, 0.0f, 0.0f);
        PSMTXConcat(mtx, move, result);
        fn_8005F714(work->animId, result, (f32) (work->frame - 1));
    }
}


}
