#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/eff/eff_pansy_kirakira.h>
#include <wii/gx/GXTransform.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {


typedef struct
{
/* 0x00 */ u16 active;
/* 0x02 */ s16 age;
/* 0x04 */ Vec3 position;
/* 0x10 */ u8 unknown_0x10[0x1c - 0x10];
/* 0x1C */ f32 scale;
/* 0x20 */ u8 unknown_0x20[0x50 - 0x20];
} PansyKirakiraParticle;
SIZE_ASSERT(PansyKirakiraParticle, 0x50)

typedef struct
{
/* 0x000 */ s32 animIds[4]; // only variant 3 has more than one
/* 0x010 */ s16 variant;
/* 0x012 */ s16 timer;
/* 0x014 */ s16 spawned;
/* 0x016 */ s16 count;
/* 0x018 */ s16 frame;
/* 0x01A */ u8 padding_0x1a[0x1c - 0x1a];
/* 0x01C */ Mtx34 mtx;
/* 0x04C */ PansyKirakiraParticle particles[30];
/* 0x9AC */ EffTargetUnion target;
/* 0x9C8 */ u32 scissorX;
/* 0x9CC */ u32 scissorY;
/* 0x9D0 */ u32 scissorWidth;
/* 0x9D4 */ u32 scissorHeight;
} PansyKirakiraWork;
SIZE_ASSERT(PansyKirakiraWork, 0x9d8)

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_800C0A74(s32 cameraId, void * param);
void fn_80063094(EffTargetUnion * target);
void fn_800C04E4(EffEntry * entry);
void fn_800C04F0(EffEntry * entry, s32 x, s32 y, s32 width, s32 height);

// NOT_DECOMPILED effPansyKirakiraEntry

void fn_800C04E4(EffEntry * entry)
{
    fn_80063094(&((PansyKirakiraWork *) entry->userWork)->target);
}

void fn_800C04F0(EffEntry * entry, s32 x, s32 y, s32 width, s32 height)
{
    PansyKirakiraWork * work = (PansyKirakiraWork *) entry->userWork;
    work->scissorX = (u32) x;
    work->scissorY = (u32) y;
    work->scissorWidth = (u32) width;
    work->scissorHeight = (u32) height;
}

// NOT_DECOMPILED fn_800C0508

void fn_800C0A74(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    PansyKirakiraWork * work = (PansyKirakiraWork *) entry->userWork;
    Mtx34 transform, model;
    s32 i;
    u32 x = 0;
    u32 y = 0;
    u32 width = 608;
    u32 height = 480;
    bool changed = false;
    s32 animId = work->animIds[0];
    if (work->scissorX != x || work->scissorY != y || work->scissorWidth != width ||
        work->scissorHeight != height)
    {
        changed = true;
        GXGetScissor(&x, &y, &width, &height);
        GXSetScissor(work->scissorX, work->scissorY, work->scissorWidth, work->scissorHeight);
    }

    for (i = 0; i < 30; i++)
    {
        if (work->particles[i].active)
        {
            PSMTXTrans(transform, work->particles[i].position.x, work->particles[i].position.y,
                       work->particles[i].position.z);
            PSMTXConcat(work->mtx, transform, model);
            PSMTXScale(transform, work->particles[i].scale, work->particles[i].scale,
                       work->particles[i].scale);
            PSMTXConcat(model, transform, model);
            // Only variant 3 has more than one animation.
            if (work->variant == 3)
                animId = work->animIds[i & 3];
            fn_8005F714(animId, model, (f32) work->frame);
        }
    }
    if (changed)
        GXSetScissor(x, y, width, height);
}

}
