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

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
void fn_801F9CAC(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801F9D28(NPCEntry * npc);
void fn_801F9D2C(NPCEntry * npc);
s32 fn_801F9DA4(EvtEntry * script, bool isFirstCall);
s32 fn_801FA170(EvtEntry * script, bool isFirstCall);
s32 fn_801FA1B4(EvtEntry * script, bool isFirstCall);

void fn_801F9CAC(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    NPCEntry * other = npcIdToPtr(npc->unitWork[1]);
    npc->unitWork[6] = 1;
    npc->unitWork[7] = 1;
    npc->flags_398 |= 1;
    if (other != NULL)
        other->unitWork[5] = 1;
    fn_801CAEE0(npc, part, pos);
}

void fn_801F9D28(NPCEntry * npc)
{
    fn_801CB16C(npc);
}

// Turns the NPC back
void fn_801F9D2C(NPCEntry * npc)
{
    NPCEntry * other = npcIdToPtr(npc->unitWork[1]);
    npc->unitWork[6] = 1;
    npc->moveAngle = reviseAngle(180.0f + npc->moveAngle);
    npc->moveMode = (NPCMoveMode) 12; // not in the enum yet
    if (other != NULL)
        other->unitWork[5] = 1;
}

// Prepares an attack in the direction the NPC faces
s32 fn_801F9DA4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->moveSpeed = 150.0f;
    if (!npc->flippedTo3d)
        npc->moveAngle = reviseAngle(90.0f * npc->axisMovementUnit);
    else
        npc->moveAngle = reviseAngle(90.0f * npc->axisMovementUnit + 90.0f);
    spsndSFXOn_3D("SFX_E_HANAZOKU_ATTACK1", &npc->position);
    return EVT_RET_CONTINUE;
}

s32 fn_801FA170(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * other = npcIdToPtr(npc->unitWork[1]);
    if (other != NULL)
    {
        other->unitWork[3] = 0;
        other->unitWork[5] = 1;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801FA1B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * other = npcIdToPtr(npc->unitWork[1]);
    if (other != NULL)
        other->unitWork[5] = 1;
    return EVT_RET_CONTINUE;
}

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


s32 fn_801F9A80(EvtEntry * script, bool isFirstCall);

s32 fn_801F9A80(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr(); // the original does not use the result
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 30.0f;
        if (npc->flippedTo3d == 0)
            pos.x += 30 * npc->axisMovementUnit;
        else
            pos.z += 30 * npc->axisMovementUnit;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        s32 templateId;
        switch (npc->unitWork[0])
        {
            case 0:
                templateId = 240;
                break;
            case 1:
                templateId = 244;
                break;
            case 2:
                templateId = 246;
                break;
            default:
                templateId = 240;
                break;
        }
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
        npc->unitWork[1] = child->id;
        child->unitWork[1] = npc->id;
        child->unitWork[3] = (s32) npc->position.x;
        child->unitWork[4] = (s32) npc->position.z;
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
// NOT_DECOMPILED fn_801F9DA0
s32 fn_801F9E60(EvtEntry * script, bool isFirstCall);

// Reverse after moving 150 units or hitting an obstacle. Track the return in unitWork[0].
s32 fn_801F9E60(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * other = npcIdToPtr(npc->unitWork[1]);
    npcGetPartById(npc, 1); // the original doesn't use the result
    if (npc->unitWork[6] != 0)
    {
        if (npc->unknown_0x408 != NULL)
        {
            npc->unitWork[7] = 1;
            return EVT_RET_CONTINUE;
        }
    }
    else
    {
        f32 origin, current;
        if (!npc->flippedTo3d)
        {
            origin = npc->unitWork[3];
            current = npc->position.x;
        }
        else
        {
            origin = npc->unitWork[4];
            current = npc->position.z;
        }
        if (npc->unitWork[0] == 0)
        {
            f32 distance = fabsf(origin - current);
            if (150.0f < distance)
            {
                npc->unitWork[0] = 1;
                npc->moveAngle = reviseAngle(180.0f + npc->moveAngle);
            }
        }
        else
        {
            bool partnerUnavailable = true;
            if (other != NULL && other->unitWork[5] == 0)
                partnerUnavailable = false;
            if (!partnerUnavailable)
            {
                if (npc->axisMovementUnit == 1)
                {
                    if (35.0f + origin >= current - 1.0f && other != NULL &&
                        other->unitWork[4] == 0)
                        other->unitWork[4] = 1;
                    if (20.0f + origin >= current - 1.0f && other != NULL)
                    {
                        npc->unitWork[2] = 1;
                        return EVT_RET_CONTINUE;
                    }
                }
                else
                {
                    if (origin - 35.0f <= 1.0f + current && other != NULL &&
                        other->unitWork[4] == 0)
                        other->unitWork[4] = 1;
                    if (origin - 20.0f <= 1.0f + current && other != NULL)
                    {
                        npc->unitWork[2] = 1;
                        return EVT_RET_CONTINUE;
                    }
                }
            }
        }
        if (npc->unknown_0x408 != NULL)
        {
            if (npc->unitWork[0] == 0)
            {
                npc->moveAngle = reviseAngle(180.0f + npc->moveAngle);
                npc->unitWork[0] = 1;
            }
            else
            {
                npc->unitWork[7] = 1;
                return EVT_RET_CONTINUE;
            }
        }
    }

    f32 change = npc->axisMovementUnit == 1 ? 1920.0f : -1920.0f;
    change *= npc->deltaSeconds;
    if (!npc->flippedTo3d)
        npc->m_Anim.rotation.z = reviseAngle(npc->m_Anim.rotation.z + change);
    else
        npc->m_Anim.rotation.x = reviseAngle(npc->m_Anim.rotation.x + change);
    npc->moveDelta.x =
        npc->deltaSeconds * (npc->moveSpeed * (f32) sin(DEG_TO_RAD(npc->moveAngle)));
    npc->moveDelta.y = 0.0f;
    npc->moveDelta.z =
        npc->deltaSeconds * (npc->moveSpeed * -(f32) cos(DEG_TO_RAD(npc->moveAngle)));
    return EVT_RET_BLOCK_WEAK;
}

}
