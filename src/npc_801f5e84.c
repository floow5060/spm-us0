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

// Work of a Growmeba, Blomeba or Chromeba
typedef struct
{
/* 0x00 */ s32 activeCount;
/* 0x04 */ s32 capacity;
/* 0x08 */ s32 ids[15]; // of NPCs
} NpcWork1F634C;
SIZE_ASSERT(NpcWork1F634C, 0x44)

f32 fn_801C2834(NPCEntry * npc);
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_801E2248(NPCEntry * npc, s32 itemId, s32 count);
void fn_801F5E84(NPCEntry * npc);
s32 fn_801F5F50(EvtEntry * script, bool isFirstCall);
s32 fn_801F5F88(EvtEntry * script, bool isFirstCall);
s32 fn_801F5FC0(EvtEntry * script, bool isFirstCall);
s32 fn_801F605C(EvtEntry * script, bool isFirstCall);
void fn_801F6140(NPCEntry * npc);
s32 fn_801F61C4(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_801F634C(EvtEntry * script, bool isFirstCall);

s32 fn_801F68AC(EvtEntry * script, bool isFirstCall);

static inline s32 getMainCapacity(NPCEntry * npc)
{
    NPCEntry * mainNpc = npcIdToPtr(npc->unitWork[2]);
    return mainNpc != NULL ? ((NpcWork1F634C *) mainNpc->unitWork[0])->capacity : 0;
}

// The main NPC staggers removal. Each child decrements the active count.
void fn_801F5E84(NPCEntry * npc)
{
    NpcWork1F634C * work = (NpcWork1F634C *) npc->unitWork[0];
    s32 count = getMainCapacity(npc);
    if (count != 0)
    {
        if (npc->unitWork[3] == 0)
        {
            s32 i;
            s32 delay = 0;
            for (i = 0; i < count; i++)
            {
                NPCEntry * other = npcIdToPtr(work->ids[i]);
                if (other != NULL)
                {
                    delay += 150;
                    other->unitWork[13] = delay;
                }
            }
        }
        else if (npcIdToPtr(npc->unitWork[2]) != NULL)
        {
            work->activeCount--;
        }
    }
}

s32 fn_801F5F50(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], ((NpcWork1F634C *) npc->unitWork[0])->activeCount);
    return EVT_RET_CONTINUE;
}

s32 fn_801F5F88(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], ((NpcWork1F634C *) npc->unitWork[0])->capacity);
    return EVT_RET_CONTINUE;
}

// Shows an effect at the middle of the NPC and drops items
s32 fn_801F5FC0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 itemId = evtGetValue(script, args[0]);
    s32 count = evtGetValue(script, args[1]);
    fn_800C7B40(0, npc->position.x, npc->position.y + 0.5f * fn_801C2834(npc),
                npc->position.z - 2.0f, 2.0f);
    fn_801E2248(npc, itemId, count);
    return EVT_RET_CONTINUE;
}

// Returns a random time in milliseconds that depends on the work and the type of the NPC
s32 fn_801F605C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1F634C * work = (NpcWork1F634C *) npc->unitWork[0];
    f32 time = irand(2500) + 1500;
    time += work->activeCount * 1000;
    switch (npc->unitWork[1])
    {
        case 0:
        case 1:
            time /= 0.8f;
            break;
        case 2:
            time /= 0.6f;
            break;
    }
    evtSetValue(script, args[0], (s32) time);
    return EVT_RET_CONTINUE;
}

// Turns the NPC around. unitWork[12] is 0 or 1 in 2D, and 4 or 5 in 3D.
void fn_801F6140(NPCEntry * npc)
{
    if (!npc->flippedTo3d)
    {
        if (npc->unitWork[12] == 0)
        {
            npc->axisMovementUnit = -1;
            npc->unitWork[12] = 1;
        }
        else if (npc->unitWork[12] == 1)
        {
            npc->axisMovementUnit = 1;
            npc->unitWork[12] = 0;
        }
    }
    else
    {
        if (npc->unitWork[12] == 4)
        {
            npc->axisMovementUnit = -1;
            npc->unitWork[12] = 5;
        }
        else if (npc->unitWork[12] == 5)
        {
            npc->axisMovementUnit = 1;
            npc->unitWork[12] = 4;
        }
    }
}

