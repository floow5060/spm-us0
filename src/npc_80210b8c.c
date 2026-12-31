/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/hitdrv.h>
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

#define SLOT_MAX 8

typedef struct
{
/* 0x00 */ s32 npcId; // 0 if free
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 unknown_0x10;
/* 0x14 */ f32 angle; // in degrees, 45 apart at the start
/* 0x18 */ f32 unknown_0x18;
/* 0x1C */ f32 unknown_0x1c;
/* 0x20 */ s32 onSpawnEvtId; // of the NPC
} NpcWork56DA28Slot;
SIZE_ASSERT(NpcWork56DA28Slot, 0x24)
// An NPC with up to eight others that belong to it. Those have the number of their slot in
// unitWork[0].
typedef struct
{
/* 0x000 */ s32 unknown_0x0;
/* 0x004 */ NpcWork56DA28Slot slots[SLOT_MAX];
/* 0x124 */ NPCEntry * owner;
} NpcWork56DA28;
SIZE_ASSERT(NpcWork56DA28, 0x128)

extern NpcWork56DA28 * lbl_8056DA28;

bool fn_8014A104();
void fn_801C7B60(NPCEntry * npc);
void fn_801CA820(NPCEntry * npc);
void fn_80210B8C(NPCEntry * npc);
s32 fn_80211130(EvtEntry * script, bool isFirstCall);
s32 fn_8021119C(EvtEntry * script, bool isFirstCall);
s32 fn_8021125C(EvtEntry * script, bool isFirstCall);
s32 fn_802112E0(EvtEntry * script, bool isFirstCall);
s32 fn_802113A0(EvtEntry * script, bool isFirstCall);
s32 fn_802113D4(EvtEntry * script, bool isFirstCall);
s32 fn_80211470(EvtEntry * script, bool isFirstCall);
s32 fn_80211990(EvtEntry * script, bool isFirstCall);

void fn_80210B8C(NPCEntry * npc)
{
    if (npc->unitWork[1] != 0)
    {
        evtDeleteID(npc->unitWork[1]);
        npc->unitWork[1] = 0;
        __memFree(HEAP_MAP, lbl_8056DA28);
        lbl_8056DA28 = NULL;
    }
}

s32 fn_80211130(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 value = evtGetFloat(script, args[0]);
    for (s32 i = 0; i < SLOT_MAX; i++)
        lbl_8056DA28->slots[i].unknown_0x18 = value;
    return EVT_RET_CONTINUE;
}

s32 fn_8021119C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    marioGetPtr(); // the original doesn't use the result
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, result, 0);
    if (npc->flippedTo3d == 0 && marioCheck3d())
        return EVT_RET_CONTINUE;
    if (npc->flippedTo3d == 1 && !marioCheck3d())
        return EVT_RET_CONTINUE;
    if (!fn_8014A104())
        return EVT_RET_CONTINUE;
    evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

