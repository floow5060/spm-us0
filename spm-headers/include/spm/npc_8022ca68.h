#pragma once

#include <common.h>
#include <spm/eff/eff_gonbaba_breathe.h>
#include <spm/effdrv.h>
#include <spm/npcdrv.h>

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

static inline EffGonbabaBreath * getEffectWork(EffEntry * effect)
{
    return (EffGonbabaBreath *) effect->userWork;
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
