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

extern NPCTribeAnimDef lbl_8043A920[16];
extern NPCTribeAnimDef lbl_8043A9A0[16];
void fn_801F9430(NPCEntry * npc);
void fn_801F9498(NPCEntry * npc);

// Sets the range of the attack and script checks: long in the direction the NPC can move
void fn_801F9430(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
    if (!npc->flippedTo3d)
    {
        npc->unknown_0x55c.x = npc->unknown_0x550.x = 150.0f;
        npc->unknown_0x55c.y = npc->unknown_0x550.y = 80.0f;
        npc->unknown_0x55c.z = npc->unknown_0x550.z = 20.0f;
    }
    else
    {
        npc->unknown_0x55c.x = npc->unknown_0x550.x = 20.0f;
        npc->unknown_0x55c.y = npc->unknown_0x550.y = 80.0f;
        npc->unknown_0x55c.z = npc->unknown_0x550.z = 150.0f;
    }
}

// Switch the related NPC's animation table.
void fn_801F9498(NPCEntry * npc)
{
    NPCEntry * other = npcIdToPtr(npc->unitWork[1]);
    if (other != NULL)
    {
        other->unitWork[3] = 0;
        if (npc->unitWork[2] == 0)
        {
            other->unitWork[5] = 1;
            other->m_Anim.tribeAnims = lbl_8043A9A0;
        }
        else
        {
            other->m_Anim.tribeAnims = lbl_8043A920;
        }
    }
}

void fn_801F9508(NPCPart * part, Unk updateArg);
s32 fn_801F956C(EvtEntry * script, bool isFirstCall);

void fn_801F9508(NPCPart * part, Unk updateArg)
{
    if (part->owner->m_Anim.tribeAnims == lbl_8043A920)
    {
        part->hitFlags &= ~0x80000800;
        part->flag2c &= ~6;
        part->flag2c &= ~0x10000000;
    }
    else
    {
        part->hitFlags |= 0x80000800;
        part->flag2c |= 6;
        part->flag2c |= 0x10000000;
    }
    fn_801C14D8(part, updateArg);
}

// Check for an obstruction ahead at three heights.
s32 fn_801F956C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    BOOL clear = true;
    HitCheckQuery query;
    query.targetPos.x = npc->position.x;
    query.targetPos.y = npc->position.y;
    query.targetPos.z = npc->position.z;
    query.userWork = npc;
    query.targetDistance = 40.0f;
    query.targetDir = (Vec3) {0.0f, 0.0f, 0.0f};
    if (!npc->flippedTo3d)
    {
        query.targetDir.x = npc->axisMovementUnit;
        query.targetPos.x += 5 * npc->axisMovementUnit;
    }
    else
    {
        query.targetDir.z = npc->axisMovementUnit;
        query.targetPos.z += 5 * npc->axisMovementUnit;
    }
    query.targetPos.y += 39.0f;
    if (hitCheckVecFilter(&query, fn_801BBC0C))
        clear = false;
    query.targetPos.y = npc->position.y;
    query.targetPos.y += 29.0f;
    if (hitCheckVecFilter(&query, fn_801BBC0C))
        clear = false;
    query.targetPos.y = npc->position.y;
    query.targetPos.y += 19.0f;
    if (hitCheckVecFilter(&query, fn_801BBC0C))
        clear = false;
    evtSetValue(script, args[0], clear);
    return EVT_RET_CONTINUE;
}

}
