#include <common.h>
#include <wii/gx.h>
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
void fn_8005F998(GXColor color);
void fn_8005FACC(bool enable);
void fn_8005FB24(s32 mode);

typedef struct
{
/* 0x00 */ s32 animIds[2];
/* 0x08 */ s32 duration; // in frames
/* 0x0C */ s32 frame; // zeroed by HEAP_EFFECT
/* 0x10 */ Vec3 position;
} SundaleSupportWork;
SIZE_ASSERT(SundaleSupportWork, 0x1c)

EffEntry * fn_8024E90C(f32 x, f32 y, f32 z);
void fn_8024EA14(EffEntry * entry);
void fn_8024EADC(s32 cameraId, void * param);
void fn_8024EBE4(s32 cameraId, void * param);

EffEntry * fn_8024E90C(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "sundale_support";
    SundaleSupportWork * work =
        (SundaleSupportWork *) __memAlloc(HEAP_EFFECT, sizeof(SundaleSupportWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024EA14;
    entry->flags |= 2;
    work->animIds[0] = fn_8005FB4C("sundale_support", "A");
    work->animIds[1] = fn_8005FB4C("sundale_support", "B");
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    work->position = (Vec3) {x, y, z};
    return entry;
}

void fn_8024EA14(EffEntry * entry)
{
    SundaleSupportWork * work = (SundaleSupportWork *) entry->userWork;
    Vec3 pos = work->position;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > work->duration)
    {
        effDelete(entry);
        return;
    }
    work->frame++;
    dispEntry(CAM_ID_3D, 11, dispCalcZ(&pos), fn_8024EADC, entry);
    dispEntry(CAM_ID_3D, 11, dispCalcZ(&pos) - 1.0f, fn_8024EBE4, entry);
}

void fn_8024EADC(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SundaleSupportWork * work = (SundaleSupportWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    // B is drawn in black
    fn_8005FACC(true);
    fn_8005F998((GXColor) {0, 0, 0, 255});
    fn_8005FB24(1);
    fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
    fn_8005F998((GXColor) {255, 255, 255, 255});
    fn_8005FACC(false);
}

void fn_8024EBE4(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    SundaleSupportWork * work = (SundaleSupportWork *) entry->userWork;
    Mtx34 mtx, rotation, result;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    // The animation is drawn four times, a quarter turn apart
    for (s32 i = 0; i < 4; i++)
    {
        PSMTXRotRad(DEG_TO_RAD((f32) (i * 90)), rotation, 'z');
        PSMTXConcat(mtx, rotation, result);
        fn_8005F714(work->animIds[0], result, (f32) (work->frame - 1));
    }
}

}
