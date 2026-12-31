/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/memory.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/item_data_ids.h>
#include <spm/wpadmgr.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {

s32 fn_801FF19C(EvtEntry * script, bool isFirstCall);

// Normalizes a direction. Without a length, it becomes the X axis.
static inline void normalizeDirection(Vec3 * direction)
{
    if (PSVecSquareMag(direction) == 0.0f)
        direction->x = 1.0f;
    PSVECNormalize(direction, direction);
}

// Limit the aim to 60 degrees and save the direction in unitWorkF.
s32 fn_801FF19C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 direction;
    direction.x = mario->position.x;
    direction.y = mario->position.y;
    direction.z = mario->position.z;
    direction.y += mario->hitboxHeight / 2.0f;
    Vec3 facing;
    if (!npc->flippedTo3d)
    {
        direction.z = npc->position.z;
        facing.x = npc->axisMovementUnit;
        facing.y = 0.0f;
        facing.z = 0.0f;
    }
    else
    {
        direction.x = npc->position.x;
        facing.x = 0.0f;
        facing.y = 0.0f;
        facing.z = npc->axisMovementUnit;
    }
    Vec3 target;
    target.x = direction.x;
    target.y = direction.y;
    target.z = direction.z;
    PSVECSubtract(&direction, &npc->position, &direction);
    normalizeDirection(&direction);
    if (!(PSVECDotProduct(&direction, &facing) >= 0.5f))
    {
        // Approximate the limiting direction at 60 degrees.
        if (!npc->flippedTo3d)
        {
            target.x = 0.5f * npc->axisMovementUnit;
            if (target.y > npc->position.y)
                target.y = 0.866f;
            else
                target.y = -0.866f;
            target.z = 0.0f;
        }
        else
        {
            target.x = 0.0f;
            if (target.y > npc->position.y)
                target.y = 0.866f;
            else
                target.y = -0.866f;
            target.z = 0.5f * npc->axisMovementUnit;
        }
        PSVECScale(&target, &target, 100.0f);
        PSVECAdd(&npc->position, &target, &target);
    }
    PSVECSubtract(&target, &npc->position, &direction);
    normalizeDirection(&direction);
    npc->unitWorkF[0] = direction.x;
    npc->unitWorkF[1] = direction.y;
    npc->unitWorkF[2] = direction.z;
    evtSetFloat(script, LW(0), target.x);
    evtSetFloat(script, LW(1), target.y);
    evtSetFloat(script, LW(2), target.z);
    return EVT_RET_CONTINUE;
}

s32 fn_801FF450(EvtEntry * script, bool isFirstCall);

s32 fn_801FF450(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr();
    Vec3 target;
    target.x = -npc->unitWorkF[0];
    target.y = -npc->unitWorkF[1];
    target.z = -npc->unitWorkF[2];
    PSVECScale(&target, &target, 100.0f);
    PSVECAdd(&npc->position, &target, &target);
    evtSetFloat(script, LW(0), target.x);
    evtSetFloat(script, LW(1), target.y);
    evtSetFloat(script, LW(2), target.z);
    return EVT_RET_CONTINUE;
}

}
