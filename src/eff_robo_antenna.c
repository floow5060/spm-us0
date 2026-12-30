#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ s32 unknown_0x0; // always 1 here
/* 0x04 */ Vec3 position;
/* 0x10 */ s32 animId;
/* 0x14 */ s32 frame;
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ s32 count; // of the beams on each side, 0 to 4
/* 0x20 */ bool enabled[8]; // two sides with 4 beams each
/* 0x28 */ EffTargetUnion target;
} RoboAntennaWork;
SIZE_ASSERT(RoboAntennaWork, 0x44)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);

void fn_800A765C(s32 cameraId, void * param);
EffEntry * fn_800A73E8(f32 x, f32 y, f32 z);
void fn_800A74F0(EffEntry * entry, s32 evtId, const char * name);
void fn_800A74FC(EffEntry * entry, s32 count);
void fn_800A7524(EffEntry * entry);
void fn_800A7540(EffEntry * entry);
void fn_800A755C(EffEntry * entry);

EffEntry * fn_800A73E8(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "robo_antenna";
    RoboAntennaWork * work = (RoboAntennaWork *) __memAlloc(HEAP_EFFECT, sizeof(RoboAntennaWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A755C;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->unknown_0x0 = 1;
    work->count = 4;
    work->animId = fn_8005FB4C("robo_beem", "C");
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    for (s32 i = 0; i < 8; i++)
        work->enabled[i] = true;
    fn_80063080(&work->target);
    return entry;
}

void fn_800A74F0(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((RoboAntennaWork *) entry->userWork)->target, evtId, name);
}

void fn_800A74FC(EffEntry * entry, s32 count)
{
    RoboAntennaWork * work = (RoboAntennaWork *) entry->userWork;
    if (count < 0)
        count = 0;
    else if (count > 4)
        count = 4;
    work->count = count;
}

void fn_800A7524(EffEntry * entry)
{
    RoboAntennaWork * work = (RoboAntennaWork *) entry->userWork;
    work->enabled[0] = false;
    work->enabled[1] = false;
    work->enabled[2] = false;
    work->enabled[3] = false;
}

void fn_800A7540(EffEntry * entry)
{
    RoboAntennaWork * work = (RoboAntennaWork *) entry->userWork;
    work->enabled[4] = false;
    work->enabled[5] = false;
    work->enabled[6] = false;
    work->enabled[7] = false;
}

void fn_800A755C(EffEntry * entry)
{
    RoboAntennaWork * work = (RoboAntennaWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    // Only the position is used here
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    if (work->frame > work->duration)
        work->frame = 0;
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A765C, entry);
}

// NOT_DECOMPILED fn_800A765C

}
