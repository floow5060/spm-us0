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
/* 0x00 */ s16 active;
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
// NOT_DECOMPILED fn_800C0A74

}
