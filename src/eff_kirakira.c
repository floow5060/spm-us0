/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/mario.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

EffEntry * fn_800615C4();
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_80063178(EffTargetUnion * target, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
s32 fn_800622E0(EffTargetUnion * target, s32 param_2, Mtx34 mtx, void * param_4, void * param_5,
                f32 param_6, f32 param_7, f32 param_8, f32 scaleX, f32 scaleY, f32 scaleZ);
void fn_800AFCDC(EffEntry * entry, s32 evtId, const char * name);
void fn_800AFCE8(EffEntry * entry, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);

typedef struct
{
/* 0x00 */ u16 active;
/* 0x02 */ s16 frame;
/* 0x04 */ Mtx34 mtx;
} KirakiraParticle;
SIZE_ASSERT(KirakiraParticle, 0x34)

typedef struct
{
/* 0x00 */ s32 animId;
/* 0x04 */ s16 type;
/* 0x06 */ s16 timer;
/* 0x08 */ s16 duration; // in frames
/* 0x0A */ u8 unknown_0xa[2];
/* 0x0C */ KirakiraParticle particles[4];
/* 0xDC */ EffTargetUnion target;
} KirakiraWork;
SIZE_ASSERT(KirakiraWork, 0xf8)

typedef struct
{
/* 0x00 */ s32 base;
/* 0x04 */ s32 range; // of the random part
} KirakiraTiming;
SIZE_ASSERT(KirakiraTiming, 0x8)

typedef struct
{
/* 0x00 */ const char * name;
/* 0x04 */ const char * anim;
} KirakiraAnim;
SIZE_ASSERT(KirakiraAnim, 0x8)

extern const KirakiraTiming lbl_803C9E28[6];
extern const KirakiraAnim lbl_803C9E58[6];

EffEntry * fn_800AFBD4(s32 type);
void fn_800AFCD0(EffEntry * entry);
void fn_800AFCF4(EffEntry * entry);
void fn_800AFFC0(s32 cameraId, void * param);

EffEntry * fn_800AFBD4(s32 type)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "pansy_kirakira";
    KirakiraWork * work = (KirakiraWork *) __memAlloc(HEAP_EFFECT, sizeof(KirakiraWork));
    entry->userWork = work;
    entry->mainFunc = fn_800AFCF4;
    entry->flags |= 2;
    work->type = (s16) type;
    work->animId = fn_8005FB4C(lbl_803C9E58[type].name, lbl_803C9E58[type].anim);
    work->duration = (s16) fn_8005FD6C((u32) work->animId);
    for (s32 i = 0; i < 4; i++)
        work->particles[i].active = 0;
    work->timer =
        (s16) (lbl_803C9E28[work->type].base + irand(lbl_803C9E28[work->type].range));
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    return entry;
}

void fn_800AFCD0(EffEntry * entry)
{
    fn_80063094(&((KirakiraWork *) entry->userWork)->target);
}

void fn_800AFCDC(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((KirakiraWork *) entry->userWork)->target, evtId, name);
}

void fn_800AFCE8(EffEntry * entry, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz)
{
    fn_80063178(&((KirakiraWork *) entry->userWork)->target, x, y, z, dx, dy, dz);
}

// Adds sparkles at random places on the target and advances the active ones.
void fn_800AFCF4(EffEntry * entry)
{
    s32 i;
    KirakiraWork * work = (KirakiraWork *) entry->userWork;
    Vec3 pos = {0.0f, 0.0f, 0.0f};
    s32 activeCount = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->type == 2 || work->type == 3 || work->type == 4)
    {
        if (marioKeyOffChk() || marioCtrlOffChk() || marioGetPtr()->motionId == MOT_BOTTOMLESS)
            return;
    }

    if (--work->timer <= 0)
    {
        bool found = false;
        for (i = 0; i < 4; i++)
        {
            if (!work->particles[i].active)
            {
                found = true;
                break;
            }
        }
        if (found)
        {
            // MWCC evaluates the random y argument before x.
            if (fn_800622E0(&work->target, 0, work->particles[i].mtx, NULL, NULL,
                            frand(1.0f) - 0.5f, frand(1.0f), 0.5f, 1.0f, 1.0f, 1.0f))
            {
                work->particles[i].active = 1;
                work->particles[i].frame = 0;
            }
            work->timer =
                (s16) (lbl_803C9E28[work->type].base + irand(lbl_803C9E28[work->type].range));
        }
    }

    for (i = 0; i < 4; i++)
    {
        if (work->particles[i].active)
        {
            if (work->particles[i].frame > work->duration)
            {
                work->particles[i].active = 0;
            }
            else
            {
                work->particles[i].frame++;
                activeCount++;
            }
        }
    }
    if (activeCount != 0)
        dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800AFFC0, entry);
}

void fn_800AFFC0(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    KirakiraWork * work = (KirakiraWork *) entry->userWork;
    for (s32 i = 0; i < 4; i++)
    {
        if (work->particles[i].active)
        {
            fn_8005F714(work->animId, work->particles[i].mtx,
                        (f32) (work->particles[i].frame - 1));
        }
    }
}

}