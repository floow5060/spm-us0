#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ s32 animId;
/* 0x04 */ s32 duration; // in frames
/* 0x08 */ s32 frame; // zeroed by HEAP_EFFECT
/* 0x0C */ Vec3 position;
} ManeraTransformWork;
SIZE_ASSERT(ManeraTransformWork, 0x18)

EffEntry * fn_8024E0B0(s32 unused, f32 x, f32 y, f32 z);
void fn_8024E1A0(EffEntry * entry);
void fn_8024E228(s32 cameraId, void * param);

EffEntry * fn_8024E0B0(s32 unused, f32 x, f32 y, f32 z)
{
    (void) unused;
    EffEntry * entry = fn_800615C4();
    entry->effName = "manera_transform";
    ManeraTransformWork * work =
        (ManeraTransformWork *) __memAlloc(HEAP_EFFECT, sizeof(ManeraTransformWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024E1A0;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("manera_transform", "A");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->position = (Vec3) {x, y, z};
    return entry;
}

// NOT_DECOMPILED fn_8024E1A0
// The position passed to dispCalcZ has no identified initializer in US0.

void fn_8024E228(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ManeraTransformWork * work = (ManeraTransformWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
