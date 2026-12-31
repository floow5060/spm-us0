/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005FA50(s32 value);

typedef struct
{
/* 0x00 */ Vec3 position; // relative to the effect
/* 0x0C */ Vec3 velocity;
/* 0x18 */ s16 rotationX; // in 1/8 degrees, like the next five
/* 0x1A */ s16 rotationY;
/* 0x1C */ s16 rotationZ;
/* 0x1E */ s16 rotationSpeedX;
/* 0x20 */ s16 rotationSpeedY;
/* 0x22 */ s16 rotationSpeedZ;
/* 0x24 */ s16 bounces;
/* 0x26 */ u8 unknown_0x26[2];
} ShinigamiBreakPart;
SIZE_ASSERT(ShinigamiBreakPart, 0x28)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ s32 animId;
/* 0x18 */ s16 duration; // in frames
/* 0x1A */ s16 frame;
/* 0x1C */ ShinigamiBreakPart parts[4];
/* 0xBC */ s32 count; // of parts in use
} ShinigamiBreakWork;
SIZE_ASSERT(ShinigamiBreakWork, 0xc0)

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);

// Animation names by type
extern const char * lbl_803C9CE8[3];

EffEntry * fn_800A9AB8(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800A9D98(EffEntry * entry);
void fn_800A9FAC(s32 cameraId, void * param);

// Type 2 throws four parts in all directions. The other types drop a single part.
EffEntry * fn_800A9AB8(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "shinigami_break";
    ShinigamiBreakWork * work =
        (ShinigamiBreakWork *) __memAlloc(HEAP_EFFECT, sizeof(ShinigamiBreakWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A9D98;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->type = type;
    work->scale = scale;
    if (type == 2)
        work->count = 4;
    else
        work->count = 1;

    for (s32 i = 0; i < work->count; i++)
    {
        if (type == 2)
        {
            work->parts[i].rotationX = (s16) (irand(360) * 8);
            work->parts[i].rotationY = (s16) (irand(360) * 8);
            work->parts[i].rotationZ = (s16) (irand(360) * 8);
            work->parts[i].velocity.x = 15.0f * (frand(0.5f) - 0.25f);
            work->parts[i].velocity.y = 15.0f * (frand(0.5f) - 0.25f);
            work->parts[i].velocity.z = 15.0f * (frand(0.5f) - 0.25f);
            work->parts[i].position.x = 4.0f * work->parts[i].velocity.x;
            work->parts[i].position.y = 4.0f * work->parts[i].velocity.y;
            work->parts[i].position.z = 4.0f * work->parts[i].velocity.z;
            work->parts[i].bounces = 0;
        }
        else
        {
            work->parts[i].position.x = 0.0f;
            work->parts[i].position.y = 0.0f;
            work->parts[i].position.z = 0.0f;
            work->parts[i].rotationX = (s16) (irand(360) * 8);
            work->parts[i].rotationY = (s16) (irand(360) * 8);
            work->parts[i].rotationZ = (s16) (irand(360) * 8);
            work->parts[i].velocity.x = frand(0.5f) - 0.25f;
            work->parts[i].velocity.y = frand(0.5f) - 0.25f;
            work->parts[i].velocity.z = frand(0.5f) - 0.25f;
            work->parts[i].bounces = 1;
        }
        work->parts[i].rotationSpeedX = (s16) (8.0f * (frand(8.0f) - 4.0f));
        work->parts[i].rotationSpeedY = (s16) (8.0f * (frand(8.0f) - 4.0f));
        work->parts[i].rotationSpeedZ = (s16) (8.0f * (frand(8.0f) - 4.0f));
    }

    work->animId = fn_8005FB4C("sinigami_break", lbl_803C9CE8[type]);
    work->duration = 300;
    work->frame = 0;
    return entry;
}

// The parts fall, turn and bounce off the ground.
void fn_800A9D98(EffEntry * entry)
{
    ShinigamiBreakWork * work = (ShinigamiBreakWork *) entry->userWork;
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

    for (s32 i = 0; i < work->count; i++)
    {
        work->parts[i].position.x += work->parts[i].velocity.x;
        work->parts[i].position.y += work->parts[i].velocity.y;
        work->parts[i].position.z += work->parts[i].velocity.z;
        work->parts[i].velocity.y += (work->type == 2) ? -0.15f : -0.05f;
        work->parts[i].rotationX += work->parts[i].rotationSpeedX;
        work->parts[i].rotationY += work->parts[i].rotationSpeedY;
        work->parts[i].rotationZ += work->parts[i].rotationSpeedZ;
        if (work->parts[i].bounces > 0 && work->position.y + work->parts[i].position.y < 0.0f)
        {
            if (work->type == 2)
                work->parts[i].velocity.y *= -0.2f + frand(0.1f);
            else
                work->parts[i].velocity.y *= -0.4f + frand(0.3f);
            work->parts[i].bounces--;
        }
    }
    work->frame++;

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A9FAC, entry);
}

void fn_800A9FAC(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    ShinigamiBreakWork * work = (ShinigamiBreakWork *) entry->userWork;
    Mtx34 base, temp, mtx;
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXScale(temp, work->scale, work->scale, work->scale);
    PSMTXConcat(base, temp, base);
    for (s32 i = 0; i < work->count; i++)
    {
        PSMTXTrans(temp, work->parts[i].position.x, work->parts[i].position.y,
                   work->parts[i].position.z);
        PSMTXConcat(base, temp, mtx);
        PSMTXRotRad(DEG_TO_RAD(0.125f * work->parts[i].rotationZ), temp, 'z');
        PSMTXConcat(mtx, temp, mtx);
        PSMTXRotRad(DEG_TO_RAD(0.125f * work->parts[i].rotationY), temp, 'y');
        PSMTXConcat(mtx, temp, mtx);
        PSMTXRotRad(DEG_TO_RAD(0.125f * work->parts[i].rotationX), temp, 'x');
        PSMTXConcat(mtx, temp, mtx);
        if (work->type <= 1 && work->parts[i].bounces != 0)
            fn_8005FA50(0);
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
        fn_8005FA50(-1);
    }
}

}