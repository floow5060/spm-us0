/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/mtx.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);

typedef struct
{
/* 0x00 */ s32 id;
/* 0x04 */ const char * jointName;
/* 0x08 */ Vec3 position;
/* 0x14 */ Vec3 rotation; // in degrees
/* 0x20 */ Vec3 scale;
} RoboBurnerPart;
SIZE_ASSERT(RoboBurnerPart, 0x2c)

typedef struct
{
/* 0x00 */ u8 active;
/* 0x01 */ u8 unknown_0x1[3];
/* 0x04 */ s32 animIndex;
} RoboBurnerSlot;
SIZE_ASSERT(RoboBurnerSlot, 0x8)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ s32 count; // of parts
/* 0x14 */ const RoboBurnerPart * parts;
/* 0x18 */ RoboBurnerSlot slots[21]; // one for each part
/* 0xC0 */ s32 animId[2];
/* 0xC8 */ s32 frame;
/* 0xCC */ u8 unknown_0xcc[0xd8 - 0xcc];
/* 0xD8 */ EffTargetUnion target;
} RoboBurnerWork;
SIZE_ASSERT(RoboBurnerWork, 0xf4)
OFFSET_ASSERT(RoboBurnerWork, animId, 0xc0)
OFFSET_ASSERT(RoboBurnerWork, target, 0xd8)

// The type 1 table has a second record used only to position a secondary effect.
extern s32 lbl_803C9CB0[5];
extern const RoboBurnerPart * lbl_803C9CC4[5];

EffEntry * fn_800A7858(s32 type, f32 x, f32 y, f32 z);
void fn_800A7998(EffEntry * entry, s32 evtId, const char * name);
void fn_800A79A4(EffEntry * entry, s32 id);
void fn_800A79EC(EffEntry * entry, s32 id, s32 useAnimB);
void fn_800A7A3C(EffEntry * entry);
void fn_800A7CB4(s32 cameraId, void * param);

EffEntry * fn_800A7858(s32 type, f32 x, f32 y, f32 z)
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    entry->effName = "robo_burner";
    RoboBurnerWork * work = (RoboBurnerWork *) __memAlloc(HEAP_EFFECT, sizeof(RoboBurnerWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A7A3C;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->type = type;
    work->animId[0] = fn_8005FB4C("robo_burner", "A");
    work->animId[1] = fn_8005FB4C("robo_burner", "B");
    work->frame = 0;
    work->count = lbl_803C9CB0[type];
    work->parts = lbl_803C9CC4[type];
    for (i = 0; i < work->count; i++)
    {
        work->slots[i].active = 1;
        work->slots[i].animIndex = 1;
    }
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    return entry;
}

void fn_800A7998(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((RoboBurnerWork *) entry->userWork)->target, evtId, name);
}

void fn_800A79A4(EffEntry * entry, s32 id)
{
    RoboBurnerWork * work = (RoboBurnerWork *) entry->userWork;
    for (s32 i = 0; i < work->count; i++)
    {
        if (work->parts[i].id == id)
            work->slots[i].active = 0;
    }
}

void fn_800A79EC(EffEntry * entry, s32 id, s32 useAnimB)
{
    RoboBurnerWork * work = (RoboBurnerWork *) entry->userWork;
    for (s32 i = 0; i < work->count; i++)
    {
        if (work->parts[i].id == id)
            work->slots[i].animIndex = useAnimB != 0;
    }
}

// NOT_DECOMPILED fn_800A7A3C
// NOT_DECOMPILED fn_800A7CB4

}