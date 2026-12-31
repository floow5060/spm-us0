/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/gx.h>
#include <wii/os/OSTime.h>
#include <msl/string.h>
#include <spm/hitdrv.h>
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

// TEV indices passed to the pose draw callback.
typedef struct
{
/* 0x00 */ u32 unknown_0x00[4];
/* 0x10 */ s32 stage;
/* 0x14 */ s32 texMap;
/* 0x18 */ s32 texCoord;
/* 0x1C */ u32 unknown_0x1c;
} NpcDrawParams;
SIZE_ASSERT(NpcDrawParams, 0x20)

extern NPCTribeAnimDef lbl_803F5BD0[7];
extern NPCTribeAnimDef lbl_803F5C08[2];

s32 fn_801D800C(EvtEntry * script, bool isFirstCall);
s32 fn_801D808C(EvtEntry * script, bool isFirstCall);
void fn_801D85C8(NpcDrawParams * draw, void * param);
s32 fn_801D875C(EvtEntry * script, bool isFirstCall);
void fn_801D8BF4(NPCEntry * npc);
s32 fn_801D8C1C(EvtEntry * script, bool isFirstCall);

// Returns whether at least one of the NPCs in the projectile list still exists
s32 fn_801D800C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    s32 result = 0;
    for (s32 i = 0; i < npc->boomboxer.count; i++)
    {
        if (npcIdToPtr(npc->boomboxer.ids[i]) != NULL)
        {
            result = 1;
            break;
        }
    }
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

static inline void setCheckRange(NPCEntry * npc)
{
    if (!npc->flippedTo3d)
    {
        npc->unknown_0x55c.x = npc->unknown_0x550.x = 150.0f;
        npc->unknown_0x55c.y = npc->unknown_0x550.y = 75.0f;
        npc->unknown_0x55c.z = npc->unknown_0x550.z = 20.0f;
    }
    else
    {
        npc->unknown_0x55c.x = npc->unknown_0x550.x = 20.0f;
        npc->unknown_0x55c.y = npc->unknown_0x550.y = 75.0f;
        npc->unknown_0x55c.z = npc->unknown_0x550.z = 150.0f;
    }
}

s32 fn_801D808C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    setCheckRange(npc);
    animPoseWorldPositionEvalOn(npc->m_Anim.m_nPoseId);
    return EVT_RET_CONTINUE;
}

