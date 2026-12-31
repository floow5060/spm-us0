/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/item_data_ids.h>
#include <spm/itemdrv.h>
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

void fn_801C7B60(NPCEntry * npc);
s32 fn_801F58D8(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);
s32 fn_801F5918(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);
s32 fn_801F5958(EvtEntry * script, bool isFirstCall);
s32 fn_801F5980(EvtEntry * script, bool isFirstCall);
s32 fn_801F5AC8(EvtEntry * script, bool isFirstCall);
s32 fn_801F5B00(EvtEntry * script, bool isFirstCall);
s32 fn_801F5BD0(EvtEntry * script, bool isFirstCall);

s32 fn_801F5C88(EvtEntry * script, bool isFirstCall);
s32 fn_801F5DA4(EvtEntry * script, bool isFirstCall);

s32 fn_801F58D8(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) damageType;
    (void) flags;
    NPCEntry * npc = part->owner;
    if (power <= 0)
    {
        switch (originalDamageType)
        {
            case 28:
            case 29:
                if (npc->moveMode == NPC_MOVE_WALK ||
                    npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE)
                    return 1;
                break;
        }
    }
    return 4;
}

// Same as fn_801F58D8
s32 fn_801F5918(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) damageType;
    (void) flags;
    NPCEntry * npc = part->owner;
    if (power <= 0)
    {
        switch (originalDamageType)
        {
            case 28:
            case 29:
                if (npc->moveMode == NPC_MOVE_WALK ||
                    npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE)
                    return 1;
                break;
        }
    }
    return 4;
}

s32 fn_801F5958(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_801C7B60((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

// Moves the point in args 0 and 1 (x, z) by a distance in the direction of an angle in degrees
s32 fn_801F5980(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode zVar;
    EvtScriptCode xVar = args[0];
    zVar = args[1];
    f32 angle = evtGetFloat(script, args[2]);
    f32 distance = evtGetFloat(script, args[3]);
    if (!npc->flippedTo3d)
    {
        f32 x = evtGetFloat(script, xVar);
        x += angle < 180.0f ? distance : -distance;
        evtSetFloat(script, xVar, x);
    }
    else
    {
        f32 x = evtGetFloat(script, xVar);
        f32 z = evtGetFloat(script, zVar);
        angle = DEG_TO_RAD(angle);
        x += distance * sinf(angle);
        z -= distance * cosf(angle);
        evtSetFloat(script, xVar, x);
        evtSetFloat(script, zVar, z);
    }
    return EVT_RET_CONTINUE;
}

// Returns whether flag46C 0x20 is set
s32 fn_801F5AC8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], (npc->flag46C & 0x20) != 0);
    return EVT_RET_CONTINUE;
}

// Drops a gold bar that falls in the direction of the NPC's gravity
s32 fn_801F5B00(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 itemId = npc->tribeId == NPC_KINKAI ? ITEM_ID_USE_KINKAI_100 : ITEM_ID_USE_KINKAI_300;
    ItemEntry * item = itemEntry(NULL, itemId, 0, npc->position.x, npc->position.y,
                                 npc->position.z, NULL, 0);
    if (npc->gravRotation == 0.0f)
        item->flags |= ITEM_FLAG_GRAV_DOWN;
    else if (npc->gravRotation == 90.0f)
        item->flags |= ITEM_FLAG_GRAV_RIGHT;
    else if (npc->gravRotation == 180.0f)
        item->flags |= ITEM_FLAG_GRAV_UP;
    else if (npc->gravRotation == 270.0f)
        item->flags |= ITEM_FLAG_GRAV_LEFT;
    return EVT_RET_CONTINUE;
}

static inline void getModelBounds(NPCEntry * npc, Vec3 * min, Vec3 * max)
{
    AnimPoseData * data = animPoseGetAnimBaseDataPtr(npc->m_Anim.m_nPoseId);
    *min = (Vec3) {data->bboxMin[0], data->bboxMin[1], data->bboxMin[2]};
    *max = (Vec3) {data->bboxMax[0], data->bboxMax[1], data->bboxMax[2]};
}

// Returns half the height of the model
s32 fn_801F5BD0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    Vec3 max, min;
    getModelBounds(npc, &min, &max);
    evtSetFloat(script, args[0], npc->m_Anim.unknown_0xac.y * fabsf(max.y - min.y) * 0.5f);
    return EVT_RET_CONTINUE;
}

// Rolls the NPC like a wheel by the distance it has moved. Never ends by itself.
s32 fn_801F5C88(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
    {
        Vec3 max, min;
        getModelBounds(npc, &min, &max);
        f32 radius = npc->m_Anim.unknown_0xac.y * fabsf(max.y - min.y) * 0.5f;
        script->tempF[0] = npc->position.x;
        script->tempF[1] = npc->position.y;
        script->tempF[2] = npc->position.z;
        script->tempF[3] = radius;
    }
    f32 distance = distABf(script->tempF[0], script->tempF[1], npc->position.x, npc->position.y);
    npc->m_Anim.rotation.z += distance * 360.0f / (script->tempF[3] * PIx2);
    npc->m_Anim.rotation.z = reviseAngle(npc->m_Anim.rotation.z);
    script->tempF[0] = npc->position.x;
    script->tempF[1] = npc->position.y;
    script->tempF[2] = npc->position.z;
    return EVT_RET_BLOCK_WEAK;
}

// Plays a rolling sound for the size of the NPC every 50 units. Never ends by itself.
s32 fn_801F5DA4(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
    {
        script->tempF[0] = npc->position.x;
        script->tempF[1] = npc->position.y;
    }
    if (distABf(script->tempF[0], script->tempF[1], npc->position.x, npc->position.y) > 50.0)
    {
        script->tempF[0] = npc->position.x;
        script->tempF[1] = npc->position.y;
        if (npc->m_Anim.unknown_0xac.y < 0.35f)
            spsndSFXOn_3D("SFX_E_GORON_MOVE1S", &npc->position);
        else if (npc->m_Anim.unknown_0xac.y < 0.425f)
            spsndSFXOn_3D("SFX_E_GORON_MOVE1", &npc->position);
        else
            spsndSFXOn_3D("SFX_E_GORON_MOVE1L", &npc->position);
    }
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_801F5678

}
