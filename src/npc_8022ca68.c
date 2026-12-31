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

#include <spm/npc_8022ca68.h>

extern "C" {

EffEntry * fn_800C659C(s32 type, f32 x, f32 y, f32 z, f32 scale, s32 duration);
s32 fn_8022D13C(EvtEntry * script, bool isFirstCall);
s32 fn_8022D32C(EvtEntry * script, bool isFirstCall);
s32 fn_8022DA18(EvtEntry * script, bool isFirstCall);

s32 fn_8022CA68(EvtEntry * script, bool isFirstCall);

static inline void setPartBox(NPCPart * part, f32 scale, f32 x, f32 y, f32 width, f32 height)
{
    part->positionDelta.x = x * scale;
    part->positionDelta.y = y * scale;
    part->hitboxScale.x = width * scale;
    part->hitboxScale.y = height * scale;
}

// Changes the box of part 7 over 99 frames (at 60 per second), then sets its normal box
s32 fn_8022CA68(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part7 = npcGetPartById(npc, 7);
    f32 scale = 1.0f;
    if (part7 == NULL)
        return EVT_RET_CONTINUE;
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part11 = npcGetPartById(npc, 11);
    part11->flag2c |= 6;
    if (part1->hitFlags & 4)
        part11->hitFlags |= 4;
    part11->unknown_0x4c = part1->unknown_0x4c;

    if (isFirstCall)
        script->tempF[0] = 0.0f;
    if (npc->deltaSeconds > 0.0f)
        script->tempF[0] += npc->deltaSeconds;
    if (script->tempF[0] < 17.0f / 60.0f)
    {
        setPartBox(part7, scale, -3.25f, 11.5f, 64.5f, 57.5f);
        part7->mode = 2;
    }
    else if (script->tempF[0] < 32.0f / 60.0f)
    {
        setPartBox(part7, scale, -17.0f, 15.5f, 37.0f, 35.5f);
        part7->mode = 2;
    }
    else if (script->tempF[0] < 36.0f / 60.0f)
    {
        setPartBox(part7, scale, 3.75f, 15.5f, 78.5f, 49.5f);
        part7->mode = 2;
    }
    else if (script->tempF[0] < 39.0f / 60.0f)
    {
        setPartBox(part7, scale, 57.0f, -3.0f, 96.0f, 68.0f);
        part7->mode = 2;
    }
    else if (script->tempF[0] < 99.0f / 60.0f)
    {
        part11->flag2c &= ~6;
        setPartBox(part7, scale, 52.5f, -3.0f, 105.0f, 23.0f);
        part7->mode = 0;
    }
    else
    {
        part7->positionDelta.x = 15.0f;
        part7->positionDelta.y = 10.0f;
        part7->hitboxScale.x = 18.0f;
        part7->hitboxScale.y = 20.0f;
        part7->mode = 0;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_8022CCF4
bool fn_8014A104();
f32 fn_8014F85C();
s32 fn_8022CF70(EvtEntry * script, bool isFirstCall);

// Set the event output to 2 when the direction and range checks pass.
s32 fn_8022CF70(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtVar out = args[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    evtSetValue(script, out, 0);
    if (npc->unknown_0x40c == NULL)
        return EVT_RET_CONTINUE;

    f32 distance;
    if (marioCheck3d())
        distance = distABf(npc->position.x, npc->position.z, mario->position.x, mario->position.z);
    else
        distance = fabsf(npc->position.x - mario->position.x);
    if (fn_8014A104() && distance < 220.0f)
    {
        f32 angle, direction;
        if (!camCheck3d(mario->camId))
        {
            // Seen from the side, the depth is the axis on the screen
            if (fabsf(compAngle(90.0f, camGetPtr(mario->camId)->targetAngle)) < 40.0 ||
                fabsf(compAngle(270.0f, camGetPtr(mario->camId)->targetAngle)) < 40.0)
                angle = reviseAngle(angleABf(0.0f, mario->position.z, 0.0f, npc->position.z));
            else
                angle = reviseAngle(angleABf(mario->position.x, 0.0f, npc->position.x, 0.0f));
            direction = reviseAngle(fn_8014F85C());
        }
        else
        {
            angle = reviseAngle(angleABf(mario->position.x, mario->position.z, npc->position.x,
                                         npc->position.z));
            direction = reviseAngle(fn_8014F85C());
        }
        if (fabsf(compAngle(angle, direction)) < 45.0f)
        {
            evtSetValue(script, out, 2);
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8022D13C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 8);
    NPCAnim * anim;
    if (!(npcGetPartById(npc, 2)->m_Anim.flags & 0x80))
        anim = &npcGetPartById(npc, 2)->m_Anim;
    else if (!(npcGetPartById(npc, 3)->m_Anim.flags & 0x80))
        anim = &npcGetPartById(npc, 3)->m_Anim;
    else if (!(npcGetPartById(npc, 4)->m_Anim.flags & 0x80))
        anim = &npcGetPartById(npc, 4)->m_Anim;
    else
        return EVT_RET_CONTINUE;
    if (anim->currentAnim == 45)
    {
        AnimPose * pose = animPoseGetAnimPosePtr(anim->m_nPoseId);
        u64 elapsed = (u64) animTimeGetTime(pose->releaseType) - pose->startTime;
        f32 t = 0.001f * (f32) elapsed / 0.2f;
        if (t < 1.0f)
        {
            f32 maxWidth = 300.0f;
            f32 minWidth = 20.0f;
            f32 width;
            if (t < 5.0f / 12.0f)
                width = minWidth + t * (maxWidth - minWidth) / (5.0f / 12.0f);
            else if (t > 8.0f / 12.0f && t < 11.0f / 12.0f)
                width = minWidth + (11.0f / 12.0f - t) * (maxWidth - minWidth) / 0.25f;
            else if (t >= 11.0f / 12.0f)
                width = minWidth;
            else
                width = maxWidth;
            part->positionDelta.x = 0.5f * width;
            part->positionDelta.y = 8.0f;
            part->hitboxScale.x = width;
            part->flag2c &= ~6;
            return EVT_RET_BLOCK_WEAK;
        }
        part->positionDelta.x = 2.5f;
        part->positionDelta.y = 8.0f;
        part->flag2c |= 6;
        return EVT_RET_CONTINUE;
    }
    part->flag2c |= 6;
    return EVT_RET_CONTINUE;
}

static inline void setEffectValue48(EffEntry * effect, f32 value)
{
    getEffectWork(effect)->unknown_0x48 = value;
    if (getEffectWork(effect)->secondEffect != NULL)
        getEffectWork(getEffectWork(effect)->secondEffect)->unknown_0x48 = value;
}

// Creates the effect in front of the NPC and saves it in part 9
s32 fn_8022D32C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 9);
    Vec3 pos;
    getFrontPos(npc, &pos);
    EffEntry * effect = fn_800C659C(0, pos.x, pos.y, pos.z, 1.0f, 1000);
    getEffectWork(effect)->unknown_0x42 = 1;
    if (getEffectWork(effect)->secondEffect != NULL)
        getEffectWork(getEffectWork(effect)->secondEffect)->unknown_0x42 = 1;
    part->work[0] = (s32) effect;

    getEffectWork(effect)->unknown_0x44 = 90.0f * npc->axisMovementUnit + 90.0f;
    if (getEffectWork(effect)->secondEffect != NULL)
    {
        getEffectWork(getEffectWork(effect)->secondEffect)->unknown_0x44 =
            90.0f * npc->axisMovementUnit + 90.0f;
    }
    if (npc->axisMovementUnit >= 0)
        setEffectValue48(effect, -36.0f);
    else
        setEffectValue48(effect, 36.0f);
    moveEffectToFront(npc, effect);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8022D5D8

// NOT_DECOMPILED fn_8022D738

static inline void initChildSetup(MiscSetupDataV6 * setup, NPCEntry * parent)
{
    memset(setup, 0, sizeof(*setup));
    setup->unknown_0x04 = 4000;
    setup->unknown_0x08 = 4000;
    setup->unknown_0x50 = (u32) parent->axisMovementUnit;
    setup->unknown_0x54 = (u32) parent->flippedTo3d;
}

static inline void startChildScript(NPCEntry * child)
{
    EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
    entry->ownerNPC = child;
    child->unkEvtId = entry->id;
    child->unknown_0x42c = 0;
    child->unknown_0x428 = 0;
}

s32 fn_8022DA18(EvtEntry * script, bool isFirstCall)
{
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * child;
    MiscSetupDataV6 * setup = &data;
    s32 type = evtGetValue(script, args[0]);
    if (isFirstCall)
    {
        if (type == 0)
            return EVT_RET_CONTINUE;
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        if (!npc->flippedTo3d)
            pos.x += npc->m_Anim.scale.x * (12 * npc->axisMovementUnit);
        else
            pos.z += npc->m_Anim.scale.x * (12 * npc->axisMovementUnit);
        pos.y += 25.0f * npc->m_Anim.scale.y;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        switch (type)
        {
            case 2:
                child = npcEntryFromSetupEnemy(0, &pos, 309, setup);
                break;
            case 1:
            default:
                child = npcEntryFromSetupEnemy(0, &pos, 308, setup);
                break;
        }
        script->tempS[0] = (s32) child;
        child->flippedTo3d = npc->flippedTo3d;
        child->axisMovementUnit = npc->axisMovementUnit;
        fn_801C90E4(child);
        child->m_Anim.scale.x = npc->m_Anim.scale.x;
        child->m_Anim.scale.y = npc->m_Anim.scale.y;
        child->m_Anim.scale.z = npc->m_Anim.scale.z;
        npcGetPartById(child, 1)->attackPower = npcGetPartById(npc, 1)->attackPower;
        if (npc->flippedTo3d == 1)
            child->flipAngle = 270.0f;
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
        startChildScript(child);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
