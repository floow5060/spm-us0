/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/npc_zunbaba.h>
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

extern ZunbabaWork * lbl_8056DA10;
BOOL fn_801E0A44(Vec3 * pos);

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

s32 fn_801E0CB4(EvtEntry * script, bool isFirstCall);

s32 fn_801E0CB4(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtVar idOut = args[0];
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        Vec3 pos;
        if (!fn_801E0A44(&pos))
            return EVT_RET_CONTINUE;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        setup->unitWork[0] = 500;
        setup->unitWork[4] = 400;
        if (npc->unitWork[0] == 0)
            child = npcEntryFromSetupEnemy(0, &pos, 419, setup);
        else
            child = npcEntryFromSetupEnemy(0, &pos, 420, setup);
        script->tempS[0] = (s32) child;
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
        child->unknown_0x3bc = 360.0f;
        child->flag46C |= 0x100;
        evtSetValue(script, idOut, child->id);
        child->flagC |= 0x800000;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_801E01FC

// NOT_DECOMPILED fn_801E044C
// NOT_DECOMPILED fn_801E0518

// NOT_DECOMPILED fn_801E07FC

// NOT_DECOMPILED fn_801E08B8
// NOT_DECOMPILED fn_801E0A44
// NOT_DECOMPILED fn_801E0EDC
// NOT_DECOMPILED fn_801E0FD0



void fn_800582EC(s32 camId, s32 param);
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);

f32 fn_801C2834(NPCEntry * npc);

s32 fn_801E03AC(EvtEntry * script, bool isFirstCall);
s32 fn_801E075C(EvtEntry * script, bool isFirstCall);
s32 fn_801E07CC(EvtEntry * script, bool isFirstCall);
s32 fn_801E0878(EvtEntry * script, bool isFirstCall);
void fn_801E0E5C(NPCPart * part);
s32 fn_801E11F4(EvtEntry * script, bool isFirstCall);

s32 fn_801E03AC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    evtSetFloat(script, args[1], lbl_8056DA10->segments[index].position.x);
    evtSetFloat(script, args[2], lbl_8056DA10->segments[index].position.y);
    evtSetFloat(script, args[3], lbl_8056DA10->segments[index].position.z);
    return EVT_RET_CONTINUE;
}

s32 fn_801E075C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    MarioWork * mario = marioGetPtr();
    camGetPtr(CAM_ID_3D); // the original does not use the result
    if (isFirstCall)
    {
        if (!camCheck3d(mario->camId))
            return EVT_RET_CONTINUE;
        fn_800582EC(mario->camId, 1);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801E07CC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    lbl_8056DA10->evtId = 0;
    return EVT_RET_CONTINUE;
}

s32 fn_801E0878(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (lbl_8056DA10->evtId != 0)
    {
        evtDeleteID(lbl_8056DA10->evtId);
        lbl_8056DA10->evtId = 0;
    }
    return EVT_RET_CONTINUE;
}

void fn_801E0E5C(NPCPart * part)
{
    s32 unit = part->axisMovementUnit;
    if (part->flag2c & 0x200000)
        unit = part->owner->axisMovementUnit;
    part->position.x = part->owner->position.x;
    part->position.y = part->owner->position.y;
    part->position.z = part->owner->position.z;
    part->position.x += part->positionDelta.x * unit;
    part->position.y += part->positionDelta.y;
    part->position.z += part->positionDelta.z;
}

s32 fn_801E11F4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 showEffect = evtGetValue(script, script->pCurData[0]);
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && npc->tribeId != NPC_FRACKTAIL && npc->tribeId != NPC_WRACKTAIL &&
            !(npc->flag8 & 0x80000000))
        {
            if (showEffect)
            {
                fn_800C7B40(0, npc->position.x, 0.5f * fn_801C2834(npc) + npc->position.y,
                            npc->position.z - 2.0f, 2.0f);
            }
            fn_801A9F04(npc);
        }
    }
    return EVT_RET_CONTINUE;
}

void fn_801E06A4(s32 type, CamEntry * cam);
s32 fn_801E07E0(EvtEntry * script, bool isFirstCall);
void fn_801E138C();

void fn_801E06A4(s32 type, CamEntry * cam)
{
    MarioWork * mario = marioGetPtr();
    switch (type)
    {
        case 0:
            cam->unknown_0x1a8.x = cam->unknown_0x19c.x = mario->position.x;
            cam->unknown_0x1a8.y = cam->unknown_0x19c.y = 1200.0f;
            cam->unknown_0x1a8.z = -25.0f;
            cam->unknown_0x19c.z = 975.0f;
            break;
        case 1:
            cam->unknown_0x1a8.x = 20.0f + mario->position.x;
            cam->unknown_0x19c.x = mario->position.x - 250.0f;
            cam->unknown_0x1a8.y = 1125.0f;
            cam->unknown_0x19c.y = 1250.0f;
            cam->unknown_0x19c.z = 0.0f;
            cam->unknown_0x1a8.z = 0.0f;
            break;
    }
}

s32 fn_801E07E0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    lbl_8056DA10->unknown_0x70 = 0;
    lbl_8056DA10->unknown_0x48 = 0;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801E12F4

void fn_801E138C()
{
    MarioWork * mario = marioGetPtr();
    ZunbabaSegmentDef * segment = lbl_8056DA10->segments;
    if (lbl_8056DA10->unknown_0xc == 9)
    {
        if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
        {
            if (lbl_8056DA10->unknown_0x74 == 0)
            {
                lbl_8056DA10->unknown_0x74 = 1;
                mario->previousPosition.z = -200.0f;
                mario->position.z = -200.0f;
            }
        }
        else
        {
            f32 difference = mario->position.z - segment->position.z;
            if (fabsf(difference) < 100.0f)
            {
                if (difference >= 0.0f)
                {
                    mario->previousPosition.z += 100.0f - difference;
                    mario->position.z = mario->previousPosition.z;
                }
                else
                {
                    mario->previousPosition.z += -100.0f - difference;
                    mario->position.z = mario->previousPosition.z;
                }
            }
        }
    }
}

}
