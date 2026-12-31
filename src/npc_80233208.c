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
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {

s32 fn_80233208(EvtEntry * script, bool isFirstCall);
void fn_802332E4(NPCEntry * npc);
s32 fn_80233328(EvtEntry * script, bool isFirstCall);

// Returns the direction of the player as an angle, relative to the gravity of the NPC
s32 fn_80233208(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mario = marioGetPtr();
    Mtx34 mtx;
    Vec3 delta;
    PSMTXRotRad(DEG_TO_RAD(-npc->gravRotation), mtx, 'z');
    PSVECSubtract(&mario->position, &npc->position, &delta);
    PSMTXMultVecSR(mtx, &delta, &delta);
    f32 angle;
    if (!npc->flippedTo3d)
        angle = delta.x > 0.0f ? 90.0f : 270.0f;
    else
        angle = angleABf(0.0f, 0.0f, delta.x, delta.z);
    evtSetFloat(script, args[0], angle);
    return EVT_RET_CONTINUE;
}

// Ends the script in unitWork[2]
void fn_802332E4(NPCEntry * npc)
{
    if (npc->unitWork[2] != 0)
    {
        evtDeleteID(npc->unitWork[2]);
        npc->unitWork[2] = 0;
    }
}

// Fades the NPC towards the alpha in unitWork[1]. Part 1 is only active at full alpha.
s32 fn_80233328(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 1);
    if (part == NULL)
        return EVT_RET_BLOCK_WEAK;
    if (npc->unitWork[1] >= npc->unitWork[0])
    {
        npc->unitWork[0] += 3;
        if (npc->unitWork[1] < npc->unitWork[0])
            npc->unitWork[0] = npc->unitWork[1];
    }
    else
    {
        npc->unitWork[0] -= 6;
        if (npc->unitWork[1] >= npc->unitWork[0])
            npc->unitWork[0] = npc->unitWork[1];
    }
    if (npc->unitWork[0] == 255)
    {
        part->hitFlags &= ~0x80000800;
        part->flag2c &= ~6;
    }
    else
    {
        part->hitFlags |= 0x80000800;
        part->flag2c |= 6;
    }
    npc->m_Anim.color.a = (u8) npc->unitWork[0];
    return EVT_RET_BLOCK_WEAK;
}

}