s32 fn_801F634C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NpcWork1F634C * work;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->tribeId == NPC_GROWMEBA)
        npc->unitWork[1] = 0;
    else if (npc->tribeId == NPC_BLOMEBA)
        npc->unitWork[1] = 1;
    else
        npc->unitWork[1] = 2;
    if (!npc->unitWork[3])
    {
        work = (NpcWork1F634C *) __memAlloc(HEAP_MAP, sizeof(NpcWork1F634C));
        npc->unitWork[0] = (s32) work;
        npc->unitWork[2] = npc->id;
        memset(work, 0, sizeof(NpcWork1F634C));
        animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_801F61C4, npc);
        work->capacity = 15;
    }
    npc->unitWork[14] = (s32) npc->position.y;
    return EVT_RET_CONTINUE;
}

// Hides the eyes of the main NPC one after another in the last two seconds of its timer.
// Returns whether the group is skipped.
s32 fn_801F61C4(void * param, s32 animGroupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    NpcWork1F634C * work = (NpcWork1F634C *) npc->unitWork[0];
    if (getMainCapacity(npc) <= work->activeCount)
        return 0;
    if (npc->unitWork[3])
        return 0;
    f32 time = 1000.0f * (npc->duration45c - npc->elapsed44c);
    if (time <= 0.0f)
    {
        if (animGroupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "eye_b"))
            return 1;
        if (animGroupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "eye_c"))
            return 1;
        if (animGroupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "eye_d"))
            return 1;
    }
    else if (time <= 1000.0f)
    {
        if (animGroupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "eye_b"))
            return 1;
        if (animGroupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "eye_c"))
            return 1;
    }
    else if (time <= 2000.0f)
    {
        if (animGroupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "eye_b"))
            return 1;
    }
    return 0;
}

// Creates another NPC of the same kind, adds it to the list and starts its script when it is ready
s32 fn_801F68AC(EvtEntry * script, bool isFirstCall)
{
    marioGetPtr(); // the original doesn't use the result
    NPCEntry * child;
    MiscSetupDataV6 setup;
    if (isFirstCall)
    {
        NPCEntry * npc = (NPCEntry *) script->ownerNPC;
        s32 capacity = getMainCapacity(npc);
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        memset(&setup, 0, sizeof(setup));
        setup.unknown_0x04 = 4000;
        setup.unknown_0x08 = 4000;
        setup.unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup.unknown_0x54 = (Unk) npc->flippedTo3d;
        setup.unknown_0x58 = 4;
        s32 templateId;
        switch (npc->tribeId)
        {
            case NPC_GROWMEBA:
                templateId = 164;
                break;
            case NPC_BLOMEBA:
                templateId = 266;
                break;
            case NPC_CHROMEBA:
                templateId = 267;
                break;
            default:
                templateId = 378;
                break;
        }
        child = npcEntryFromSetupEnemy(0, &pos, templateId, &setup);
        script->tempS[0] = (s32) child;
        child->unitWork[3] = 1;
        child->unitWork[2] = npc->id;
        child->unitWork[0] = npc->unitWork[0];
        script->tempS[1] = child->onSpawnEvtId;
        NpcWork1F634C * work = (NpcWork1F634C *) child->unitWork[0];
        for (s32 i = 0; i < capacity; i++)
        {
            if (npcIdToPtr(work->ids[i]) == NULL)
            {
                work->ids[i] = child->id;
                work->activeCount++;
                break;
            }
        }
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
        child->unknown_0x42c = 0;
        child->unknown_0x428 = 0;
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801F6418
// NOT_DECOMPILED fn_801F65D8
// NOT_DECOMPILED fn_801F6A90
// NOT_DECOMPILED fn_801F6C04

}
