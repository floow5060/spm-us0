/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/mtx.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <wii/gx.h>

extern "C" {

void fn_8005F998(GXColor color);
void fn_8005FACC(bool enable);
void fn_8005FB24(s32 mode);
u32 fn_800610CC(s32 colorIndex);
void fn_800AD7F4(s32 cameraId, void * param);

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005FA50(s32 value);

typedef struct
{
/* 0x0 */ bool active;
/* 0x1 */ u8 rotationIndex; // in EffClearWork::rotations
/* 0x2 */ s16 frame;
/* 0x4 */ Vec3 position;
} EffClearParticle;
SIZE_ASSERT(EffClearParticle, 0x10)

typedef struct
{
/* 0x000 */ s32 type;
/* 0x004 */ Vec3 position;
/* 0x010 */ f32 scale;
/* 0x014 */ s32 animIdA;
/* 0x018 */ s32 durationA; // in frames
/* 0x01C */ s32 frameA;
/* 0x020 */ s32 rotationCount;
/* 0x024 */ Vec3 rotations[8]; // in degrees
/* 0x084 */ s32 animIdB;
/* 0x088 */ s32 durationB; // in frames
/* 0x08C */ EffClearParticle particles[30];
/* 0x26C */ s32 animIdC;
/* 0x270 */ s32 frameC;
/* 0x274 */ s32 durationC; // in frames
/* 0x278 */ s32 animIdD;
/* 0x27C */ s32 frameD;
/* 0x280 */ s32 durationD; // in frames
} EffClearWork;
SIZE_ASSERT(EffClearWork, 0x284)
OFFSET_ASSERT(EffClearWork, animIdB, 0x84)
OFFSET_ASSERT(EffClearWork, animIdC, 0x26c)

EffEntry * fn_800AD174(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800AD490(EffEntry * entry);
void fn_800ADB1C(s32 cameraId, void * param);

EffEntry * fn_800AD174(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    entry->effName = "clear";
    EffClearWork * work = (EffClearWork *) __memAlloc(HEAP_EFFECT, sizeof(EffClearWork));
    entry->userWork = work;
    entry->mainFunc = fn_800AD490;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;

    work->animIdA = fn_8005FB4C("clear", "A");
    work->durationA = (s32) fn_8005FD6C((u32) work->animIdA);
    work->frameA = 0;
    // Eight directions, 45 degrees apart
    for (i = 0; i < 8; i++)
    {
        work->rotations[i].z = 45.0f * -i;
        work->rotations[i].y = 0.0f;
        work->rotations[i].x = 0.0f;
    }
    work->rotationCount = 8;

    work->animIdB = fn_8005FB4C("clear", "B");
    work->durationB = (s32) fn_8005FD6C((u32) work->animIdB);
    for (i = 0; i < 30; i++)
        work->particles[i].active = false;

    // The original uses the duration of animation A for C and D too
    work->animIdC = fn_8005FB4C("clear", "C");
    work->durationC = (s32) fn_8005FD6C((u32) work->animIdA);
    work->frameC = 0;
    work->animIdD = fn_8005FB4C("clear", "D");
    work->durationD = (s32) fn_8005FD6C((u32) work->animIdA);
    work->frameD = 0;
    return entry;
}

// Three rings of particles start one after the other, each farther out than the last.
void fn_800AD490(EffEntry * entry)
{
    s32 i, j;
    Vec3 pos;
    EffClearWork * work = (EffClearWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    work->frameA++;
    if (work->frameA == 10 || work->frameA == 20 || work->frameA == 40)
    {
        s32 ringDistance;
        if (work->frameA == 10)
            ringDistance = 21;
        else if (work->frameA == 20)
            ringDistance = 35;
        else
            ringDistance = 48;
        f32 distance = (f32) ringDistance;
        for (i = 0; i < work->rotationCount; i++)
        {
            for (j = 0; j < 30; j++)
            {
                if (!work->particles[j].active)
                {
                    Mtx34 rotation, mtx;
                    Vec3 offset = {0.0f, 2.0f * distance, 0.0f};
                    PSMTXRotRad(DEG_TO_RAD(work->rotations[i].z), mtx, 'z');
                    PSMTXRotRad(DEG_TO_RAD(work->rotations[i].y), rotation, 'y');
                    PSMTXConcat(mtx, rotation, mtx);
                    PSMTXRotRad(DEG_TO_RAD(work->rotations[i].x), rotation, 'x');
                    PSMTXConcat(mtx, rotation, mtx);
                    PSMTXMultVec(mtx, &offset, &offset);
                    work->particles[j].active = true;
                    work->particles[j].rotationIndex = (u8) i;
                    work->particles[j].frame = 0;
                    work->particles[j].position.x = offset.x;
                    work->particles[j].position.y = offset.y;
                    work->particles[j].position.z = offset.z;
                    break;
                }
            }
        }
    }
    for (i = 0; i < 30; i++)
    {
        if (work->particles[i].active)
        {
            if (work->particles[i].frame > work->durationB)
                work->particles[i].active = false;
            else
                work->particles[i].frame++;
        }
    }
    work->frameC++;
    work->frameD++;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_7, 13, dispCalcZ(&pos), fn_800AD7F4, entry);
    dispEntry(CAM_ID_2D, 0, dispCalcZ(&pos), fn_800ADB1C, entry);
}

static inline GXColor unpackColor(u32 color)
{
    GXColor tint;
    tint.r = (u8) (color >> 24);
    tint.g = (u8) (color >> 16);
    tint.b = (u8) (color >> 8);
    tint.a = (u8) color;
    return tint;
}

void fn_800AD7F4(s32 cameraId, void * param)
{
    (void) cameraId;
    s32 i;
    EffEntry * entry = (EffEntry *) param;
    EffClearWork * work = (EffClearWork *) entry->userWork;
    Mtx34 base, temp, mtx;
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXScale(temp, work->scale, work->scale, work->scale);
    PSMTXConcat(base, temp, base);
    if (work->frameA <= work->durationA)
    {
        for (i = 0; i < work->rotationCount; i++)
        {
            PSMTXRotRad(DEG_TO_RAD(work->rotations[i].z), temp, 'z');
            PSMTXConcat(base, temp, mtx);
            PSMTXRotRad(DEG_TO_RAD(work->rotations[i].y), temp, 'y');
            PSMTXConcat(mtx, temp, mtx);
            PSMTXRotRad(DEG_TO_RAD(work->rotations[i].x), temp, 'x');
            PSMTXConcat(mtx, temp, mtx);
            // The table contains colors as 0xRRGGBBAA
            u32 color = fn_800610CC(i & 7);
            fn_8005F998(unpackColor(color));
            fn_8005F714(work->animIdA, mtx, (f32) (work->frameA - 1));
        }
    }
    fn_8005FA50(0);
    for (i = 0; i < 30; i++)
    {
        if (work->particles[i].active)
        {
            PSMTXTrans(temp, work->particles[i].position.x, work->particles[i].position.y,
                       work->particles[i].position.z);
            PSMTXConcat(base, temp, mtx);
            u32 color = fn_800610CC(work->particles[i].rotationIndex & 7);
            fn_8005F998(unpackColor(color));
            fn_8005F714(work->animIdB, mtx, (f32) (work->particles[i].frame - 1));
        }
    }
    fn_8005F998((GXColor) {255, 255, 255, 255});
    if (work->frameC <= work->durationC)
    {
        // This layer is drawn in black
        fn_8005FACC(true);
        fn_8005F998((GXColor) {0, 0, 0, 255});
        fn_8005FB24(1);
        fn_8005F714(work->animIdC, base, (f32) (work->frameC - 1));
        fn_8005FACC(false);
        fn_8005F998((GXColor) {255, 255, 255, 255});
    }
    fn_8005FA50(-1);
}

// Draw layer D at twice its normal size in screen space.
void fn_800ADB1C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    EffClearWork * work = (EffClearWork *) entry->userWork;
    Mtx34 mtx;
    PSMTXScale(mtx, 2.0f, 2.0f, 1.0f);
    fn_8005FA50(0);
    fn_8005F714(work->animIdD, mtx, (f32) (work->frameD - 1));
    fn_8005FA50(-1);
}

}