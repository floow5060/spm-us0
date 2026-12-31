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
void fn_8005F9C0(GXColor color);
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);

typedef struct
{
/* 0x00 */ s32 type; // set, but not used by the other functions
/* 0x04 */ Vec3 position; // of the target, from the first update on
/* 0x10 */ f32 angleZ; // of the target, in degrees
/* 0x14 */ f32 scale; // average of the target's x and y scale
/* 0x18 */ s32 frame;
/* 0x1C */ s32 duration; // set, but the effect only ends after fading out
/* 0x20 */ s32 animId;
/* 0x24 */ EffTargetUnion target;
/* 0x40 */ f32 opacity; // 0 to 1
/* 0x44 */ bool fading;
/* 0x48 */ s32 blinkFrames; // left, hidden and visible for 4 frames each
} RoboPcbarrierWork;
SIZE_ASSERT(RoboPcbarrierWork, 0x4c)

EffEntry * fn_8024FBCC(s32 type);
void fn_8024FCB4(EffEntry * entry);
void fn_8024FE3C(s32 cameraId, void * param);
void fn_8024FFF4(EffEntry * entry, s32 count);

EffEntry * fn_8024FBCC(s32 type)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "robo_pcbarrier";
    RoboPcbarrierWork * work =
        (RoboPcbarrierWork *) __memAlloc(HEAP_EFFECT, sizeof(RoboPcbarrierWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024FCB4;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("robo_PC-barrier", "A");
    work->frame = 0;
    work->position.x = 0.0f;
    work->position.y = 0.0f;
    work->position.z = 0.0f;
    work->scale = 1.0f;
    work->angleZ = 0.0f;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->opacity = 0.0f;
    work->fading = false;
    work->blinkFrames = 0;
    fn_80063080(&work->target);
    fn_80063094(&((RoboPcbarrierWork *) entry->userWork)->target);
    return entry;
}

void fn_8024FCB4(EffEntry * entry)
{
    RoboPcbarrierWork * work = (RoboPcbarrierWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->fading = true;
    }
    if (work->fading)
    {
        work->opacity -= 1.0f / 30.0f;
        if (work->opacity < 0.0f)
        {
            effDelete(entry);
            return;
        }
    }
    else if (work->opacity < 1.0f)
    {
        work->opacity += 1.0f / 30.0f;
        if (work->opacity > 1.0f)
            work->opacity = 1.0f;
    }
    f32 scaleX, scaleY, angleY;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &work->angleZ, 0.0f, 0.5f);
    work->scale = 0.5f * (scaleX + scaleY);
    work->frame++;
    if (work->blinkFrames > 0)
    {
        work->blinkFrames--;
        if (work->blinkFrames % 8 < 4)
            return;
    }
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8024FE3C, entry);
}

void fn_8024FE3C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    RoboPcbarrierWork * work = (RoboPcbarrierWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, -5.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F998((GXColor) {255, 255, 255, (u8) (255.0f * work->opacity)});
    fn_8005F9C0((GXColor) {255, 255, 255, (u8) (255.0f * work->opacity)});
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005F998((GXColor) {255, 255, 255, 255});
    fn_8005F9C0((GXColor) {255, 255, 255, 255});
}

void fn_8024FFF4(EffEntry * entry, s32 count)
{
    RoboPcbarrierWork * work = (RoboPcbarrierWork *) entry->userWork;
    if (count <= 0)
        work->blinkFrames = 0;
    else
        work->blinkFrames = (count - 1) * 8 + 4;
}

}