// Draws the model in one color that changes between white and black on a 240 ms cycle
void fn_801D85C8(NpcDrawParams * draw, void * param)
{
    (void) param;
    GXTevStageID stage = (GXTevStageID) draw->stage;
    GXTexMapID texMap = (GXTexMapID) draw->texMap;
    GXTexCoordID texCoord = (GXTexCoordID) draw->texCoord;
    GXSetTevOrder(stage, texCoord, texMap, GX_COLOR_NULL);
    GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(stage, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevAlphaIn(stage, GX_CA_APREV, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    if (OSTicksToMilliseconds(OSGetTime()) % 240 > 120)
        GXSetTevColor(GX_TEVREG0, (GXColor) {255, 255, 255, 255});
    else
        GXSetTevColor(GX_TEVREG0, (GXColor) {0, 0, 0, 255});
    draw->texCoord = texCoord + 1;
    draw->stage = stage + 1;
    draw->texMap = texMap + 1;
}

// Turns on the flashing of the NPC
s32 fn_801D875C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    animPoseSetDispCallback2(npc->m_Anim.m_nPoseId, (void *) fn_801D85C8, npc);
    return EVT_RET_CONTINUE;
}

// Selects the animations by the lowest two bits of flag10
void fn_801D8BF4(NPCEntry * npc)
{
    npc->m_Anim.tribeAnims = lbl_803F5BD0;
    if (npc->flag10 & 3)
        npc->m_Anim.tribeAnims = lbl_803F5C08;
}

s32 fn_801D8C1C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_801D8BF4((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801D7A8C

// NOT_DECOMPILED fn_801D85C4
// NOT_DECOMPILED fn_801D8790

void fn_801D79EC(NPCEntry * npc);

void fn_801D79EC(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 2);
    npc->flag8 &= ~0x800;
    part->m_Anim.rotation.x = 0.0f;
    part->m_Anim.rotation.z = 0.0f;
    setCheckRange(npc);
}

BOOL fn_801BBC0C(HitCheckQuery * query, HitObj * hit);
static inline f32 clampTilt(f32 angle)
{
    if (angle > 20.0f)
        angle = 20.0f;
    else if (angle < -20.0f)
        angle = -20.0f;
    return angle;
}

s32 fn_801D7C04(EvtEntry * script, bool isFirstCall);
s32 fn_801D7E14(EvtEntry * script, bool isFirstCall);
s32 fn_801D7E38(EvtEntry * script, bool isFirstCall);
s32 fn_801D8110(EvtEntry * script, bool isFirstCall);

// NOT_DECOMPILED fn_801D7A90

s32 fn_801D7C04(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    Vec3 delta;
    delta.x = evtGetValue(script, args[0]);
    delta.y = evtGetValue(script, args[1]);
    delta.z = evtGetValue(script, args[2]);

    Mtx34 rotation;
    PSMTXRotRad(DEG_TO_RAD(npc->gravRotation), rotation, 'z');
    PSMTXMultVecSR(rotation, &delta, &delta);

    HitCheckQuery query;
    query.targetPos.x = npc->position.x + delta.x;
    query.targetPos.y = npc->position.y + delta.y;
    query.targetPos.z = npc->position.z + delta.z;
    query.targetDistance = 5.0f;
    query.targetDir = (Vec3) {0.0f, 0.0f, 0.0f};
    query.userWork = npc;
    if (npc->gravRotation == 0.0f)
    {
        query.targetPos.y += 1.0f;
        query.targetDir.y -= 1.0f;
    }
    else if (npc->gravRotation == 180.0f)
    {
        query.targetPos.y -= 1.0f;
        query.targetDir.y += 1.0f;
    }
    else if (npc->gravRotation == 90.0f)
    {
        query.targetPos.x -= 1.0f;
        query.targetDir.x += 1.0f;
    }
    else if (npc->gravRotation == 270.0f)
    {
        query.targetPos.x += 1.0f;
        query.targetDir.x -= 1.0f;
    }

    if (hitCheckVecFilter(&query, fn_801BBC0C) != NULL)
        evtSetValue(script, args[3], 0);
    else
        evtSetValue(script, args[3], 1);
    return EVT_RET_CONTINUE;
}

s32 fn_801D7E14(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->boomboxer.origin.x = npc->position.x;
    npc->boomboxer.origin.y = npc->position.y;
    npc->boomboxer.origin.z = npc->position.z;
    return EVT_RET_CONTINUE;
}

s32 fn_801D7E38(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 x = evtGetValue(script, args[0]);
    f32 y = evtGetValue(script, args[1]);
    f32 z = evtGetValue(script, args[2]);

    Mtx34 rotation;
    Vec3 delta;
    delta.x = npc->position.x - npc->boomboxer.origin.x;
    delta.y = npc->position.y - npc->boomboxer.origin.y;
    delta.z = npc->position.z - npc->boomboxer.origin.z;
    PSMTXRotRad(DEG_TO_RAD(-npc->gravRotation), rotation, 'z');
    PSMTXMultVecSR(rotation, &delta, &delta);
    delta.x = x - delta.x;
    delta.y = y - delta.y;
    delta.z = z - delta.z;

    if (!npc->flippedTo3d)
    {
        if (1.0f < fabsf(delta.x))
        {
            if (delta.x <= 0.0f)
                npc->axisMovementUnit = 1;
            else
                npc->axisMovementUnit = -1;
        }
    }
    else
    {
        if (1.0f < fabsf(delta.z))
        {
            if (delta.z <= 0.0f)
                npc->axisMovementUnit = 1;
            else
                npc->axisMovementUnit = -1;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801D8110(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    NPCPart * part = npcGetPartById(npc, 2);
    f32 rotationX, rotationZ;
    f32 * rotation;
    f32 base, angle, sign, result;
    if (!npc->flippedTo3d)
    {
        angle = angleABf(npc->position.x, npc->position.y, mario->position.x, mario->position.y);
        sign = 1.0f;
        rotation = &rotationZ;
    }
    else
    {
        angle = angleABf(npc->position.z, npc->position.y, mario->position.z, mario->position.y);
        sign = -1.0f;
        rotation = &rotationX;
    }
    rotationZ = 0.0f;
    rotationX = 0.0f;

    base = 90.0f + npc->gravRotation;
    if (90.0f < fabsf(compAngle(base, angle)))
    {
        result = clampTilt(compAngle(180.0f + base, angle));
        result *= sign;
        *rotation = result;
        npc->axisMovementUnit = -1;
    }
    else
    {
        result = clampTilt(compAngle(base, angle));
        result *= sign;
        *rotation = result;
        result += 180.0f;
        npc->axisMovementUnit = 1;
    }
    part->m_Anim.pivotPoint.y = 20.0f;
    part->m_Anim.rotation.x = rotationX;
    part->m_Anim.rotation.z = rotationZ;
    evtSetValue(script, args[0], (s32) reviseAngle(result + npc->gravRotation));
    return EVT_RET_CONTINUE;
}

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
void fn_801D8570(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801D857C(NPCEntry * npc);
void fn_801D8580(NPCEntry * npc);

void fn_801D8570(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->unitWork[8] = 10;
    fn_801CAEE0(npc, part, pos);
}

void fn_801D857C(NPCEntry * npc)
{
    fn_801CB16C(npc);
}

void fn_801D8580(NPCEntry * npc)
{
    npc->projectile.angleX = reviseAngle(180.0f + npc->projectile.angleX);
    npc->moveMode = (NPCMoveMode) 12;
}

// NOT_DECOMPILED fn_801D82E4

}
