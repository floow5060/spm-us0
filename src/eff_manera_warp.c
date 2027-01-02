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
} ManeraWarpWork;
SIZE_ASSERT(ManeraWarpWork, 0x1c)

EffEntry * fn_8024DD50(s32 unused, f32 x, f32 y, f32 z);
void fn_8024DE58(EffEntry * entry);
void fn_8024DF08(s32 cameraId, void * param);
void fn_8024E010(s32 cameraId, void * param);

EffEntry * fn_8024DD50(s32 unused, f32 x, f32 y, f32 z)
{
    (void) unused;
    EffEntry * entry = fn_800615C4();
    entry->effName = "manera_warp";
    ManeraWarpWork * work =
        (ManeraWarpWork *) __memAlloc(HEAP_EFFECT, sizeof(ManeraWarpWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024DE58;
    entry->flags |= 2;
    work->animIds[0] = fn_8005FB4C("manera_warp", "A");
    work->animIds[1] = fn_8005FB4C("manera_warp", "B");
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    work->position = (Vec3) {x, y, z};
    return entry;
}

// NOT_DECOMPILED fn_8024DE58
// The position passed to dispCalcZ has no identified initializer in US0.

void fn_8024DF08(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ManeraWarpWork * work = (ManeraWarpWork *) entry->userWork;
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

void fn_8024E010(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ManeraWarpWork * work = (ManeraWarpWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
}

}
