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
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ Vec3 velocity;
/* 0x1C */ f32 maxSpeed; // on each axis, 1.3 to 2
/* 0x20 */ s32 frame;
/* 0x24 */ s32 animId;
/* 0x28 */ EffTargetUnion target;
/* 0x44 */ f32 targetAlpha; // 0 to 1
/* 0x48 */ f32 alpha; // approaches targetAlpha
} EventFlyWork;
SIZE_ASSERT(EventFlyWork, 0x4c)

void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_8005F998(GXColor color);
void fn_800A9420(EffEntry * entry);
EffEntry * fn_800A9288(s32 type, f32 x, f32 y, f32 z);
void fn_800A93B4(EffEntry * entry, s32 evtId, const char * name);
void fn_800A93C0(EffEntry * entry, u32 alpha);
void fn_800A9710(s32 cameraId, void * param);

EffEntry * fn_800A9288(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_fly";
    EventFlyWork * work = (EventFlyWork *) __memAlloc(HEAP_EFFECT, sizeof(EventFlyWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A9420;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->velocity.x = 0.0f;
    work->velocity.y = 0.0f;
    work->velocity.z = 0.0f;
    work->maxSpeed = 2.0f - frand(0.7f);
    work->type = type;
    work->frame = 0;
    work->animId = fn_8005FB4C("event_fly", "A");
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    work->targetAlpha = 1.0f;
    work->alpha = 0.0f;
    return entry;
}

void fn_800A93B4(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((EventFlyWork *) entry->userWork)->target, evtId, name);
}

void fn_800A93C0(EffEntry * entry, u32 alpha)
{
    EventFlyWork * work = (EventFlyWork *) entry->userWork;
    work->targetAlpha = alpha / 255.0f;
    if (work->targetAlpha > 1.0f)
        work->targetAlpha = 1.0f;
    else if (work->targetAlpha < 0.0f)
        work->targetAlpha = 0.0f;
}

// NOT_DECOMPILED fn_800A9420

void fn_800A9710(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventFlyWork * work = (EventFlyWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    fn_8005F998((GXColor) {255, 255, 255, (u8) (255.0f * work->alpha)});
    fn_8005F714(work->animId, mtx, 100.0f);
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

}
