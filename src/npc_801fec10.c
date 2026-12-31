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
#include <evt_cmd.h>

extern "C" {

s32 fn_801FEC58(EvtEntry * script, bool isFirstCall);
void fn_801FED3C(NPCEntry * npc);
void fn_801FEE04(NPCEntry * npc);
void fn_801FED74(NPCEntry * npc);

void fn_801FEC10(NPCPart * part, Unk updateArg);

void fn_801FEC10(NPCPart * part, Unk updateArg)
{
    NPCPart * prev = part->prevPart;
    f32 delta = (prev->m_Anim.scale.x - 1.0f) * prev->hitboxScale.x;
    prev->positionDelta.x = delta / 2.0f;
    prev->m_Anim.unknown_0x4c.x = 0.3f * -(prev->m_Anim.scale.x * prev->hitboxScale.x);
    part->positionDelta.x = delta;
    fn_801C14D8(part, updateArg);
}

// Returns on which side of the NPC the player is (1 or -1). Its gravity is taken into account.
s32 fn_801FEC58(EvtEntry * script, bool isFirstCall)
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
    evtSetValue(script, args[0],
                !npc->flippedTo3d ? (delta.x > 0.0f ? 1 : -1) : (delta.z > 0.0f ? 1 : -1));
    return EVT_RET_CONTINUE;
}

// Stops the sound in unitWork[0]
void fn_801FED3C(NPCEntry * npc)
{
    spsndSFXOff(npc->unitWork[0]);
    npc->unitWork[0] = -1;
}

// Releases the NPC in unitWork[8]
void fn_801FEE04(NPCEntry * npc)
{
    if (npc->unitWork[8] != 0)
    {
        NPCEntry * other = npcIdToPtr(npc->unitWork[8]);
        if (other != NULL)
            other->unitWork[7] = 0;
        npc->unitWork[8] = 0;
    }
}

void fn_801FED74(NPCEntry * npc)
{
    if (npc->unitWork[7] != 0)
    {
        NPCEntry * child = npcIdToPtr(npc->unitWork[7]);
        if (child != NULL)
        {
            child->unitWork[8] = 0;
            if (npcGetPartById(child, 1) != NULL)
                npcGetPartById(child, 1)->hitFlags |= 0x80000000;
            fn_801A9F04(child);
        }
        npc->unitWork[7] = 0;
    }
}

// NOT_DECOMPILED fn_801FEE58

}
