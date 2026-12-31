#pragma once

#include <common.h>
#include <spm/npcdrv.h>

// fn_802078F0 allocates the work and fills the animation and group indices.
typedef struct
{
/* 0x000 */ u16 flags;
/* 0x002 */ u8 unknown_0x2[0x4 - 0x2];
/* 0x004 */ NPCEntry * npc;
/* 0x008 */ s32 unknown_0x8; // animation group
/* 0x00C */ s32 unknown_0xc; // animation group
/* 0x010 */ s32 unknown_0x10; // animation group for part 6
/* 0x014 */ s32 unknown_0x14; // animation group for part 7
/* 0x018 */ s32 unknown_0x18; // animation group
/* 0x01C */ s32 unknown_0x1c; // animation group
/* 0x020 */ s32 unknown_0x20; // animation group
/* 0x024 */ s32 unknown_0x24[3]; // animation groups
/* 0x030 */ s32 unknown_0x30[8]; // animation groups
/* 0x050 */ s32 unknown_0x50[15]; // animations
/* 0x08C */ s32 unknown_0x8c[23]; // animation groups
/* 0x0E8 */ s32 unknown_0xe8[4]; // animation groups
/* 0x0F8 */ s32 unknown_0xf8[8]; // animation groups
/* 0x118 */ u8 unknown_0x118[0x128 - 0x118];
} NpcWork56DA20;
SIZE_ASSERT(NpcWork56DA20, 0x128)

OFFSET_ASSERT(NpcWork56DA20, unknown_0x18, 0x18)
OFFSET_ASSERT(NpcWork56DA20, unknown_0x1c, 0x1c)
OFFSET_ASSERT(NpcWork56DA20, unknown_0xf8, 0xf8)
