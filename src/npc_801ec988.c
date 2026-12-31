/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/wpadmgr.h>
#include <spm/shadowdrv.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/memory.h>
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
#include <evt_cmd.h>

extern "C" {

#define LBBLOCK_MAX 24

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ Vec3 delta;
/* 0x18 */ MobjEntry * mobj;
/* 0x1C */ NPCEntry * npc;
} NpcWork56DA1CEntry;
SIZE_ASSERT(NpcWork56DA1CEntry, 0x20)

typedef struct
{
/* 0x000 */ s32 state;
/* 0x004 */ s32 max;
/* 0x008 */ NpcWork56DA1CEntry entries[LBBLOCK_MAX];
/* 0x308 */ f32 unknown_0x308;
} NpcWork56DA1C;
SIZE_ASSERT(NpcWork56DA1C, 0x30C)

extern NpcWork56DA1C * lbl_8056DA1C;

BOOL fn_801EDCD0();
s32 fn_801ECC88(EvtEntry * script, bool isFirstCall);
s32 fn_801EDE14(EvtEntry * script, bool isFirstCall);

// Starts state 6 of the blocks and waits for state 5
s32 fn_801ECC88(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    NpcWork56DA1C * bwp = lbl_8056DA1C;
    if (isFirstCall)
        bwp->state = 6;
    if (bwp->state == 5)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

// Creates the work and waits until the blocks exist
s32 fn_801EDE14(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    if (isFirstCall)
    {
        lbl_8056DA1C = (NpcWork56DA1C *) __memAlloc(HEAP_MAP, sizeof(NpcWork56DA1C));
        memset(lbl_8056DA1C, 0, sizeof(NpcWork56DA1C));
        lbl_8056DA1C->unknown_0x308 = 3.0f;
    }
    NpcWork56DA1C * bwp = lbl_8056DA1C;
    if (!fn_801EDCD0())
        return EVT_RET_BLOCK_WEAK;
    // fn_801EDCD0 may have changed the global pointer since bwp was saved.
    bwp->state = 2;
    lbl_8056DA1C->state = 3;
    return EVT_RET_CONTINUE;
}

typedef struct
{
/* 0x0 */ Vec3 position;
/* 0xC */ s32 unknown_0xc;
} NpcData41EEB8Point;
SIZE_ASSERT(NpcData41EEB8Point, 0x10)

typedef struct
{
/* 0x00 */ f32 unknown_0x0;
/* 0x04 */ NpcData41EEB8Point points[3];
} NpcData41EEB8;
SIZE_ASSERT(NpcData41EEB8, 0x34)

extern NpcData41EEB8 lbl_8041EEB8[21];

EffEntry * fn_80099F3C(s32 type, f32 x, f32 y, f32 z);
BOOL fn_8009A050(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_8009A07C(EffEntry * entry, s32 * state, f32 * x, f32 * y, f32 * z);
EffEntry * fn_800B5DCC(f32 x, f32 y, f32 z);
void fn_800B5EA4(EffEntry * entry, s32 evtId, const char * name);
s32 fn_801EC988(EvtEntry * script, bool isFirstCall);
s32 fn_801ECA9C(EvtEntry * script, bool isFirstCall);
s32 fn_801ECC3C(EvtEntry * script, bool isFirstCall);
s32 fn_801ECCB8(EvtEntry * script, bool isFirstCall);
s32 fn_801ED980(EvtEntry * script, bool isFirstCall);
void fn_801ED9EC(NPCEntry * npc);
void fn_801EDC78(Vec3 * out);

// Creates a target marker and returns it. Type 0 also plays a sound.
s32 fn_801EC988(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    EvtScriptCode result = args[4];
    EffEntry * effect = fn_80099F3C(type, x, y, z);
    evtSetValue(script, result, (s32) effect);
    if (type == 0)
    {
        Vec3 pos;
        pos = (Vec3) {x, y, z};
        spsndSFXOn_3D("SFX_BS_BEAM_ROCKON1", &pos);
    }
    return EVT_RET_CONTINUE;
}

// Follows the player for a time in milliseconds, then moves the NPC to its target marker
s32 fn_801ECA9C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 time = evtGetValue(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
        script->tempF[0] = 0.001f * time;
    f32 angle = angleABf(npc->position.x, npc->position.z, mario->position.x, mario->position.z);
    npc->moveDelta.x += 150.0f * npc->deltaSeconds * sinf(DEG_TO_RAD(angle));
    npc->moveDelta.z += 150.0f * npc->deltaSeconds * -cosf(DEG_TO_RAD(angle));
    script->tempF[0] -= npc->deltaSeconds;
    if (script->tempF[0] <= 0.0f)
    {
        s32 state;
        f32 x, y, z;
        EffEntry * effect = (EffEntry *) npc->unitWork[7];
        fn_8009A07C(effect, &state, &x, &y, &z);
        fn_8009A050(effect, x, y, z);
        npc->moveDelta = (Vec3) {0.0f, 0.0f, 0.0f};
        npc->position.x = x;
        npc->position.z = z;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Attaches the "dmen_eye" effect to the NPC
s32 fn_801ECC3C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    fn_800B5EA4(fn_800B5DCC(0.0f, 0.0f, 0.0f), -1, npc->name);
    return EVT_RET_CONTINUE;
}

// Counts the active 8-bit Luigis
s32 fn_801ECCB8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    NPCWork * work = npcGetWorkPtr();
    s32 count = 0;
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && !(npc->flag8 & 0x80000000) &&
            npc->tribeId == NPC_SUPER_DIMENTIO_8BIT_LUIGI)
        {
            if (npc->moveMode != NPC_MOVE_WALK)
                continue;
            count++;
        }
    }
    evtSetValue(script, result, count);
    return EVT_RET_CONTINUE;
}

