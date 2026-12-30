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
/* 0x00 */ s32 unknown_0x0; // first argument after the target in fn_80062FA0
/* 0x04 */ const char * name;
/* 0x08 */ Vec3 position;
/* 0x14 */ Vec3 rotation; // in degrees
/* 0x20 */ Vec3 scale; // multiplied by 0.5 when drawing
} ShinigamiCannonPart;
SIZE_ASSERT(ShinigamiCannonPart, 0x2c)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale; // only used without a target
/* 0x14 */ s32 animId;
/* 0x18 */ s32 frame;
/* 0x1C */ s32 duration; // in frames
/* 0x20 */ s32 count; // of parts
/* 0x24 */ const ShinigamiCannonPart * parts;
/* 0x28 */ EffTargetUnion target;
} ShinigamiCannonWork;
SIZE_ASSERT(ShinigamiCannonWork, 0x44)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
s32 fn_80062FA0(EffTargetUnion * target, s32 param_2, const char * name, Mtx34 mtx);
void fn_800BA368(s32 cameraId, void * param);
EffEntry * fn_800BA170(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800BA264(EffEntry * entry, s32 evtId, const char * name);
void fn_800BA270(EffEntry * entry);

static const ShinigamiCannonPart parts[] = {
    {-1, "GUN", {-62.0f, 50.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}},
};

EffEntry * fn_800BA170(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "shinigami_cannon";
    ShinigamiCannonWork * work =
        (ShinigamiCannonWork *) __memAlloc(HEAP_EFFECT, sizeof(ShinigamiCannonWork));
    entry->userWork = work;
    entry->mainFunc = fn_800BA270;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->type = type;
    // The name of the animation has no h
    work->animId = fn_8005FB4C("sinigami_cannon", "A");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    work->count = 1;
    work->parts = parts;
    fn_80063080(&work->target);
    return entry;
}

void fn_800BA264(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((ShinigamiCannonWork *) entry->userWork)->target, evtId, name);
}

void fn_800BA270(EffEntry * entry)
{
    ShinigamiCannonWork * work = (ShinigamiCannonWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    work->frame++;
    if (work->frame > work->duration)
    {
        effDelete(entry);
        return;
    }
    // Only the position is used here
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_800BA368, entry);
}

// NOT_DECOMPILED fn_800BA368

}