s32 fn_8021125C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    for (s32 i = 0; i < SLOT_MAX; i++)
    {
        if (lbl_8056DA28->slots[i].npcId != 0)
        {
            NPCEntry * npc = npcIdToPtr(lbl_8056DA28->slots[i].npcId);
            if (npc != NULL && npc->unitWork[2] == 2)
                npc->unitWork[2] = 0;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_802112E0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    for (s32 i = 0; i < SLOT_MAX; i++)
    {
        if (lbl_8056DA28->slots[i].npcId != 0)
        {
            NPCEntry * npc = npcIdToPtr(lbl_8056DA28->slots[i].npcId);
            if (npc != NULL)
            {
                lbl_8056DA28->slots[i].npcId = 0;
                npc->unitWork[0] = -1;
                if (npc->unitWork[2] == 0)
                {
                    npc->unitWork[2] = 1;
                    npc->flags_398 |= 1;
                }
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_802113A0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork56DA28Slot * slot = &lbl_8056DA28->slots[npc->unitWork[0]];
    npc->position.x = slot->position.x;
    npc->position.y = slot->position.y;
    npc->position.z = slot->position.z;
    return EVT_RET_CONTINUE;
}

s32 fn_802113D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 status = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc->unitWork[0] < 0)
        return EVT_RET_CONTINUE;
    lbl_8056DA28->slots[npc->unitWork[0]].npcId = 0;
    npc->unitWork[0] = -1;
    npc->unitWork[2] = status;
    return EVT_RET_CONTINUE;
}

s32 fn_80211470(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (!npc->flippedTo3d)
    {
        npc->moveMode = NPC_MOVE_DEATH_3D;
        npc->cameraId = CAM_ID_7;
    }
    else
    {
        npc->moveMode = NPC_MOVE_DEATH;
    }
    fn_801C7B60(npc);
    if (npc->lastAttackedDamageType == 29)
        npc->unknown_0x3bc = 360.0f;
    npc->flag8 |= 0xC00000C;
    fn_801CA820(npc);
    return EVT_RET_CONTINUE;
}

s32 fn_80211990(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    lbl_8056DA28->unknown_0x0 = 1;
    return EVT_RET_CONTINUE;
}

s32 fn_80210BE8(EvtEntry * script, bool isFirstCall);
void fn_8021103C(NPCEntry * parent, NpcWork56DA28Slot * slot, s32 index);

s32 fn_80210BE8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    lbl_8056DA28 = (NpcWork56DA28 *) __memAlloc(HEAP_MAP, sizeof(NpcWork56DA28));
    memset(lbl_8056DA28, 0, sizeof(NpcWork56DA28));
    lbl_8056DA28->owner = (NPCEntry *) script->ownerNPC;
    lbl_8056DA28->unknown_0x0 = 0;
    for (s32 i = 0; i < SLOT_MAX; i++)
    {
        NpcWork56DA28Slot * slot = &lbl_8056DA28->slots[i];
        slot->unknown_0x18 = 1.0f;
        slot->angle = reviseAngle(-(45.0f * i));
        slot->unknown_0x1c = 8.5f;
    }
    return EVT_RET_CONTINUE;
}

void fn_8021103C(NPCEntry * parent, NpcWork56DA28Slot * slot, s32 index)
{
    Vec3 pos;
    pos.x = slot->position.x;
    pos.y = slot->position.y;
    pos.z = slot->position.z;
    MiscSetupDataV6 setup;
    memset(&setup, 0, sizeof(setup));
    setup.unknown_0x04 = 4000;
    setup.unknown_0x08 = 4000;
    setup.unknown_0x50 = (Unk) parent->axisMovementUnit;
    setup.unknown_0x54 = (Unk) parent->flippedTo3d;
    setup.unknown_0x58 = 0xffffff;
    setup.gravityRotation = parent->gravRotation;
    NPCEntry * npc = npcEntryFromSetupEnemy(0, &pos, 37, &setup);
    slot->npcId = npc->id;
    npc->flippedTo3d = 0;
    npcFinishFlipInstant(npc);
    slot->onSpawnEvtId = npc->onSpawnEvtId;
    npc->unitWork[0] = index;
    npc->unitWork[1] = index;
    npc->unitWork[2] = 0;
    npc->flagC |= 0x800000;
    slot->unknown_0x10 = 0.0f;
}

// NOT_DECOMPILED fn_80210D04
// NOT_DECOMPILED fn_80211378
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


s32 fn_802114F4(EvtEntry * script, bool isFirstCall);
s32 fn_802116F4(EvtEntry * script, bool isFirstCall);

// Creates an NPC without a slot at a random point above the player
s32 fn_802114F4(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    evtGetValue(script, args[0]); // the original does not use the result
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * spawned;
    MiscSetupDataV6 * setup = &data;
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = mario->position.x;
        pos.y = mario->position.y;
        pos.z = mario->position.z;
        pos.y = 150.0f + irand(100);
        pos.x += irand(300) - 150.0f;
        pos.z = irand(100) - 50.0f;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        spawned = npcEntryFromSetupEnemy(0, &pos, 37, setup);
        script->tempS[0] = (s32) spawned;
        spawned->flippedTo3d = 0;
        npcFinishFlipInstant(spawned);
        script->tempS[1] = spawned->onSpawnEvtId;
        spawned->unitWork[2] = 7;
        spawned->unitWork[0] = -1;
        spawned->flagC |= 0x800000;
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

// Spawns a hidden NPC in a row above the ground
s32 fn_802116F4(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * spawned;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        f32 hitX, hitY, hitZ;
        f32 distance = 500.0f;
        f32 normalX, normalY, normalZ;
        if (hitCheckAttr(pos.x, 1.0f + pos.y, pos.z, 0.0f, -1.0f, 0.0f, 0x20000000,
                         &hitX, &hitY, &hitZ, &distance, &normalX, &normalY, &normalZ))
            pos.y = 80.0f + hitY;
        pos.y += 80.0f; // also after a hit, so 160 above the ground there
        pos.x += 40.0f * (index - 3.5f);
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        spawned = npcEntryFromSetupEnemy(0, &pos, 37, setup);
        script->tempS[0] = (s32) spawned;
        spawned->flippedTo3d = 0;
        npcFinishFlipInstant(spawned);
        script->tempS[1] = spawned->onSpawnEvtId;
        spawned->unitWork[0] = -1;
        spawned->unitWork[1] = index;
        spawned->unitWork[2] = 9;
        spawned->unitWork[3] = (8 - index) * 300;
        spawned->flagC |= 0x800000;
        NPCPart * part = npcGetPartById(spawned, 1);
        part->flag2c |= 6;
        spawned->m_Anim.flags |= 0x80;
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

// NOT_DECOMPILED fn_802119A4
// NOT_DECOMPILED fn_80211DE8

}
