/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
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

void fn_8004D500(s32 id, s32 shape);
s32 fn_8022C7C4(EvtEntry * script, bool isFirstCall);
s32 fn_8022CA14(EvtEntry * script, bool isFirstCall);

typedef struct
{
/* 0x00 */ s32 unknown_0x0;
/* 0x04 */ u32 unknown_0x4; // four values with one byte each
/* 0x08 */ s32 unknown_0x8;
/* 0x0C */ s32 unknown_0xc;
/* 0x10 */ f32 unknown_0x10;
} NpcData48A920;
SIZE_ASSERT(NpcData48A920, 0x14)

extern NpcData48A920 lbl_8048A920[100];
extern s32 lbl_8048BD68[100];

s32 fn_8022C314(void * param, s32 groupIdx, Mtx34 model);
s32 fn_8022C678(EvtEntry * script, bool isFirstCall);

// Draws the shapes of parts 6 and 5 together with the head, unless the part is hidden
s32 fn_8022C314(void * param, s32 groupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "lct_head"))
    {
        NPCPart * part = npcGetPartById(npc, 6);
        if (!(part->flag2c & 1))
            fn_8004D500(part->m_Anim.m_nPoseId,
                        animPoseGetShapeIdx(part->m_Anim.m_nPoseId, "togeShape"));
        part = npcGetPartById(npc, 5);
        if (!(part->flag2c & 1))
            fn_8004D500(part->m_Anim.m_nPoseId,
                        animPoseGetShapeIdx(part->m_Anim.m_nPoseId, "higeShape"));
        return 1;
    }
    return 0;
}

void fn_8022C3E8(NPCEntry * npc);
void fn_8022C53C(NPCEntry * npc);
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);

void fn_8022C3E8(NPCEntry * npc)
{
    NPCWork * work = npcGetWorkPtr();
    NPCPart * part = npcGetPartById(npc, 9);
    if (part != NULL && part->work[1] != 0)
    {
        evtDeleteID(part->work[1]);
        part->work[1] = 0;
    }
    if (npc->unitWork[7] != 0)
    {
        evtDeleteID(npc->unitWork[7]);
        npc->unitWork[7] = 0;
        NPCEntry * other = work->entries;
        for (s32 i = 0; i < work->num; i++, other++)
        {
            if (!(other->flag8 & 1) || (other->flag8 & 0x80000000))
                continue;
            if (other->tribeId != NPC_NINJOE && other->tribeId != NPC_NINJOHN &&
                other->tribeId != NPC_NINJERRY)
                continue;
            switch (other->moveMode)
            {
                case NPC_MOVE_DEATH:
                case NPC_MOVE_DEATH_3D:
                    continue;
            }
            Vec3 pos;
            pos = other->position;
            fn_801A9F04(other);
            fn_800C7B40(0, pos.x, 10.0f + pos.y, pos.z - 1.0f, 2.0f);
        }
    }
}

static inline void clearPartEffect(NPCEntry * npc, s32 id)
{
    NPCPart * part = npcGetPartById(npc, id);
    if (part != NULL)
    {
        part->flag2c |= 6;
        if (part->work[0] != 0)
        {
            effSoftDelete((EffEntry *) part->work[0]);
            part->work[0] = 0;
        }
    }
}

void fn_8022C53C(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 8);
    part->positionDelta.x = 2.5f;
    part->positionDelta.y = 8.0f;
    part->flag2c |= 6;
    clearPartEffect(npc, 9);
    clearPartEffect(npc, 10);
    part = npcGetPartById(npc, 1);
    if (part != NULL)
        part->hitFlags &= ~0x4000;
    npc->unknown_0x498 = 1.0f;
    npc->m_Anim.rotation.z = 0.0f;
    part = npcGetPartById(npc, 7);
    if (part != NULL)
    {
        part->positionDelta.x = 15.0f;
        part->positionDelta.y = 10.0f;
        part->hitboxScale.x = 18.0f;
        part->hitboxScale.y = 20.0f;
    }
    npc->flag8 &= ~0x20000000;
}

// The script must select a tribe in 338..437, or use tribe 457 with unitWork[0] in 0..99.
s32 fn_8022C678(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NpcData48A920 * data;
    s32 id;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    id = npc->tribeId;
    if (id == 457)
        id = npc->unitWork[0] + 338;
    data = id - 338 >= 0 ? &lbl_8048A920[id - 338] : &lbl_8048A920[0];
    evtSetValue(script, args[0], data->unknown_0x0);
    evtSetValue(script, args[1], (s32) ((data->unknown_0x4 >> 24) & 0xff));
    evtSetValue(script, args[2], (s32) ((data->unknown_0x4 >> 16) & 0xff));
    evtSetValue(script, args[3], (s32) ((data->unknown_0x4 >> 8) & 0xff));
    evtSetValue(script, args[4], (s32) (data->unknown_0x4 & 0xff));
    evtSetValue(script, args[5], data->unknown_0x8);
    evtSetValue(script, args[6], lbl_8048BD68[id - 338]);
    evtSetValue(script, args[7], data->unknown_0xc);
    evtSetFloat(script, args[8], data->unknown_0x10);
    if (data->unknown_0x10 <= 1.0f)
        animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_8022C314, npc);
    return EVT_RET_CONTINUE;
}

// Returns the model name of an enemy template
s32 fn_8022C7C4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 templateId = evtGetValue(script, args[0]);
    EvtScriptCode output = args[1];
    NPCTribe * tribe = npcGetTribe(npcEnemyTemplates[templateId].tribeId);
    evtSetValue(script, output, (s32) tribe->animPoseName);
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
    child->elapsedTicks = 0;
}


s32 fn_8022C834(EvtEntry * script, bool isFirstCall);

s32 fn_8022C834(EvtEntry * script, bool isFirstCall)
{
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtVar idOut = args[0];
    NPCEntry * child;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 200.0f;
        pos.x = irand(400) - 200;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        NPCEntry * spawned = npcEntryFromSetupEnemy(0, &pos, npc->unitWork[6], setup);
        script->tempS[0] = (s32) spawned;
        spawned->flippedTo3d = 0;
        spawned->axisMovementUnit = npc->axisMovementUnit;
        fn_801C90E4(spawned);
        if (npc->flippedTo3d == 1)
            spawned->flipAngle = 270.0f;
        fn_800C7B40(0, spawned->position.x, 10.0f + spawned->position.y, spawned->position.z - 1.0f,
                    1.0f);
        script->tempS[1] = spawned->onSpawnEvtId;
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
        evtSetValue(script, idOut, child->id);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_8022CA14(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 value = evtGetFloat(script, args[0]);
    evtSetFloat(script, args[1], 1.0f / value);
    return EVT_RET_CONTINUE;
}

}
