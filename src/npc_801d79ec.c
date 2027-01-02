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
static inline void growProjectile(NPCEntry * npc, f32 distance)
{
    s32 progress = (s32) distance;
    npc->m_Anim.scale.x = intplGetValue(INTPL_MODE_LINEAR, 0.0f, 0.2f, progress, 30);
    npc->m_Anim.scale.y = intplGetValue(INTPL_MODE_LINEAR, 0.0f, 0.5f, progress, 30);
}

s32 fn_801D8790(EvtEntry * script, bool isFirstCall);

s32 fn_801D8790(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 1);
    if (npc->unitWork[8] == 0)
    {
        npc->timerDuration[0] = 0.2f;
        npc->timerElapsed[0] = 0.0f;
        part->hitFlags |= 0x80000000;
        npc->timerDuration[1] = 1.0f;
        npc->timerElapsed[1] = 0.0f;
        npc->jumpStart.x = 0.0f;
        npc->jumpStart.y = 0.0f;
        npc->jumpStart.z = 0.0f;
        npc->m_Anim.scale.x = 0.0f;
        npc->m_Anim.scale.y = 0.0f;
        npc->m_Anim.scale.z = 1.0f;
        npc->unitWork[8] = 100;
    }
    if (npc->unitWork[8] == 10)
    {
        npc->timerDuration[0] = 0.5f;
        npc->timerElapsed[0] = 0.0f;
        part->flag2c |= 6;
        npc->unitWork[8] = 11;
    }
    if (npc->unitWork[8] == 11)
    {
        npc->m_Anim.color.a = (u8) intplGetValue(INTPL_MODE_LINEAR, 255.0f, 0.0f,
                                                (s32) (1000.0f * npc->timerElapsed[0]),
                                                (s32) (1000.0f * npc->timerDuration[0]));
        if (npc->m_Anim.color.a == 0)
            npc->flag8 |= 0x80000000;
        return EVT_RET_BLOCK_WEAK;
    }

    npc->moveSpeed = 100.0f;
    if (npc->tribeId == NPC_BEEPBOXER_PROJ)
        npc->moveSpeed = 125.0f;
    if (npc->tribeId == NPC_BLASTBOXER_PROJ)
        npc->moveSpeed = 150.0f;
    if (npc->tribeId == NPC_DARK_BOOMBOXER_PROJ)
        npc->moveSpeed = 175.0f;
    npc->moveAngle = npc->projectile.angleX;
    if (npc->timerDuration[0] <= npc->timerElapsed[0])
        part->hitFlags &= ~0x80000000;

    // The projectile uses jumpStart to accumulate displacement from its spawn point.
    f32 distance;
    if (!npc->flippedTo3d)
    {
        npc->moveDelta.x = npc->deltaSeconds * (npc->moveSpeed * sinf(DEG_TO_RAD(npc->moveAngle)));
        npc->moveDelta.y = npc->deltaSeconds * (npc->moveSpeed * -cosf(DEG_TO_RAD(npc->moveAngle)));
        npc->moveDelta.z = 0.0f;
        distance = distABf(0.0f, 0.0f, npc->jumpStart.x, npc->jumpStart.y);
    }
    else
    {
        npc->moveDelta.x = 0.0f;
        npc->moveDelta.y = npc->deltaSeconds * (npc->moveSpeed * cosf(DEG_TO_RAD(npc->moveAngle)));
        npc->moveDelta.z = npc->deltaSeconds * (npc->moveSpeed * sinf(DEG_TO_RAD(npc->moveAngle)));
        distance = distABf(0.0f, 0.0f, npc->jumpStart.x, npc->jumpStart.z);
    }
    npc->jumpStart.x += npc->moveDelta.x;
    npc->jumpStart.y += npc->moveDelta.y;
    npc->jumpStart.z += npc->moveDelta.z;

    if (distance <= 30.0f)
    {
        growProjectile(npc, distance);
    }
    else
    {
        s32 progress = distance >= 300.0f ? 300 : (s32) distance;
        s32 shrink = progress >= 250 ? progress - 250 : 0;
        s32 fade = progress >= 230 ? progress - 230 : 0;
        npc->m_Anim.scale.x = intplGetValue(INTPL_MODE_LINEAR, 0.2f, 0.0f, shrink, 50);
        npc->m_Anim.scale.y = intplGetValue(INTPL_MODE_LINEAR, 0.5f, 1.0f, progress, 300);
        npc->m_Anim.color.a = (u8) intplGetValue(INTPL_MODE_LINEAR, 255.0f, 0.0f, fade, 70);
        if (npc->m_Anim.color.a < 255)
            part->flag2c |= 6;
    }
    if (distance >= 300.0f)
        npc->flag8 |= 0x80000000;
    part->hitboxScale.x = 6.0f * (npc->m_Anim.scale.x / 0.2f);
    part->hitboxScale.y = 26.0f * npc->m_Anim.scale.y;
    part->hitboxScale.z = 18.0f * npc->m_Anim.scale.z;
    return EVT_RET_BLOCK_WEAK;
}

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

s32 fn_801D82E4(EvtEntry * script, bool isFirstCall);

s32 fn_801D82E4(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 slot = evtGetValue(script, args[0]);
    s32 angle = evtGetValue(script, args[1]);
    NPCEntry * child;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    Mtx34 rotation;
    Vec3 pos, offset;

    PSMTXRotRad(DEG_TO_RAD(npc->gravRotation), rotation, 'z');
    if (isFirstCall)
    {
        if (!npc->flippedTo3d)
        {
            offset.x = npc->axisMovementUnit * 10;
            offset.z = 3.0f;
        }
        else
        {
            offset.z = npc->axisMovementUnit * 10;
            offset.x = 3.0f;
        }
        offset.y = 30.0f;
        PSMTXMultVecSR(rotation, &offset, &offset);
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;
        memset(&data, 0, sizeof(data));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (Unk) -1;
        setup->unknown_0x54 = (Unk) npc->flippedTo3d;
        setup->unknown_0x58 = 4;
        s32 templateId;
        if (npc->tribeId == NPC_BOOMBOXER)
            templateId = 158;
        else if (npc->tribeId == NPC_BEEPBOXER)
            templateId = 275;
        else if (npc->tribeId == NPC_GREEN_BOOMBOXER)
            templateId = 277;
        else if (npc->tribeId == NPC_DARK_BOOMBOXER)
            templateId = 374;
        else
            templateId = 295;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        script->tempS[0] = (s32) child;
        // The projectile IDs (boomboxer.ids) start at unitWork[2].
        s32 idIndex = slot + 2;
        child->projectile.direction = angle;
        npc->unitWork[idIndex] = child->id;
        child->projectile.angleX = angle - 90;
        script->tempS[1] = child->onSpawnEvtId;
    }
    child = (NPCEntry *) script->tempS[0];
    if (script->tempS[1] != 0)
    {
        if (evtCheckID(script->tempS[1]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[1] = 0;
    }
    if (script->tempS[1] == 0)
    {
        EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
        entry->ownerNPC = child;
        child->unkEvtId = entry->id;
        child->elapsedTicks = 0;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
