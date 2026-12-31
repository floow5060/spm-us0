/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <wii/mtx.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

#define ULTRA_MARIO_PARTICLE_COUNT 32

typedef struct
{
    const char * model;
    const char * anim;
} UltraMarioModel;
SIZE_ASSERT(UltraMarioModel, 0x8)

extern UltraMarioModel lbl_803CB0D8[4]; // index character id

EffEntry * fn_800615C4();
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);

// The first record contains the values of the whole effect.
typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ s32 duration; // in frames
/* 0x08 */ s32 frame;
/* 0x0C */ Vec3 position; // of a particle: relative to the effect
/* 0x18 */ f32 speedX;
/* 0x1C */ f32 speedZ;
/* 0x20 */ f32 speedY;
/* 0x24 */ f32 gravity;
/* 0x28 */ u8 unknown_0x28[4]; // not set here
/* 0x2C */ s32 alpha;
/* 0x30 */ s32 delay; // in frames
/* 0x34 */ s32 animPoseId; // shared by all records
} UltraMarioWork;
SIZE_ASSERT(UltraMarioWork, 0x38)

EffEntry * fn_800CED7C(s32 type, f32 x, f32 y, f32 z);
void fn_800CF064(EffEntry * entry);
void fn_800CF3DC(s32 cameraId, void * param);

static inline f32 frandRange(f32 min, f32 max)
{
    return frand(max - min) + min;
}

static inline void startParticle(UltraMarioWork * work)
{
    f32 angle = (f32) (rand() % 360);
    f32 width = fn_80130D24();
    f32 height = marioGetHeight();
    work->position.x = frandRange(-width / 2.0f, width / 2.0f);
    work->position.y = frand(height);
    work->position.z = frandRange(-width / 2.0f, width / 2.0f);
    work->speedX = 4.0f * sinf(DEG_TO_RAD(angle));
    work->speedZ = 4.0f * cosf(DEG_TO_RAD(angle));
    work->speedY = 14.0f;
    work->gravity = 1.0f;
    work->alpha = 255;
}

EffEntry * fn_800CED7C(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    MarioWork * mp = marioGetPtr();
    entry->effName = "UltraMario2";
    entry->count = 1 + ULTRA_MARIO_PARTICLE_COUNT;
    UltraMarioWork * work =
        (UltraMarioWork *) __memAlloc(HEAP_EFFECT, entry->count * sizeof(UltraMarioWork));
    entry->userWork = work;
    entry->mainFunc = fn_800CF064;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->duration = 60;
    work->frame = 0;
    s32 animPoseId = animPoseEntry(lbl_803CB0D8[mp->character].model, 0);
    work->animPoseId = animPoseId;
    animPoseSetAnim(animPoseId, lbl_803CB0D8[mp->character].anim, true);
    work->alpha = 255;

    work++;
    for (s32 i = 1; i < entry->count; i++, work++)
    {
        startParticle(work);
        work->delay = 1 + 3 * i;
        work->animPoseId = animPoseId;
    }
    fn_800C7B40(8, x, y, z, 2.0f);
    return entry;
}

// US0 also copies the old position before following Mario. The first copy appears unused.
void fn_800CF064(EffEntry * entry)
{
    UltraMarioWork * work = (UltraMarioWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->duration = 16;
    }
    work->position.x = marioGetPtr()->position.x;
    work->position.y = marioGetPtr()->position.y;
    work->position.z = marioGetPtr()->position.z;
    Vec3 pos = {work->position.x, work->position.y, work->position.z};
    work->duration--;
    work->frame++;
    if (work->duration < 16)
        work->alpha = work->duration * 15;
    if (work->duration < 0)
    {
        animPoseRelease(work->animPoseId);
        effDelete(entry);
        return;
    }
    animPoseMain(work->animPoseId);

    work++;
    for (s32 i = 1; i < entry->count; i++, work++)
    {
        if (work->delay != 0)
        {
            work->delay--;
            work->alpha = 0;
            continue;
        }
        work->speedY -= work->gravity;
        work->position.x += work->speedX;
        work->position.y += work->speedY;
        work->position.z += work->speedZ;
        if (work->speedY < 0.0f)
        {
            if ((work->alpha -= 2) < 0 || work->position.y < pos.y - 100.0f)
            {
                startParticle(work);
                work->delay = 0;
            }
        }
        else
        {
            work->alpha = 255;
        }
    }
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_800CF3DC, entry);
}

void fn_800CF3DC(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    UltraMarioWork * work = (UltraMarioWork *) entry->userWork;
    s32 i;
    s32 effectAlpha = work->alpha;
    Mtx34 base, temp, mtx;
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(CAM_ID_3D)->targetAngle), temp, 'y');
    PSMTXConcat(base, temp, base);
    work++;
    for (i = 1; i < entry->count; i++, work++)
    {
        if (work->alpha != 0)
        {
            PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
            PSMTXConcat(base, mtx, mtx);
            animPoseSetMaterialFlagOn(work->animPoseId, 0x2000);
            animPoseSetMaterialEvtColor(
                work->animPoseId,
                (GXColor) {255, 255, 255, (u8) (work->alpha * effectAlpha / 255)});
            // The model looks in the direction in which it flies
            if (work->speedX < 0.0f)
            {
                animPoseDrawMtx(work->animPoseId, mtx, 1, 0.0f, 2.0f);
                animPoseDrawMtx(work->animPoseId, mtx, 2, 0.0f, 2.0f);
                animPoseDrawMtx(work->animPoseId, mtx, 3, 0.0f, 2.0f);
            }
            else
            {
                animPoseDrawMtx(work->animPoseId, mtx, 1, 180.0f, 2.0f);
                animPoseDrawMtx(work->animPoseId, mtx, 2, 180.0f, 2.0f);
                animPoseDrawMtx(work->animPoseId, mtx, 3, 180.0f, 2.0f);
            }
        }
    }
}

}
