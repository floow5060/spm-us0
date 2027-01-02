#pragma once

#include <common.h>

// The turn-based battle initializes one record for each of tribes 324 to 326.
typedef struct
{
/* 0x00 */ s32 flags;
/* 0x04 */ s32 statusTurns;
/* 0x08 */ s32 hp;
/* 0x0C */ s32 attackStrength;
/* 0x10 */ s32 alpha;
/* 0x14 */ s32 killXp;
} TurnBattleEnemy;
SIZE_ASSERT(TurnBattleEnemy, 0x18)

typedef struct
{
/* 0x00 */ u8 finished;
/* 0x04 */ s32 entryCount;
/* 0x08 */ void * entries;
/* 0x0C */ TurnBattleEnemy enemies[3];
/* 0x54 */ s32 playerFlags;
/* 0x58 */ s32 statusTurns[15];
/* 0x94 */ s32 unknown_0x94;
} TurnBattleWork;
SIZE_ASSERT(TurnBattleWork, 0x98)
OFFSET_ASSERT(TurnBattleWork, enemies, 0x0C)
OFFSET_ASSERT(TurnBattleWork, playerFlags, 0x54)
OFFSET_ASSERT(TurnBattleWork, statusTurns, 0x58)

extern "C" TurnBattleWork * lbl_1_bss_920;