s32 fn_801ED980(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode result = script->pCurData[0];
    if (!marioCheck3d())
        evtSetValue(script, result, 0);
    else
        evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

void fn_801ED9EC(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    npc->flags_398 |= 1;
    npc->unitWork[5] = 1;
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npcDamageMario(npc, part, &pos, 0, part->attackPower, 0);
}

// Returns a random position from the table
void fn_801EDC78(Vec3 * out)
{
    s32 i = irand(20);
    out->x = lbl_8041EEB8[i].points[0].position.x;
    out->y = lbl_8041EEB8[i].points[0].position.y;
    out->z = lbl_8041EEB8[i].points[0].position.z;
}


EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800C9984(EffEntry * entry);
s32 fn_801ECD58(EvtEntry * script, bool isFirstCall);
void fn_801EDF44(NpcWork56DA1C * work);
s32 fn_801EE4B4(EvtEntry * script, bool isFirstCall);
s32 fn_801EE4F8(EvtEntry * script, bool isFirstCall);

// Shows an effect at a random 8-bit Luigi
s32 fn_801ECD58(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    s32 i;
    NPCWork * work = npcGetWorkPtr();
    s32 count = 0;
    NPCEntry * npc = work->entries;
    for (i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && !(npc->flag8 & 0x80000000) &&
            npc->tribeId == NPC_SUPER_DIMENTIO_8BIT_LUIGI &&
            npc->moveMode == NPC_MOVE_WALK && npc->deltaSeconds > 0.0f &&
            npc->unknown_0x40c != NULL)
            count++;
    }
    if (count <= 0)
        return EVT_RET_CONTINUE;

    s32 idx = irand(count - 1);
    NPCEntry * selected = NULL;
    npc = work->entries;
    for (i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && !(npc->flag8 & 0x80000000) &&
            npc->tribeId == NPC_SUPER_DIMENTIO_8BIT_LUIGI &&
            npc->moveMode == NPC_MOVE_WALK && npc->deltaSeconds > 0.0f &&
            npc->unknown_0x40c != NULL)
        {
            if (--idx < 0)
                selected = npc;
        }
        if (selected != NULL)
            break;
    }
    if (i >= work->num || selected == NULL)
        return EVT_RET_CONTINUE;
    fn_800C9984(fn_800C7B40(0, selected->position.x, selected->position.y, selected->position.z,
                            1.0f));
    return EVT_RET_CONTINUE;
}

