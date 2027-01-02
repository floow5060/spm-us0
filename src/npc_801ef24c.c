/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/wpadmgr.h>
#include <spm/shadowdrv.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/mario_hit.h>
#include <msl/string.h>
#include <spm/mobjdrv.h>
#include <spm/mario_fairy.h>
#include <spm/mot_fairy_enemy.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/npc_player_range.h>
#include <evt_cmd.h>

extern "C" {

EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBCA4(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801EF24C(NPCPart * part, const char * name);
void fn_801EF3B0(NPCPart * part, Unk param_2);
void fn_801EF3BC(NPCPart * part, Unk param_2);
void fn_801EF3CC(NPCPart * part, Unk param_2);
void fn_801EF3DC(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801EF3E8(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801EF3F4(NPCEntry * npc, NPCPart * part, Vec3 * pos);
s32 fn_801EF400(EvtEntry * script, bool isFirstCall);

// Use the animated group position when valid. Otherwise place the part above its owner.
void fn_801EF24C(NPCPart * part, const char * name)
{
    NPCEntry * npc = part->owner;
    Vec3 * positions;
    s32 poseId = npc->m_Anim.m_nPoseId;
    AnimPose * pose = animPoseGetAnimPosePtr(poseId);
    if (pose != NULL && pose->worldPositionCount > 0 && pose->worldPositions != NULL)
    {
        positions = (Vec3 *) pose->worldPositions->data;
        s32 group = animPoseGetGroupIdxSubname(poseId, name);
        if (group >= 0)
        {
            Vec3 pos;
            pos.x = positions[group].x;
            pos.y = positions[group].y;
            pos.z = positions[group].z;
            part->position = pos;
            part->positionDelta = (Vec3) {0.0f, 0.0f, 0.0f};
            part->m_Anim.pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
            // NaN check
            if (part->position.x == part->position.x && part->position.y == part->position.y &&
                part->position.z == part->position.z)
                return;
        }
    }
    NPCEntry * owner = part->owner;
    part->position.x = owner->position.x;
    part->position.y = owner->position.y;
    part->position.z = owner->position.z;
    part->positionDelta = (Vec3) {0.0f, 20.0f, 0.0f};
    part->m_Anim.pivotPoint.y = npc->m_Anim.pivotPoint.y;
}

void fn_801EF3B0(NPCPart * part, Unk param_2)
{
    (void) param_2;
    fn_801EF24C(part, "lct_face");
}

void fn_801EF3BC(NPCPart * part, Unk param_2)
{
    (void) param_2;
    fn_801EF24C(part, "lct_fist_l");
}

void fn_801EF3CC(NPCPart * part, Unk param_2)
{
    (void) param_2;
    fn_801EF24C(part, "lct_fist_r");
}

void fn_801EF3DC(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->m_Anim.rotation.y = 0.0f;
    fn_801CAEE0(npc, part, pos);
}

void fn_801EF3E8(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->m_Anim.rotation.y = 0.0f;
    fn_801CB814(npc, part, pos);
}

void fn_801EF3F4(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->m_Anim.rotation.y = 0.0f;
    fn_801CBCA4(npc, part, pos);
}

// Turns on the world positions that fn_801EF24C needs
s32 fn_801EF400(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    animPoseWorldPositionEvalOn(((NPCEntry *) script->ownerNPC)->m_Anim.m_nPoseId);
    return EVT_RET_CONTINUE;
}

EffEntry * fn_8024ECDC(s32 type, f32 x, f32 y, f32 z, f32 scale);
s32 fn_801EFB9C(EvtEntry * script, bool isFirstCall);
s32 fn_801F0D34(EvtEntry * script, bool isFirstCall);
s32 fn_801F1184(EvtEntry * script, bool isFirstCall);
s32 fn_801F1294(EvtEntry * script, bool isFirstCall);
s32 fn_801F16B4(EvtEntry * script, bool isFirstCall);
s32 fn_801F1778(EvtEntry * script, bool isFirstCall);

// Waits for 4.5 seconds or until a button is pressed
s32 fn_801EFB9C(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
        script->tempF[0] = 0.0f;
    script->tempF[0] += npc->deltaSeconds;
    if (script->tempF[0] >= 4.5f)
        return EVT_RET_CONTINUE;
    return wpadGetButtonsPressed(0) ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

// Puts the player in line with the NPC, in depth in 2D and along the x-axis in 3D
s32 fn_801F0D34(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (!marioCheck3d())
        mario->position.z = npc->position.z;
    else
        mario->position.x = npc->position.x;
    return EVT_RET_CONTINUE;
}

// Holds the player in the left fist of the NPC. Never ends by itself.
s32 fn_801F1184(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    s32 poseId = npc->m_Anim.m_nPoseId;
    AnimPose * pose = animPoseGetAnimPosePtr(poseId);
    if (pose != NULL && pose->worldPositionCount > 0 && pose->worldPositions != NULL)
    {
        Vec3 * positions = (Vec3 *) pose->worldPositions->data;
        s32 group = animPoseGetGroupIdxSubname(poseId, "lct_fist_l");
        if (group >= 0)
        {
            Vec3 fist;
            fist.x = positions[group].x;
            fist.y = positions[group].y;
            fist.z = positions[group].z;
            mario->position = fist;
            f32 angle = reviseAngle(
                90.0f - angleABf(npc->position.x, npc->position.z, fist.x, fist.z));
            mario->dispDirectionCurrent = mario->dispDirectionTarget = 0.0f;
            mario->axisRotation.y = angle;
            if (npc->unitWork[2] <= 1)
                mario->axisRotation.z = 0.0f;
            else
                mario->axisRotation.z = -90.0f;
            return EVT_RET_BLOCK_WEAK;
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

// Moves the owner between the fists of the NPC in unitWork[0]
s32 fn_801F1294(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * owner = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original doesn't use the result
    NPCEntry * npc = npcIdToPtr(owner->unitWork[0]);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    s32 poseId = npc->m_Anim.m_nPoseId;
    AnimPose * pose = animPoseGetAnimPosePtr(poseId);
    if (pose != NULL && pose->worldPositionCount > 0 && pose->worldPositions != NULL)
    {
        Vec3 * positions = (Vec3 *) pose->worldPositions->data;
        s32 group = animPoseGetGroupIdxSubname(poseId, "lct_fist_l");
        if (group >= 0)
        {
            Vec3 fist;
            fist.x = positions[group].x;
            fist.y = positions[group].y;
            fist.z = positions[group].z;
            owner->position = fist;
            group = animPoseGetGroupIdxSubname(poseId, "lct_fist_r");
            if (group >= 0)
            {
                fist.x = positions[group].x;
                fist.y = positions[group].y;
                fist.z = positions[group].z;
                owner->position.x = (owner->position.x + fist.x) / 2.0f;
                owner->position.y = (owner->position.y + fist.y) / 2.0f;
                owner->position.z = (owner->position.z + fist.z) / 2.0f;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

// Turns the "ddtas_pose" effect in the variable on or off
s32 fn_801F16B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EffEntry * effect;
    EvtScriptCode var = args[0];
    effect = (EffEntry *) evtGetValue(script, var);
    s32 enable = evtGetValue(script, args[1]);
    f32 scale = npc->m_Anim.scale.x;
    if (enable)
    {
        effect = fn_8024ECDC(0, npc->position.x, npc->position.y + 35.0f * scale,
                             npc->position.z - 5.0f, scale);
        evtSetValue(script, var, (s32) effect);
    }
    else
    {
        effSoftDelete(effect);
        evtSetValue(script, var, 0);
    }
    return EVT_RET_CONTINUE;
}

// Draws a shadow at a position in every frame. Never ends by itself.
s32 fn_801F1778(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    shadowEntry(x, y, z, 37.0f);
    return EVT_RET_BLOCK_WEAK;
}


s32 fn_801EF46C(EvtEntry * script, bool isFirstCall);
s32 fn_801F0D90(EvtEntry * script, bool isFirstCall);
s32 fn_801F13D4(EvtEntry * script, bool isFirstCall);
void fn_801F1474(NPCEntry * npc);
s32 fn_801F1530(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart);
s32 fn_801F1604(EvtEntry * script, bool isFirstCall);

// Returns whether the player is close enough to the NPC and can be hit
s32 fn_801EF46C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    BOOL hit = false;
    MarioWork * mario = marioGetPtr();
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, result, 0);
    if (npc->timerElapsed[2] < npc->timerDuration[2])
        return EVT_RET_CONTINUE;

    Vec3 marioPos;
    marioPos.x = mario->position.x;
    marioPos.y = mario->position.y;
    marioPos.z = mario->position.z;
    marioPos.y += 0.5f * fn_80130E40();
    Vec3 npcPos;
    npcPos.x = npc->position.x;
    npcPos.y = npc->position.y;
    npcPos.z = npc->position.z;
    npcPos.y += 0.5f * fn_801C2834(npc);

    if (mario->invincibilityTimer <= 0.0f &&
        fabsf(marioPos.y - npcPos.y) <
            30.0f + (0.5f * fn_80130E40() + 0.5f * fn_801C2834(npc)))
    {
        if (camGetPtr(CAM_ID_3D)->projectionType != GX_ORTHOGRAPHIC)
        {
            if (fabsf(marioPos.z - npcPos.z) <
                    50.0f + (0.5f * fn_80130D24() + 0.5f * fn_801C2824(npc)) &&
                fabsf(marioPos.x - npcPos.x) <
                    0.4f * fn_80130D24() + 0.4f * fn_801C2844(npc))
                hit = true;
        }
        else
        {
            if (fabsf(marioPos.x - npcPos.x) <
                50.0f + (0.5f * fn_80130D24() + 0.5f * fn_801C2824(npc)))
                hit = true;
        }
    }
    if (hit)
        evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

// Creates a child NPC at the position of the NPC and starts its script when it is ready
s32 fn_801F0D90(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 templateId = evtGetValue(script, args[0]);
    EvtScriptCode result = args[1];
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        MiscSetupDataV6 setup;
        memset(&setup, 0, sizeof(setup));
        setup.unknown_0x04 = 4000;
        setup.unknown_0x08 = 4000;
        setup.unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup.unknown_0x54 = (Unk) npc->flippedTo3d;
        setup.unknown_0x58 = 0xffffff;
        setup.gravityRotation = npc->gravRotation;
        NPCEntry * child = npcEntryFromSetupEnemy(0, &pos, templateId, &setup);
        script->tempS[0] = (s32) child;
        child->flippedTo3d = npc->flippedTo3d;
        child->axisMovementUnit = npc->axisMovementUnit;
        fn_801C90E4(child);
        npcFinishFlipInstant(child);
        child->unitWork[0] = npc->id;
        script->tempS[1] = child->onSpawnEvtId;
    }
    NPCEntry * child = (NPCEntry *) script->tempS[0];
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
        evtSetValue(script, result, child->id);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Changes the height of the main hitbox
s32 fn_801F13D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    NPCPart * part = npcGetPartById((NPCEntry *) script->ownerNPC, 1);
    switch (type)
    {
        case 2:
            part->positionDelta.y = 24.0f;
            part->hitboxScale.y = 36.0f;
            break;
        case 1:
            part->positionDelta.y = 20.0f;
            part->hitboxScale.y = 40.0f;
            break;
        default:
            part->positionDelta.y = 0.0f;
            part->hitboxScale.y = 60.0f;
            break;
    }
    return EVT_RET_CONTINUE;
}

// Stops the sounds and the effect of the NPC and resets its animation speed and rotation
void fn_801F1474(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    animPoseSetLocalTimeRate(npc->m_Anim.m_nPoseId, 1.0f);
    if (part->work[0] != -1)
    {
        spsndSFXOff(part->work[0]);
        part->work[0] = -1;
    }
    if (part->work[1] != -1)
    {
        spsndSFXOff(part->work[1]);
        part->work[1] = -1;
    }
    if (part->work[2] != -1)
    {
        spsndSFXOff(part->work[2]);
        part->work[2] = -1;
    }
    if (part->work[3] != 0)
    {
        effDelete((EffEntry *) part->work[3]);
        part->work[3] = 0;
    }
    part->work[4] = 0;
    part->work[5] = 0;
    npc->m_Anim.rotation.y = 0.0f;
}

s32 fn_801F1530(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart)
{
    *target = npc;
    *targetPart = part;
    if (npc->moveMode != NPC_MOVE_WALK)
        return 2;
    if (npc->unitWork[1] == 5 && (part->id == 3 || part->id == 4 || part->id == 5))
        return -1;
    if (npc->unitWork[1] == 3 && npc->tribeId != NPC_OCHUNKS_STG1)
        return -1;
    NPCPart * mainPart = npcGetPartById(npc, 1);
    if (mainPart->work[4] && !mainPart->work[5] && irand(99) < mainPart->work[6])
    {
        mainPart->work[5] = 1;
        return -1;
    }
    return 2;
}

// Shows an effect at part 6 every work[1] milliseconds while work[0] is set. Never ends by itself.
s32 fn_801F1604(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 6);
    if (part->work[0] == 0)
        return EVT_RET_BLOCK_WEAK;
    part->work[2] += (s32) (1000.0f * npc->deltaSeconds);
    if (part->work[2] >= part->work[1])
    {
        part->work[2] -= part->work[1];
        Vec3 pos;
        fn_801B3F84(part, &pos);
        fn_800C7B40(27, pos.x, pos.y, pos.z, 2.0f * npc->m_Anim.scale.x);
    }
    return EVT_RET_BLOCK_WEAK;
}

void fn_801EF42C(NPCEntry * npc);

void fn_801EF42C(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 6);
    evtDeleteID(part->work[3]);
    part->work[3] = -1;
}

bool fn_8014A104();
f32 fn_8014F85C();
s32 fn_801EF688(EvtEntry * script, bool isFirstCall);

s32 fn_801EF688(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtVar out = args[0];
    MarioWork * mario = marioGetPtr();
    evtSetValue(script, out, 0);
    if (!npc->flippedTo3d && marioCheck3d())
        return EVT_RET_CONTINUE;
    if (npc->flippedTo3d == 1 && !marioCheck3d())
        return EVT_RET_CONTINUE;
    if (!fn_8014A104())
        return EVT_RET_CONTINUE;

    f32 angle, direction;
    if (!camCheck3d(mario->camId))
    {
        if (fabsf(compAngle(90.0f, camGetPtr(mario->camId)->targetAngle)) < 40.0 ||
            fabsf(compAngle(270.0f, camGetPtr(mario->camId)->targetAngle)) < 40.0)
            angle = reviseAngle(angleABf(0.0f, mario->position.z, 0.0f, npc->position.z));
        else
            angle = reviseAngle(angleABf(mario->position.x, 0.0f, npc->position.x, 0.0f));
        direction = reviseAngle(fn_8014F85C());
    }
    else
    {
        angle = reviseAngle(angleABf(mario->position.x, mario->position.z,
                                     npc->position.x, npc->position.z));
        direction = reviseAngle(fn_8014F85C());
    }
    if (fabsf(compAngle(angle, direction)) >= 45.0f)
        return EVT_RET_CONTINUE;

    Vec3 pos;
    pos.x = mario->position.x;
    pos.y = mario->position.y;
    pos.z = mario->position.z;
    s32 sign = compAngle(fn_80126410(), 0.0f) < 90.0f ? -1 : 1;
    f32 width = 80.0f;
    f32 depth = 40.0f;
    if (!marioCheck3d())
        pos.x += 70.0f * sign;
    else
        pos.z += 70.0f * sign;
    // A direction match gives result 2. Only overlapping bounds change it to 1.
    evtSetValue(script, out, 2);
    return checkPlayerRange(script, out, npc, pos, width, depth, 0.6f);
}
// NOT_DECOMPILED fn_801EFA48
EffEntry * fn_80099AD0(f32 x, f32 y, f32 z);
void fn_80099C44(EffEntry * entry, s32 evtId, const char * name);
void fn_80099DF8(EffEntry * entry, f32 scale);
s32 fn_801EFC0C(EvtEntry * script, bool isFirstCall);

s32 fn_801EFC0C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    NPCPart * part = npcGetPartById(npc, 1);
    EffEntry * effect = fn_80099AD0(x, y, z);
    fn_80099C44(effect, -1, npc->name);
    if (fn_801C258C(npc, 23) == 3)
        fn_80099DF8(effect, 1.5f);
    part->work[3] = (s32) effect;
    return EVT_RET_CONTINUE;
}
// NOT_DECOMPILED fn_801EFD00
// NOT_DECOMPILED fn_801EFF50
// NOT_DECOMPILED fn_801F0A14
// NOT_DECOMPILED fn_801F0F0C

}
