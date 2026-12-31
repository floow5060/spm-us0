#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <spm/npcdrv.h>

// fn_800C659C allocates 0x58 bytes per element, including the linked effect pointer.
typedef struct
{
/* 0x00 */ u8 unknown_0x0[4];
/* 0x04 */ Vec3 position;
/* 0x10 */ u8 unknown_0x10[0x42 - 0x10];
/* 0x42 */ s16 unknown_0x42;
/* 0x44 */ f32 unknown_0x44;
/* 0x48 */ f32 unknown_0x48;
/* 0x4C */ EffEntry * secondEffect;
/* 0x50 */ u8 unknown_0x50[8];
} EffWork800C659C;
SIZE_ASSERT(EffWork800C659C, 0x58)
OFFSET_ASSERT(EffWork800C659C, secondEffect, 0x4c)

// Returns the point 25 units in front of the NPC and 50 above it
static inline void getFrontPos(NPCEntry * npc, Vec3 * pos)
{
    pos->x = npc->position.x;
    pos->y = npc->position.y;
    pos->z = npc->position.z;
    pos->y += 50.0f;
    if (!npc->flippedTo3d)
        pos->x += 25.0f * npc->axisMovementUnit;
    else
        pos->z += 25.0f * npc->axisMovementUnit;
}

static inline EffWork800C659C * getEffectWork(EffEntry * effect)
{
    return (EffWork800C659C *) effect->userWork;
}

static inline void moveEffectToFront(NPCEntry * npc, EffEntry * effect)
{
    Vec3 pos;
    getFrontPos(npc, &pos);
    getEffectWork(effect)->position.x = pos.x;
    getEffectWork(effect)->position.y = pos.y;
    getEffectWork(effect)->position.z = pos.z;
    if (getEffectWork(effect)->secondEffect != NULL)
    {
        getEffectWork(getEffectWork(effect)->secondEffect)->position.x = pos.x;
        getEffectWork(getEffectWork(effect)->secondEffect)->position.y = pos.y;
        getEffectWork(getEffectWork(effect)->secondEffect)->position.z = pos.z;
    }
}