static inline BOOL isMobjHit(MobjEntry * mobj, HitObj * hit)
{
    if (hit != NULL)
    {
        if (hit == mobj->joints[0].hitObj)
            return true;
        if (hit == mobj->joints[1].hitObj)
            return true;
        if (hit == mobj->joints[2].hitObj)
            return true;
    }
    return false;
}

// Moves the blocks to their NPCs and takes along the player and the bomb if they stand on one
void fn_801EDF44(NpcWork56DA1C * work)
{
    MarioWork * mario = marioGetPtr();
    s32 i;
    NpcWork56DA1CEntry * entry = work->entries;
    for (i = 0; i < work->max; i++, entry++)
    {
        NPCEntry * npc = entry->npc;
        PSVECSubtract(&npc->position, &entry->position, &entry->delta);
        entry->position.x = npc->position.x;
        entry->position.y = npc->position.y;
        entry->position.z = npc->position.z;
        mobjSetPosition(entry->mobj->instanceName, entry->position.x, entry->position.y,
                        entry->position.z);
        mobjCalcMtx(entry->mobj);

        if (isMobjHit(entry->mobj, mario->hitObjRide))
        {
            mario->unknown_0x134.x += entry->delta.x;
            mario->unknown_0x134.y += entry->delta.y;
            mario->unknown_0x134.z += entry->delta.z;
            npc->unitWork[1] = 1;
        }
        else
        {
            npc->unitWork[1] = 0;
        }

        BombWork * bomb = (BombWork *) fn_80130404(0);
        if (bomb != NULL && isMobjHit(entry->mobj, bomb->hit))
        {
            bomb->position.x += entry->delta.x;
            bomb->position.y += entry->delta.y;
            bomb->position.z += entry->delta.z;
        }
    }
}

s32 fn_801EE4B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetFloat(script, args[0], lbl_8041EEB8[npc->unitWork[0]].unknown_0x0);
    return EVT_RET_CONTINUE;
}

// Selects the first point for 0, the last for -1 and the middle point otherwise.
s32 fn_801EE4F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode varX = args[1];
    EvtScriptCode varY = args[2];
    EvtScriptCode varZ = args[3];
    EvtScriptCode varValue = args[4];
    s32 index = npc->unitWork[0];
    NpcData41EEB8Point * point;
    switch (type)
    {
        case 0:
            point = &lbl_8041EEB8[index].points[0];
            break;
        case -1:
            point = &lbl_8041EEB8[index].points[2];
            break;
        default:
            point = &lbl_8041EEB8[index].points[1];
            break;
    }
    evtSetFloat(script, varX, point->position.x);
    evtSetFloat(script, varY, point->position.y);
    evtSetFloat(script, varZ, point->position.z);
    evtSetValue(script, varValue, point->unknown_0xc);
    return EVT_RET_CONTINUE;
}

static inline void startChildScript(NPCEntry * child)
{
    EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
    entry->ownerNPC = child;
    child->unkEvtId = entry->id;
    child->unknown_0x42c = 0;
    child->unknown_0x428 = 0;
}


s32 fn_801ECECC(EvtEntry * script, bool isFirstCall);

s32 fn_801ECECC(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    EvtVar idOut = args[0];
    s32 value = evtGetValue(script, args[1]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        Vec3 pos;
        fn_801B3F84(npcGetPartById(npc, 1), &pos);
        pos.x += irand(80) - 40;
        pos.z += irand(80) - 40;
        memset(setup, 0, sizeof(*setup));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (u32) npc->axisMovementUnit;
        setup->unknown_0x54 = 0;
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        setup->unitWork[0] = value;
        setup->unitWork[1] = 0;
        child = npcEntryFromSetupEnemy(0, &pos, 256, setup);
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
        child->unknown_0x3bc = 0.0f;
        child->flag46C |= 0x100;
        evtSetValue(script, idOut, child->id);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}
// NOT_DECOMPILED fn_801ED0A0
// NOT_DECOMPILED fn_801EDA60
// NOT_DECOMPILED fn_801EDC64
// NOT_DECOMPILED fn_801EDCD0
// NOT_DECOMPILED fn_801EDEA0
// NOT_DECOMPILED fn_801EE108
// NOT_DECOMPILED fn_801EE678
// NOT_DECOMPILED fn_801EE6D8
// NOT_DECOMPILED fn_801EE8D4

}
