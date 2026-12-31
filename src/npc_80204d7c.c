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
#include <spm/icondrv.h>
#include <spm/itemdrv.h>
#include <spm/item_data_ids.h>
#include <evt_cmd.h>

extern "C" {

extern NPCPartDef lbl_80452C48;
void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80204EC4(NPCEntry * npc);

void fn_80204EC4(NPCEntry * npc)
{
    npc->m_Anim.rotation.x = 0.0f;
    npc->m_Anim.rotation.z = 0.0f;
    npc->m_Anim.unknown_0x4c.x = 0.0f;
    npc->m_Anim.scale.x = 1.0f;
    npc->m_Anim.scale.y = 1.0f;
    npc->flag8 |= 8;
    NPCPart * part = npcGetPartById(npc, 1);
    part->hitboxScale.x = lbl_80452C48.hitboxScale.x;
    part->hitboxScale.y = lbl_80452C48.hitboxScale.y;
    part->positionDelta.y = lbl_80452C48.positionDelta.y;
}

s32 fn_80204D7C(EvtEntry * script, bool isFirstCall);
s32 fn_80204DD8(EvtEntry * script, bool isFirstCall);
void fn_802052A8(NPCEntry * npc, NPCPart * part, Vec3 * pos);
s32 fn_802052D0(EvtEntry * script, bool isFirstCall);
void fn_80205344(NPCEntry * npc);
void fn_80205388(NPCEntry * npc);
s32 fn_80205398(EvtEntry * script, bool isFirstCall);

s32 fn_80204D7C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode var = args[0];
    evtSetValue(script, var, abs(evtGetValue(script, var)));
    return EVT_RET_CONTINUE;
}

s32 fn_80204DD8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode result = args[0];
    f32 rotation;
    f32 horizontal, vertical;
    f32 previousHorizontal, previousVertical;
    if (!npc->flippedTo3d)
    {
        rotation = npc->m_Anim.rotation.z;
        horizontal = npc->position.x;
        vertical = npc->position.y;
        previousHorizontal = npc->unknown_0x2bc.x;
        previousVertical = npc->unknown_0x2bc.y;
    }
    else
    {
        rotation = npc->m_Anim.rotation.x;
        horizontal = npc->position.z;
        vertical = npc->position.y;
        previousHorizontal = npc->unknown_0x2bc.z;
        previousVertical = npc->unknown_0x2bc.y;
    }
    horizontal -= previousHorizontal;
    vertical -= previousVertical;
    if ((horizontal == 0.0f && vertical == 0.0f) || npc->unknown_0x40c != NULL)
    {
        evtSetFloat(script, args[1], rotation);
        return EVT_RET_CONTINUE;
    }
    evtSetFloat(script, result,
                !npc->flippedTo3d ? angleABf(horizontal, vertical, 0.0f, 0.0f)
                                  : angleABf(-horizontal, vertical, 0.0f, 0.0f));
    return EVT_RET_CONTINUE;
}

void fn_802052A8(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->flags_398 |= 0x100;
    npc->flag8 &= ~0x800;
    npc->flag46C |= 0x100;
    fn_801CAEE0(npc, part, pos);
}

s32 fn_802052D0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 first = evtGetValue(script, args[0]);
    s32 second = evtGetValue(script, args[1]);
    evtSetValue(script, args[0], abs(first - second));
    return EVT_RET_CONTINUE;
}

void fn_80205344(NPCEntry * npc)
{
    if (npc->unitWork[0] != 0)
    {
        evtDeleteID(npc->unitWork[0]);
        npc->unitWork[0] = 0;
    }
}

void fn_80205388(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
}

s32 fn_80205398(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    script->lw[1] = marioCheck3d();
    return EVT_RET_CONTINUE;
}

s32 fn_80205890(EvtEntry * script, bool isFirstCall);

s32 fn_80205890(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unknown_0x3e4 |= 1;
    return EVT_RET_CONTINUE;
}

s32 fn_802055B4(EvtEntry * script, bool isFirstCall);

// Pick a random displacement toward a boundary on the selected axis.
s32 fn_802055B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 direction = evtGetValue(script, args[0]);
    Vec3 pos = npc->position;
    Vec3 delta = {0.0f, 0.0f, 0.0f};
    switch (direction)
    {
        case 0:
            npc->moveAngle = 270.0f;
            npc->axisMovementUnit = -1;
            delta.x = fabsf(npc->unitWork[2] - pos.x);
            delta.x = frand(delta.x);
            delta.x *= -1.0f;
            break;
        case 1:
            npc->moveAngle = 90.0f;
            npc->axisMovementUnit = 1;
            delta.x = fabsf(npc->unitWork[5] - pos.x);
            delta.x = frand(delta.x);
            break;
        case 2:
            delta.y = fabsf(npc->unitWork[3] - pos.y);
            delta.y = frand(delta.y);
            break;
        case 3:
            delta.y = fabsf(npc->unitWork[6] - pos.y);
            delta.y = frand(delta.y);
            delta.y *= -1.0f;
            break;
        case 4:
            npc->moveAngle = 270.0f;
            npc->axisMovementUnit = -1;
            delta.z = fabsf(npc->unitWork[4] - pos.z);
            delta.z = frand(delta.z);
            // US0 negates y here, leaving the displacement on z positive.
            delta.y *= -1.0f;
            break;
        case 5:
            npc->moveAngle = 90.0f;
            npc->axisMovementUnit = 1;
            delta.z = fabsf(npc->unitWork[7] - pos.z);
            delta.z = frand(delta.z);
            break;
    }
    pos.x += delta.x;
    pos.y += delta.y;
    pos.z += delta.z;
    evtSetFloat(script, args[1], pos.x);
    evtSetFloat(script, args[2], pos.y);
    evtSetFloat(script, args[3], pos.z);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80204F30
// NOT_DECOMPILED fn_802053CC

}
