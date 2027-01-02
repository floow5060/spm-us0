#pragma once

#include <common.h>
#include <spm/evtmgr.h>
#include <wii/mtx.h>

typedef struct
{
    s32 id;
    const char * name;
} BooGameAnimation;
SIZE_ASSERT(BooGameAnimation, 8)

typedef struct
{
/* 0x00 */ const char * model;
/* 0x04 */ const BooGameAnimation * animations;
/* 0x08 */ u8 unknown_0x08[4];
/* 0x0C */ s32 points;
/* 0x10 */ f32 width;
/* 0x14 */ f32 height;
/* 0x18 */ u8 unknown_0x18[0x28 - 0x18];
/* 0x28 */ EvtScriptCode * script1;
/* 0x2C */ EvtScriptCode * defaultScript;
/* 0x30 */ EvtScriptCode * script4;
/* 0x34 */ EvtScriptCode * script5;
/* 0x38 */ f32 scale;
} BooGameType;
SIZE_ASSERT(BooGameType, 0x3C)

typedef struct
{
/* 0x00 */ s32 id;
/* 0x04 */ s32 unknown_0x04;
/* 0x08 */ s32 linkedId;
/* 0x0C */ s32 flags;
/* 0x10 */ s32 animPoseId;
/* 0x14 */ s32 unknown_0x14;
/* 0x18 */ s32 state;
/* 0x1C */ s32 scriptId;
/* 0x20 */ s32 type;
/* 0x24 */ Vec3 position;
/* 0x30 */ Vec3 rotation;
/* 0x3C */ s32 turnState;
/* 0x40 */ f32 turnAngle;
/* 0x44 */ f32 unknown_0x44;
/* 0x48 */ f32 turnProgress;
/* 0x4C */ f32 turnLeadTime;
/* 0x50 */ f32 turnElapsed;
/* 0x54 */ f32 turnDuration;
/* 0x58 */ Mtx34 modelMatrix;
/* 0x88 */ f32 waitElapsed;
/* 0x8C */ u8 unknown_0x8c[0x9C - 0x8C];
/* 0x9C */ s32 playerIndex;
/* 0xA0 */ f32 unknown_0xa0;
/* 0xA4 */ s32 direction;
/* 0xA8 */ f32 unknown_0xa8;
/* 0xAC */ f32 unknown_0xac;
/* 0xB0 */ f32 unknown_0xb0;
/* 0xB4 */ f32 unknown_0xb4;
/* 0xB8 */ f32 unknown_0xb8;
/* 0xBC */ f32 elapsed;
/* 0xC0 */ f32 duration;
/* 0xC4 */ s32 unknown_0xc4;
/* 0xC8 */ u8 unknown_0xc8[0xD4 - 0xC8];
/* 0xD4 */ Vec3 velocity;
/* 0xE0 */ s32 unknown_0xe0;
} BooGameEntry;
SIZE_ASSERT(BooGameEntry, 0xE4)
OFFSET_ASSERT(BooGameEntry, position, 0x24)
OFFSET_ASSERT(BooGameEntry, turnAngle, 0x40)
OFFSET_ASSERT(BooGameEntry, turnDuration, 0x54)
OFFSET_ASSERT(BooGameEntry, velocity, 0xD4)

typedef struct
{
/* 0x000 */ u8 unknown_0x0[8];
/* 0x008 */ f32 unknown_0x8;
/* 0x00C */ s32 score;
/* 0x010 */ Vec3 position;
/* 0x01C */ u8 unknown_0x1c[0x248 - 0x1C];
} BooGamePlayer;
SIZE_ASSERT(BooGamePlayer, 0x248)

typedef struct
{
/* 0x00000 */ u8 unknown_0x0[8];
/* 0x00008 */ s32 playerCount;
/* 0x0000C */ u8 unknown_0xc[0x20 - 0xC];
/* 0x00020 */ f32 timeStep;
/* 0x00024 */ u8 unknown_0x24[0x38 - 0x24];
/* 0x00038 */ BooGamePlayer players[2];
/* 0x004C8 */ u8 unknown_0x4c8[0x3B78 - 0x4C8];
/* 0x03B78 */ BooGameEntry entries[500];
/* 0x1F8C8 */ u8 unknown_0x1f8c8[0x1F8DC - 0x1F8C8];
/* 0x1F8DC */ s32 remaining;
/* 0x1F8E0 */ u8 unknown_0x1f8e0[0x1FA88 - 0x1F8E0];
/* 0x1FA88 */ s32 selection;
/* 0x1FA8C */ u8 unknown_0x1fa8c[0x202C4 - 0x1FA8C];
/* 0x202C4 */ s32 pose2;
/* 0x202C8 */ s32 pose1;
/* 0x202CC */ u8 unknown_0x202cc[4];
} BooGameWork;
SIZE_ASSERT(BooGameWork, 0x202D0)
OFFSET_ASSERT(BooGameWork, players, 0x38)
OFFSET_ASSERT(BooGameWork, entries, 0x3B78)
OFFSET_ASSERT(BooGameWork, remaining, 0x1F8DC)

extern "C" BooGameWork * lbl_1_bss_E6C;
extern "C" BooGameType lbl_1_data_160678[];

// Entry scripts receive a live entry ID in tempS[0] when the script is started.
static inline BooGameEntry * findBooGameEntry(s32 id)
{
    BooGameEntry * entry = lbl_1_bss_E6C->entries;
    for (s32 i = 0; i < 500; i++, entry++)
    {
        if (entry->id == id)
            return entry;
    }
    return NULL;
}
