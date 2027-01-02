/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <spm/memory.h>
#include <spm/mapdrv.h>
#include <spm/hitdrv.h>
#include <spm/effdrv.h>
#include <spm/dispdrv.h>
#include <spm/fairy.h>
#include <spm/gxsub.h>
#include <spm/mario_hit.h>
#include <spm/mario_pouch.h>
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
#include <spm/npc_dimeen_l.h>
#include <evt_cmd.h>

extern "C" {

typedef struct
{
/* 0x00 */ MapFileJoint joint;
/* 0x68 */ u8 unknown_0x68[0x6C - 0x68];
} NpcWork56D1B0Joint;
SIZE_ASSERT(NpcWork56D1B0Joint, 0x6C)

typedef struct
{
/* 0x000 */ s8 id;
/* 0x001 */ s8 unknown_0x1;
/* 0x002 */ u16 flags; // 1 active, 2 and 4 mode, 8 update hit matrices
/* 0x004 */ Vec3 position;
/* 0x010 */ Vec3 scale;
/* 0x01C */ HitObj * hits[4];
/* 0x02C */ char hitNames[4][16];
/* 0x06C */ NpcWork56D1B0Joint joints[4];
/* 0x21C */ EffEntry * effect; // dmen_box
} NpcWork56D1B0Entry;
SIZE_ASSERT(NpcWork56D1B0Entry, 0x220)

extern MapFileJoint * lbl_8041B7D0[4];

typedef struct
{
/* 0x0 */ s32 count;
/* 0x4 */ NpcWork56D1B0Entry * entries;
} NpcWork56D1B0;
SIZE_ASSERT(NpcWork56D1B0, 0x8)

extern NpcWork56D1B0 * lbl_8056D1B0;

s32 fn_801E3B48(EvtEntry * script, bool isFirstCall);
s32 fn_801E3BCC(EvtEntry * script, bool isFirstCall);
f32 fn_801C2834(NPCEntry * npc);
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_8009A984(EffEntry * entry, s32 value);
s32 fn_801E3CD4(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart);
s32 fn_801E3DCC(EvtEntry * script, bool isFirstCall);
s32 fn_801E3E90(EvtEntry * script, bool isFirstCall);
s32 fn_801E3F00(EvtEntry * script, bool isFirstCall);
void fn_801E3F24(NPCEntry * npc);
void fn_801E4108(NPCEntry * npc);
void fn_801E4150(NPCEntry * npc);

// Returns the active box with the given id, or NULL
static inline NpcWork56D1B0Entry * findBox(s32 id)
{
    s32 i;
    NpcWork56D1B0Entry * entry = lbl_8056D1B0->entries;
    for (i = 0; i < lbl_8056D1B0->count; i++, entry++)
    {
        if ((entry->flags & 1) && entry->id == id)
            return entry;
    }
    return NULL;
}

static inline void deleteBox(NpcWork56D1B0Entry * entry)
{
    entry->flags &= ~1;
    for (s32 i = 0; i < 4; i++)
        hitDelete(entry->hitNames[i]);
    effSoftDelete(entry->effect);
    entry->effect = NULL;
}

EffEntry * fn_800C0C00(s32 type, f32 x, f32 y, f32 z, f32 x2, f32 y2, f32 z2);
NpcWork56D1B0Entry * fn_801E6BC4(f32 x, f32 y, f32 z, f32 size);
void fn_801E6A14();
s32 fn_801E6410(EvtEntry * script, bool isFirstCall);
s32 fn_801E64BC(EvtEntry * script, bool isFirstCall);

static inline void getBoxMtx(NpcWork56D1B0Entry * entry, Mtx34 mtx)
{
    Mtx34 scale;
    PSMTXTrans(mtx, entry->position.x, entry->position.y, entry->position.z);
    PSMTXScale(scale, entry->scale.x, entry->scale.y, entry->scale.z);
    PSMTXConcat(mtx, scale, mtx);
}

// Ends the script in unitWork[4] and deletes all boxes
static inline void deleteBoxes(NPCEntry * npc)
{
    if (npc->unitWork[4] != 0)
    {
        evtDeleteID(npc->unitWork[4]);
        npc->unitWork[4] = 0;
        s32 i;
        NpcWork56D1B0Entry * entry = lbl_8056D1B0->entries;
        for (i = 0; i < lbl_8056D1B0->count; i++, entry++)
        {
            if (entry->flags & 1)
                deleteBox(entry);
        }
    }
}

s32 fn_801E3B48(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (npc->position.x < mario->position.x)
        npc->unitWork[7] = 4;
    else
        npc->unitWork[7] = 3;
    return EVT_RET_CONTINUE;
}

// Waits until the player's controls are off, then sets the variable to 0
s32 fn_801E3BCC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode output = script->pCurData[0];
    if (marioKeyOffChk())
    {
        evtSetValue(script, output, 0);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

void fn_801E3C24(NPCEntry * npc);
void fn_801E3CD0(NPCEntry * npc);

void fn_801E3C24(NPCEntry * npc)
{
    for (s32 i = 0; i < 3; i++)
    {
        if (npc->unitWork[5 + i] != 0)
        {
            NPCEntry * child = npcIdToPtr(npc->unitWork[5 + i]);
            if (child != NULL)
                child->unitWork[0] = 2;
            npc->unitWork[5 + i] = 0;
        }
    }
    NPCPart * part = npcGetPartById(npc, 1);
    if (part->work[9] != -1)
    {
        spsndSFXOff(part->work[9]);
        part->work[9] = -1;
    }
    if (part->work[8] != -1)
    {
        spsndSFXOff(part->work[8]);
        part->work[8] = -1;
    }
}

void fn_801E3CD0(NPCEntry * npc)
{
    fn_801E3C24(npc);
}

// Removes the NPCs whose ids are in unitWork[first] to unitWork[last]
static inline void removeChildren(NPCEntry * npc, s32 first, s32 last)
{
    NPCEntry * child;
    s32 i;
    for (i = first; i <= last; i++)
    {
        if (npc->unitWork[i] > 0)
        {
            child = npcIdToPtr(npc->unitWork[i]);
            if (child != NULL)
            {
                fn_800C7B40(0, child->position.x,
                            child->position.y + 0.5f * fn_801C2834(child), child->position.z, 2.0f);
                fn_801A9F04(child);
            }
        }
        npc->unitWork[i] = 0;
    }
}

// Called when the player catches the NPC
s32 fn_801E3CD4(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart)
{
    *target = npc;
    *targetPart = part;
    removeChildren(npc, 11, 13);
    return 2;
}

// NOT_DECOMPILED fn_801E3D94

s32 fn_801E3DCC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 i;
    BOOL removed = false;
    for (i = 11; i <= 13; i++)
    {
        if (npc->unitWork[i] > 0)
        {
            NPCEntry * child = npcIdToPtr(npc->unitWork[i]);
            if (child != NULL)
            {
                fn_800C7B40(4, child->position.x,
                            child->position.y + 0.5f * fn_801C2834(child), child->position.z, 1.0f);
                fn_801A9F04(child);
                removed = true;
            }
        }
        npc->unitWork[i] = 0;
    }
    if (removed)
        npc->unitWork[14] = 3;
    return EVT_RET_CONTINUE;
}

s32 fn_801E3E90(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    memset(lbl_8056D1B0, 0, sizeof(NpcWork56D1B0));
    lbl_8056D1B0->count = 32;
    lbl_8056D1B0->entries = (NpcWork56D1B0Entry *) __memAlloc(
        HEAP_MAP, lbl_8056D1B0->count * sizeof(NpcWork56D1B0Entry));
    memset(lbl_8056D1B0->entries, 0, lbl_8056D1B0->count * sizeof(NpcWork56D1B0Entry));
    return EVT_RET_CONTINUE;
}

s32 fn_801E3F00(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_801E6A14();
    return EVT_RET_BLOCK_WEAK;
}

// Ends the scripts of the NPC and removes everything it created. Clones keep the shared entries.
void fn_801E3F24(NPCEntry * npc)
{
    evtDeleteID(npc->unitWork[3]);
    npc->unitWork[3] = 0;
    deleteBoxes(npc);
    switch (npc->tribeId)
    {
        case NPC_DIMENTIO_STG3_CLONE:
        case NPC_DIMENTIO_STG5_CLONE:
        case NPC_DIMENTIO_STG8_CLONE:
            break;
        default:
            if (lbl_8056D1B0->entries != NULL)
            {
                __memFree(HEAP_MAP, lbl_8056D1B0->entries);
                lbl_8056D1B0->entries = NULL;
            }
            break;
    }
    removeChildren(npc, 11, 13);
    removeChildren(npc, 5, 7);
}

void fn_801E4108(NPCEntry * npc)
{
    if (npc->unitWork[7] != 0)
    {
        fn_8009A984((EffEntry *) npc->unitWork[7], 1);
        npc->unitWork[7] = 0;
    }
}

void fn_801E4150(NPCEntry * npc)
{
    if (npc->unitWork[7] != 0)
    {
        fn_8009A984((EffEntry *) npc->unitWork[7], 0);
        npc->unitWork[7] = 0;
    }
    fn_801A9F04(npc);
}

s32 npc_dimeen_l_determine_move_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtVar outX = args[0];
    EvtVar outY = args[1];
    EvtVar outZ = args[2];
    MarioWork * mario = marioGetPtr();
    Vec3 pos;
    pos = mario->position;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    while (true)
    {
        pos.x = mario->position.x + irand(400) - 200.0f;
        if (pos.x <= -350.0f || pos.x >= 350.0f)
            continue;
        if (irand(100) < 67)
            pos.y = 20.0f + 10.0f * irand(4);
        else
            pos.y = 40.0f + 32.0f * irand(3);
        if (!npc->flippedTo3d)
        {
            if (fabsf(pos.x - mario->position.x) <= 100.0f && pos.y <= 80.0f)
                continue;
        }
        else
        {
            if (distABf(pos.x, pos.z, mario->position.x, mario->position.z) <= 120.0f && pos.y <= 80.0f)
                continue;
        }
        break;
    }
    evtSetFloat(script, outX, pos.x);
    evtSetFloat(script, outY, pos.y);
    evtSetFloat(script, outZ, pos.z);
    return EVT_RET_CONTINUE;
}
s32 fn_801E4428(EvtEntry * script, bool isFirstCall);

s32 fn_801E4428(EvtEntry * script, bool isFirstCall)
{
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    s32 partId = evtGetValue(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * child;
    MiscSetupDataV6 * setup = &data;
    s32 count;
    s32 i;
    switch (npc->tribeId)
    {
        case NPC_DIMENTIO_STG3_CLONE:
        case NPC_DIMENTIO_STG5_CLONE:
        case NPC_DIMENTIO_STG8_CLONE:
            count = 3;
            break;
        default:
            count = 1;
            if (npc->unitWork[11] > 0)
                count = 3;
            break;
    }

    if (isFirstCall)
    {
        NPCPart * part = npcGetPartById(npc, partId);
        // US0 looks up the target but positions the magic relative to the part.
        evtNpcNameToPtr(script, "target");
        Vec3 pos;
        pos.x = part->position.x;
        pos.y = part->position.y;
        pos.z = part->position.z;
        pos.y += 30.0f + fn_801C2834(npc);
        memset(&data, 0, sizeof(data));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (u32) npc->axisMovementUnit;
        setup->unknown_0x54 = (u32) npc->flippedTo3d;
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        npc->unitWork[5] = 0;
        npc->unitWork[6] = 0;
        npc->unitWork[7] = 0;
        script->tempS[0] = 0;
        script->tempS[1] = 0;
        script->tempS[2] = 0;
        for (i = 0; i < count; i++)
        {
            if (count <= 1)
                setup->unitWork[1] = 0;
            else
                setup->unitWork[1] = i + 1;
            switch (npc->tribeId)
            {
                case NPC_DIMENTIO_STG5:
                case NPC_DIMENTIO_STG5_CLONE:
                    child = npcEntryFromSetupEnemy(0, &pos, 403, setup);
                    break;
                case NPC_DIMENTIO_STG8:
                case NPC_DIMENTIO_STG8_CLONE:
                    child = npcEntryFromSetupEnemy(0, &pos, 404, setup);
                    break;
                default:
                    child = npcEntryFromSetupEnemy(0, &pos, 143, setup);
                    break;
            }
            switch (i)
            {
                case 0:
                    script->tempS[0] = child->onSpawnEvtId;
                    npc->unitWork[5] = child->id;
                    break;
                case 1:
                    script->tempS[1] = child->onSpawnEvtId;
                    npc->unitWork[6] = child->id;
                    break;
                case 2:
                    script->tempS[2] = child->onSpawnEvtId;
                    npc->unitWork[7] = child->id;
                    break;
            }
            if (!marioCheck3d())
                child->flippedTo3d = 0;
            else
                child->flippedTo3d = 1;
            child->unitWork[8] = npc->id;
            npcFinishFlipInstant(child);
            spsndSFXOn_3D("SFX_BS_DMN_MAGIC_EFFECT1", &pos);
        }
    }

    BOOL ready = true;
    for (i = 0; i < count; i++)
    {
        // The tribe check above limits the count to one or three.
        s32 * spawnId;
        switch (i)
        {
            case 0:
                child = npcIdToPtr(npc->unitWork[5]);
                spawnId = &script->tempS[0];
                break;
            case 1:
                child = npcIdToPtr(npc->unitWork[6]);
                spawnId = &script->tempS[1];
                break;
            case 2:
                child = npcIdToPtr(npc->unitWork[7]);
                spawnId = &script->tempS[2];
                break;
        }
        if (child != NULL && *spawnId != 0)
        {
            if (evtCheckID(*spawnId))
                ready = false;
            else
            {
                *spawnId = 0;
                EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
                entry->ownerNPC = child;
                child->unkEvtId = entry->id;
                child->elapsedTicks = 0;
            }
        }
    }
    return ready ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}
static inline void startClone(EvtEntry * script, NPCEntry * npc, s32 index, BOOL & ready)
{
    if (script->tempS[index] != 0)
    {
        if (evtCheckID(script->tempS[index]))
            ready = false;
        else
        {
            script->tempS[index] = 0;
            NPCEntry * child = npcIdToPtr(npc->unitWork[11 + index]);
            EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
            entry->ownerNPC = child;
            child->unkEvtId = entry->id;
            child->elapsedTicks = 0;
        }
    }
}

static inline f32 cloneCos(f32 angle)
{
    return (f32) cos(DEG_TO_RAD(reviseAngle(angle)));
}

static inline f32 cloneSin(f32 angle)
{
    return (f32) sin(DEG_TO_RAD(reviseAngle(angle)));
}

s32 fn_801E4788(EvtEntry * script, bool isFirstCall);

s32 fn_801E4788(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    Vec3 positions[4];
    EvtScriptCode * args = script->pCurData;
    EvtVar outX = args[0];
    EvtVar outY = args[1];
    EvtVar outZ = args[2];

    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        switch (npc->tribeId)
        {
            case NPC_DIMENTIO_STG5:
                script->tempS[4] = 2;
                break;
            case NPC_DIMENTIO_STG8:
                if (irand(99) < 65)
                    script->tempS[4] = 2;
                else
                    script->tempS[4] = 1;
                if (npc->unitWork[15] < 10)
                    npc->unitWork[15]++;
                break;
            default:
                script->tempS[4] = 1;
                break;
        }

        // tempS[4] counts the clones. Dimentio occupies the remaining position.
        s32 order[4] = {0, 1, 2, 3};
        Vec3 center;
        center.x = mario->position.x;
        center.z = mario->position.z;
        center.y = 110.0f;
        if (center.x < -260.0f)
            center.x = -260.0f;
        if (center.x > 260.0f)
            center.x = 260.0f;
        if (center.z < -80.0f)
            center.z = -80.0f;
        if (center.z > 80.0f)
            center.z = 80.0f;

        switch (script->tempS[4])
        {
            case 1:
                positions[0] = center;
                positions[1] = center;
                if (!npc->flippedTo3d)
                {
                    positions[0].x -= 100.0f;
                    positions[1].x += 100.0f;
                }
                else
                {
                    positions[0].z -= 100.0f;
                    positions[1].z += 100.0f;
                }
                // US0 consumes this draw even though the shuffle below replaces the order.
                if (irand(99) < 50)
                {
                    s32 tmp = order[0];
                    order[0] = order[1];
                    order[1] = tmp;
                }
                break;
            case 2:
            {
                positions[0] = center;
                positions[1] = center;
                positions[2] = center;
                f32 angle = irand(359);
                positions[0].y += 100.0f * cloneCos(angle);
                positions[1].y += 100.0f * cloneCos(120.0f + angle);
                positions[2].y += 100.0f * cloneCos(240.0f + angle);
                if (!npc->flippedTo3d)
                {
                    positions[0].x += 100.0f * cloneSin(angle);
                    positions[1].x += 100.0f * cloneSin(120.0f + angle);
                    positions[2].x += 100.0f * cloneSin(240.0f + angle);
                }
                else
                {
                    positions[0].z += 100.0f * cloneSin(angle);
                    positions[1].z += 100.0f * cloneSin(120.0f + angle);
                    positions[2].z += 100.0f * cloneSin(240.0f + angle);
                }
                break;
            }
            case 3:
            {
                positions[0] = center;
                positions[1] = center;
                positions[2] = center;
                positions[3] = center;
                f32 angle = irand(359);
                positions[0].y += 100.0f * cloneCos(angle);
                positions[1].y += 100.0f * cloneCos(90.0f + angle);
                positions[2].y += 100.0f * cloneCos(180.0f + angle);
                positions[3].y += 100.0f * cloneCos(270.0f + angle);
                if (!npc->flippedTo3d)
                {
                    positions[0].x += 100.0f * cloneSin(angle);
                    positions[1].x += 100.0f * cloneSin(90.0f + angle);
                    positions[2].x += 100.0f * cloneSin(180.0f + angle);
                    positions[3].x += 100.0f * cloneSin(270.0f + angle);
                }
                else
                {
                    positions[0].z += 100.0f * cloneSin(angle);
                    positions[1].z += 100.0f * cloneSin(90.0f + angle);
                    positions[2].z += 100.0f * cloneSin(180.0f + angle);
                    positions[3].z += 100.0f * cloneSin(270.0f + angle);
                }
                break;
            }
        }

        for (s32 i = 0; i < script->tempS[4] + 1; i++)
        {
            BOOL unique;
            s32 slot;
            do
            {
                unique = true;
                slot = irand(script->tempS[4]);
                for (s32 j = 0; j < i; ++j)
                {
                    if (slot == order[j])
                    {
                        unique = false;
                        break;
                    }
                }
            } while (!unique);
            order[i] = slot;
        }
        evtSetFloat(script, outX, positions[order[0]].x);
        evtSetFloat(script, outY, positions[order[0]].y);
        evtSetFloat(script, outZ, positions[order[0]].z);
        script->tempS[0] = 0;
        script->tempS[1] = 0;
        script->tempS[2] = 0;
        for (s32 i = 0; i < script->tempS[4]; i++)
        {
            Vec3 pos = positions[order[i + 1]];
            memset(&data, 0, sizeof(data));
            setup->unknown_0x04 = 4000;
            setup->unknown_0x08 = 4000;
            setup->unknown_0x50 = (u32) npc->axisMovementUnit;
            setup->unknown_0x54 = (u32) npc->flippedTo3d;
            setup->unknown_0x58 = 0xffffff;
            setup->gravityRotation = npc->gravRotation;
            switch (npc->tribeId)
            {
                case NPC_DIMENTIO_STG5:
                    child = npcEntryFromSetupEnemy(0, &pos, 406, setup);
                    break;
                case NPC_DIMENTIO_STG8:
                    child = npcEntryFromSetupEnemy(0, &pos, 407, setup);
                    break;
                default:
                    child = npcEntryFromSetupEnemy(0, &pos, 405, setup);
                    break;
            }
            npcFinishFlipInstant(child);
            switch (i)
            {
                case 0:
                    script->tempS[0] = child->onSpawnEvtId;
                    break;
                case 1:
                    script->tempS[1] = child->onSpawnEvtId;
                    break;
                case 2:
                    script->tempS[2] = child->onSpawnEvtId;
                    break;
            }
            npc->unitWork[11 + i] = child->id;
        }
    }

    BOOL ready = true;
    startClone(script, npc, 0, ready);
    startClone(script, npc, 1, ready);
    startClone(script, npc, 2, ready);
    return ready ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

void fn_800C0D50(EffEntry * entry, const Vec3 * scale);
void fn_800C0D70(EffEntry * entry, bool drawFaces);
BOOL fn_8012A634();
s32 fn_80175E3C();
s32 fn_801E5134(EvtEntry * script, bool isFirstCall);
s32 fn_801E5208(EvtEntry * script, bool isFirstCall);
s32 fn_801E52C4(EvtEntry * script, bool isFirstCall);
s32 fn_801E5388(EvtEntry * script, bool isFirstCall);
s32 fn_801E5468(EvtEntry * script, bool isFirstCall);

// Returns whether the player can be locked in a box, for example not while changing the character
s32 fn_801E5134(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    MarioWork * mario = marioGetPtr();
    evtSetValue(script, result, 1);
    if (fn_80175E3C())
    {
        evtSetValue(script, result, 0);
        return EVT_RET_CONTINUE;
    }
    if (!fn_8012A634())
    {
        evtSetValue(script, result, 0);
        return EVT_RET_CONTINUE;
    }
    if (mario->motionId == MOT_CHAR_CHANGE || mario->motionId == MOT_FAIRY_CHANGE)
    {
        evtSetValue(script, result, 0);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_CONTINUE;
}

// Creates a box around the player and returns its id. Requires a free slot.
s32 fn_801E5208(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    MarioWork * mario = marioGetPtr();
    Vec3 pos;
    pos.x = mario->position.x;
    pos.y = mario->position.y;
    pos.z = mario->position.z;
    if (pos.y >= 75.0f)
        pos.y = 75.0f;
    NpcWork56D1B0Entry * entry = fn_801E6BC4(pos.x, pos.y, pos.z, 50.0f);
    evtSetValue(script, result, entry->id);
    entry->flags |= 2;
    entry->flags &= ~4;
    fn_800C0D70(entry->effect, false);
    return EVT_RET_CONTINUE;
}

// The delete and resize commands require an active box id.
s32 fn_801E52C4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NpcWork56D1B0Entry * entry = findBox(evtGetValue(script, args[0]));
    deleteBox(entry);
    return EVT_RET_CONTINUE;
}

// Changes the size of a box
s32 fn_801E5388(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 scale = evtGetFloat(script, args[1]);
    marioGetPtr(); // the original doesn't use the result
    NpcWork56D1B0Entry * entry = findBox(id);
    entry->scale = (Vec3) {scale, scale, scale};
    entry->flags |= 8;
    fn_800C0D50(entry->effect, &entry->scale);
    return EVT_RET_CONTINUE;
}

// Changes the mode of a box. Only mode 2 draws its faces.
s32 fn_801E5468(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    s32 mode = evtGetValue(script, args[1]);
    marioGetPtr(); // the original doesn't use the result
    NpcWork56D1B0Entry * entry = findBox(id);
    if (entry == NULL)
        return EVT_RET_CONTINUE;
    switch (mode)
    {
        case 1:
            entry->flags &= ~6;
            fn_800C0D70(entry->effect, false);
            break;
        case 2:
            entry->flags &= ~2;
            entry->flags |= 4;
            fn_800C0D70(entry->effect, true);
            break;
        default:
            entry->flags |= 2;
            entry->flags &= ~4;
            fn_800C0D70(entry->effect, false);
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801E5584(EvtEntry * script, bool isFirstCall);
s32 fn_801E5634(EvtEntry * script, bool isFirstCall);
s32 fn_801E56D4(EvtEntry * script, bool isFirstCall);
s32 fn_801E57A8(EvtEntry * script, bool isFirstCall);

// Returns unknown_0x1 of a box, or -1 if it doesn't exist
s32 fn_801E5584(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    EvtScriptCode result = args[1];
    NpcWork56D1B0Entry * entry = findBox(id);
    if (entry != NULL)
        evtSetValue(script, result, entry->unknown_0x1);
    else
        evtSetValue(script, result, -1);
    return EVT_RET_CONTINUE;
}

s32 fn_801E5634(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    NpcWork56D1B0Entry * entry = findBox(id);
    if (entry != NULL)
        entry->unknown_0x1 = (s8) value;
    return EVT_RET_CONTINUE;
}

// Returns the position of a box
s32 fn_801E56D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    EvtScriptCode varX = args[1];
    EvtScriptCode varY = args[2];
    EvtScriptCode varZ = args[3];
    NpcWork56D1B0Entry * entry = findBox(id);
    if (entry != NULL)
    {
        evtSetFloat(script, varX, entry->position.x);
        evtSetFloat(script, varY, entry->position.y);
        evtSetFloat(script, varZ, entry->position.z);
    }
    return EVT_RET_CONTINUE;
}

// Moves a point up by half the height of a box and returns the scale of the box, 1 for 100 units
s32 fn_801E57A8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    EvtScriptCode varX = args[1];
    f32 y = evtGetFloat(script, args[2]);
    EvtScriptCode varY = args[2];
    f32 z = evtGetFloat(script, args[3]);
    EvtScriptCode varZ = args[3];
    EvtScriptCode varScale = args[4];
    NpcWork56D1B0Entry * entry = findBox(id);
    if (entry != NULL)
    {
        f32 scale = 0.01f * entry->scale.y;
        y += 0.5f * (100.0f * scale);
        evtSetFloat(script, varX, x);
        evtSetFloat(script, varY, y);
        evtSetFloat(script, varZ, z);
        evtSetFloat(script, varScale, scale);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8012AA1C();
s32 fn_8012C42C();
BOOL fn_801E5904(NpcWork56D1B0Entry * entry);
s32 fn_801E5A7C(EvtEntry * script, bool isFirstCall);
s32 fn_801E5B38(EvtEntry * script, bool isFirstCall);
s32 fn_801E63A4(EvtEntry * script, bool isFirstCall);

// Returns whether the player touches a box. The depth only counts in 3D.
BOOL fn_801E5904(NpcWork56D1B0Entry * entry)
{
    MarioWork * mario = marioGetPtr();
    s32 useZ = 1;
    if (!marioCheck3d())
        useZ = 0;
    f32 height = 5.0f + fn_80130E40();
    f32 width = 5.0f + fn_80130D24();
    if (fn_8012AA1C())
    {
        height *= 0.1f;
        width *= 0.1f;
    }
    if (entry != NULL)
    {
        if (mario->position.x + 0.5f * width <= entry->position.x - 0.5f * entry->scale.x ||
            mario->position.x - 0.5f * width >= entry->position.x + 0.5f * entry->scale.x)
            return false;
        if (useZ == 1)
        {
            if (mario->position.z + 0.5f * width <= entry->position.z - 0.5f * entry->scale.z ||
                mario->position.z - 0.5f * width >= entry->position.z + 0.5f * entry->scale.z)
                return false;
        }
        if (mario->position.y <= entry->position.y - 0.5f * entry->scale.y ||
            mario->position.y >= entry->position.y + entry->scale.y - height)
            return false;
        return true;
    }
    return false;
}

// Returns whether the player touches the box with the given id
s32 fn_801E5A7C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    EvtScriptCode result = args[1];
    if (fn_801E5904(findBox(id)))
        evtSetValue(script, result, 1);
    else
        evtSetValue(script, result, 0);
    return EVT_RET_CONTINUE;
}

// Returns whether the player touches any box
s32 fn_801E5B38(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    evtSetValue(script, result, 0);
    s32 i;
    NpcWork56D1B0Entry * entry = lbl_8056D1B0->entries;
    for (i = 0; i < lbl_8056D1B0->count; i++, entry++)
    {
        if ((entry->flags & 1) && fn_801E5904(entry))
        {
            evtSetValue(script, result, 1);
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_CONTINUE;
}

DispEntry * fn_8005B40C();
f32 fn_801C2834(NPCEntry * npc);
void fn_801E5BEC(NPCEntry * npc);
DispCallback fn_801E5E9C;

// Part 3 moves toward the Pixl, then carries it beside the NPC.
void fn_801E5BEC(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 3);
    f32 step = 200.0f * npc->deltaSeconds;
    FairyEntry * fairy = fairyIdToPtr(0);
    Vec3 target, delta;
    switch (part->work[1])
    {
        case 0:
        {
            target = fairy->position;
            f32 t = 0.5f;
            target.x = fairy->position.x * (1.0f - t) + part->position.x * t;
            target.y = fairy->position.y * (1.0f - t) + part->position.y * t;
            target.z = fairy->position.z * (1.0f - t) + part->position.z * t;
            break;
        }
        case 1:
        default:
            target = npc->position;
            target.y += 5.0f + fn_801C2834(npc);
            target.x += 15.0f * npc->axisMovementUnit;
            break;
    }
    PSVECSubtract(&target, &part->position, &delta);
    if (fabsf(delta.x) > step)
        delta.x = delta.x * step / fabsf(delta.x);
    if (fabsf(delta.y) > step)
        delta.y = delta.y * step / fabsf(delta.y);
    if (fabsf(delta.z) > step)
        delta.z = delta.z * step / fabsf(delta.z);
    part->position.x += delta.x;
    part->position.y += delta.y;
    part->position.z += delta.z;
    if (part->work[1] == 1)
        fairy->position = part->position;

    switch (part->work[2])
    {
        case 0:
            break;
        case 1:
            part->work[2] = 2;
            part->workF[3] = 0.0f;
            part->workF[4] = 0.5f;
            part->position = fairy->position;
            // fall through
        case 2:
            part->workF[3] += npc->deltaSeconds;
            if (part->workF[3] >= part->workF[4])
            {
                part->workF[3] = part->workF[4];
                part->work[2] = 3;
            }
            // fall through
        case 3:
            dispEntry(CAM_ID_3D, 10, 0.0f, fn_801E5E9C, npc);
            break;
    }
}

void fn_801E5E9C(s32 cameraId, void * param)
{
    DispEntry * disp = fn_8005B40C();
    NPCPart * part = npcGetPartById((NPCEntry *) param, 3);
    f32 t = part->workF[3] / part->workF[4];
    if ((u8) disp->renderMode == 10)
    {
        mapResetPaperAmbColor();
        Vec3 center, start, end;
        center = part->position;
        center.y += 15.0f;

        f32 size = 30.0f;
        start.x = center.x - 0.5f * size;
        start.y = center.y + 0.5f * size;
        start.z = center.z - 0.5f * size;
        end.x = start.x + size * t;
        end.y = start.y - size * t;
        end.z = start.z + size * t;

        gxsubInit_Cam(camGetPtr(cameraId));
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZCompLoc(true);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZMode(true, GX_LEQUAL, false);
        GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, 255});
        GXSetLineWidth(10, 0);
        GXLoadPosMtxImm(camGetPtr(cameraId)->viewMtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        // Each face emits four independent line segments, including the shared edges.
        GXBegin(GX_LINES, GX_VTXFMT0, 32);

        GXPosition3f32(start.x, start.y, start.z);
        GXPosition3f32(end.x, start.y, start.z);
        GXPosition3f32(end.x, start.y, start.z);
        GXPosition3f32(end.x, end.y, start.z);
        GXPosition3f32(end.x, end.y, start.z);
        GXPosition3f32(start.x, end.y, start.z);
        GXPosition3f32(start.x, end.y, start.z);
        GXPosition3f32(start.x, start.y, start.z);

        GXPosition3f32(start.x, start.y, end.z);
        GXPosition3f32(end.x, start.y, end.z);
        GXPosition3f32(end.x, start.y, end.z);
        GXPosition3f32(end.x, end.y, end.z);
        GXPosition3f32(end.x, end.y, end.z);
        GXPosition3f32(start.x, end.y, end.z);
        GXPosition3f32(start.x, end.y, end.z);
        GXPosition3f32(start.x, start.y, end.z);

        GXPosition3f32(start.x, start.y, start.z);
        GXPosition3f32(start.x, start.y, end.z);
        GXPosition3f32(start.x, start.y, end.z);
        GXPosition3f32(start.x, end.y, end.z);
        GXPosition3f32(start.x, end.y, end.z);
        GXPosition3f32(start.x, end.y, start.z);
        GXPosition3f32(start.x, end.y, start.z);
        GXPosition3f32(start.x, start.y, start.z);

        GXPosition3f32(end.x, start.y, start.z);
        GXPosition3f32(end.x, start.y, end.z);
        GXPosition3f32(end.x, start.y, end.z);
        GXPosition3f32(end.x, end.y, end.z);
        GXPosition3f32(end.x, end.y, end.z);
        GXPosition3f32(end.x, end.y, start.z);
        GXPosition3f32(end.x, end.y, start.z);
        GXPosition3f32(end.x, start.y, start.z);
        GXEnd();
    }
}

// NOT_DECOMPILED fn_801E61C4

void fn_8012C320();
s32 fn_801E6290(EvtEntry * script, bool isFirstCall);
s32 fn_801E6320(EvtEntry * script, bool isFirstCall);

s32 fn_801E6290(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 value = evtGetValue(script, script->pCurData[0]);
    NPCPart * part = npcGetPartById(npc, 1);
    for (s32 i = 12; i < 14; i++)
    {
        if (part->work[i] == -1)
        {
            part->work[i] = value;
            fn_8012C320();
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801E6320(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode result = script->pCurData[0];
    s32 available = 0;
    NPCPart * part = npcGetPartById(npc, 1);
    for (s32 i = 12; i < 14; i++)
    {
        if (part->work[i] == -1)
            available++;
    }
    evtSetValue(script, result, available);
    return EVT_RET_CONTINUE;
}

s32 fn_801E63A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    if (fn_8012C42C())
        evtSetValue(script, result, 1);
    else
        evtSetValue(script, result, 0);
    return EVT_RET_CONTINUE;
}

s32 fn_801E6410(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    deleteBoxes(npc);
    return EVT_RET_CONTINUE;
}

// Removes all magic projectiles of Dimentio that aren't already disappearing
s32 fn_801E64BC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && npc->moveMode != NPC_MOVE_DEATH &&
            npc->moveMode != NPC_MOVE_DEATH_3D && !(npc->flag8 & 0x80000000) &&
            (npc->tribeId == NPC_DIMENTIO_STG3_MAGIC || npc->tribeId == NPC_DIMENTIO_STG5_MAGIC ||
             npc->tribeId == NPC_DIMENTIO_STG8_MAGIC))
            fn_801A9F04(npc);
    }
    return EVT_RET_CONTINUE;
}

// Updates the walls of all boxes
void fn_801E6A14()
{
    s32 i;
    NpcWork56D1B0Entry * entry = lbl_8056D1B0->entries;
    for (i = 0; i < lbl_8056D1B0->count; i++, entry++)
    {
        if (entry->flags & 1)
        {
            if (entry->flags & 2)
            {
                for (s32 j = 0; j < 4; j++)
                    entry->hits[j]->flags |= HITOBJ_FLAG_DISABLE;
            }
            else if (!(entry->flags & 4))
            {
                entry->hits[0]->flags |= HITOBJ_FLAG_DISABLE;
                entry->hits[1]->flags |= HITOBJ_FLAG_DISABLE;
                entry->hits[2]->flags &= ~HITOBJ_FLAG_DISABLE;
                entry->hits[3]->flags &= ~HITOBJ_FLAG_DISABLE;
            }
            else
            {
                entry->hits[0]->flags &= ~HITOBJ_FLAG_DISABLE;
                entry->hits[1]->flags &= ~HITOBJ_FLAG_DISABLE;
                entry->hits[2]->flags |= HITOBJ_FLAG_DISABLE;
                entry->hits[3]->flags |= HITOBJ_FLAG_DISABLE;
            }
            if (entry->flags & 8)
            {
                Mtx34 mtx;
                getBoxMtx(entry, mtx);
                for (s32 j = 0; j < 4; j++)
                    hitReCalcMatrix(entry->hits[j], mtx);
            }
        }
    }
}

// Creates a box with four walls. Returns NULL if all entries are in use.
NpcWork56D1B0Entry * fn_801E6BC4(f32 x, f32 y, f32 z, f32 size)
{
    s32 i;
    NpcWork56D1B0Entry * entry = lbl_8056D1B0->entries;
    for (i = 0; i < lbl_8056D1B0->count; i++, entry++)
    {
        if (!(entry->flags & 1))
            break;
    }
    if (i >= lbl_8056D1B0->count)
        return NULL;

    entry->id = (s8) i;
    entry->flags = 1;
    entry->position = (Vec3) {x, y, z};
    entry->scale = (Vec3) {size, size, size};
    entry->unknown_0x1 = 0;

    Mtx34 mtx;
    getBoxMtx(entry, mtx);
    for (s32 j = 0; j < 4; j++)
    {
        memcpy(&entry->joints[j].joint, lbl_8041B7D0[j], sizeof(MapFileJoint));
        sprintf(entry->hitNames[j], "アタリ_%d_%d", i, j);
        entry->joints[j].joint.name = entry->hitNames[j];
        entry->hits[j] = hitEntryMOBJ(&entry->joints[j].joint, mtx);
    }
    entry->effect = fn_800C0C00(0, entry->position.x, entry->position.y, entry->position.z,
                                entry->scale.x, entry->scale.y, entry->scale.z);
    return entry;
}

void fn_801E6D6C(NPCEntry * npc, Vec3 * min, Vec3 * max);

void fn_801E6D6C(NPCEntry * npc, Vec3 * min, Vec3 * max)
{
    (void) npc;
    min->x -= 15.0f;
    max->x += 15.0f;
    min->y -= 5.0f;
    max->y += 20.0f;
    min->z -= 5.0f;
    max->z += 5.0f;
}

EffEntry * fn_8009A6F0(f32 x, f32 y, f32 z);
void fn_8009A978(EffEntry * entry, s32 evtId, const char * name);
void fn_8012C3D0();
void fn_801E3C24(NPCEntry * npc);
s32 fn_801E6568(EvtEntry * script, bool isFirstCall);
s32 fn_801E6590(EvtEntry * script, bool isFirstCall);
s32 fn_801E65B4(EvtEntry * script, bool isFirstCall);
s32 fn_801E6648(EvtEntry * script, bool isFirstCall);
s32 fn_801E6DC4(EvtEntry * script, bool isFirstCall);

s32 fn_801E6568(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_801E3C24((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_801E6590(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_8012C3D0();
    return EVT_RET_CONTINUE;
}

// Creates the magic effect at a position and attaches it to the NPC
s32 fn_801E65B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EffEntry * effect = fn_8009A6F0(x, y, z);
    npc->unitWork[7] = (s32) effect;
    fn_8009A978(effect, -1, npc->name);
    return EVT_RET_CONTINUE;
}

// Returns 0 if the NPC in unitWork[8] is walking and has this NPC in unitWork[5] to [7], else 1
s32 fn_801E6648(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode output = args[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, output, 1);
    if (npc->unitWork[8] == 0)
        return EVT_RET_CONTINUE;
    NPCEntry * parent = npcIdToPtr(npc->unitWork[8]);
    if (parent == NULL)
        return EVT_RET_CONTINUE;
    if (parent->moveMode != NPC_MOVE_WALK)
        return EVT_RET_CONTINUE;
    if (parent->unitWork[5] != npc->id && parent->unitWork[6] != npc->id &&
        parent->unitWork[7] != npc->id)
        return EVT_RET_CONTINUE;
    evtSetValue(script, output, 0);
    return EVT_RET_CONTINUE;
}

s32 fn_801E6718(EvtEntry * script, bool isFirstCall);

s32 fn_801E6718(EvtEntry * script, bool isFirstCall)
{
    s32 mode = evtGetValue(script, script->pCurData[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 & elapsed = npc->unitWorkF[6];
    if (isFirstCall)
    {
        Vec3 pos = npc->position;
        Vec3 target = marioGetPtr()->position;
        if (mode == 0)
        {
            Vec3 dir;
            Mtx34 trans, rot;
            target.y += 20.0f;
            PSVECSubtract(&target, &pos, &dir);
            PSVECNormalize(&dir, &dir);
            switch (npc->unitWork[1])
            {
                case 1:
                    PSMTXTrans(trans, dir.x, dir.y, dir.z);
                    if (!npc->flippedTo3d)
                        PSMTXRotRad(DEG_TO_RAD(45.0f), rot, 'z');
                    else
                        PSMTXRotRad(DEG_TO_RAD(45.0f), rot, 'x');
                    PSMTXConcat(rot, trans, trans);
                    dir.x = trans[0][3];
                    dir.y = trans[1][3];
                    dir.z = trans[2][3];
                    PSVECNormalize(&dir, &dir);
                    break;
                case 2:
                    // The middle shot travels directly toward the player.
                    break;
                case 3:
                    PSMTXTrans(trans, dir.x, dir.y, dir.z);
                    if (!npc->flippedTo3d)
                        PSMTXRotRad(DEG_TO_RAD(reviseAngle(-45.0f)), rot, 'z');
                    else
                        PSMTXRotRad(DEG_TO_RAD(reviseAngle(-45.0f)), rot, 'x');
                    PSMTXConcat(rot, trans, trans);
                    dir.x = trans[0][3];
                    dir.y = trans[1][3];
                    dir.z = trans[2][3];
                    PSVECNormalize(&dir, &dir);
                    break;
            }
            npc->unitWorkF[5] = 200.0f;
            elapsed = 0.0f;
            npc->unitWorkF[2] = dir.x;
            npc->unitWorkF[3] = dir.y;
            npc->unitWorkF[4] = dir.z;
        }
        else
        {
            npc->unitWorkF[5] = 200.0f;
            elapsed = 0.0f;
            npc->unitWorkF[2] = -1.0f * npc->unitWorkF[2];
            npc->unitWorkF[3] = -1.0f * npc->unitWorkF[3];
            npc->unitWorkF[4] = -1.0f * npc->unitWorkF[4];
        }
    }
    if (npc->unknown_0x40c || npc->unknown_0x408 || npc->unknown_0x410)
        return EVT_RET_CONTINUE;
    elapsed += npc->deltaSeconds;
    npc->moveDelta.x += npc->unitWorkF[2] * (npc->unitWorkF[5] * npc->deltaSeconds);
    npc->moveDelta.y += npc->unitWorkF[3] * (npc->unitWorkF[5] * npc->deltaSeconds);
    npc->moveDelta.z += npc->unitWorkF[4] * (npc->unitWorkF[5] * npc->deltaSeconds);
    if (elapsed > 5.0f)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

// Waits for a time in milliseconds. NPC_DIMENTIO_STG8 only waits half as long.
s32 fn_801E6DC4(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 time = evtGetValue(script, args[0]);
    if (npc == NULL)
        return EVT_RET_CONTINUE_WEAK;
    if (isFirstCall)
    {
        f32 scale = 1.0f;
        switch (npc->tribeId)
        {
            case NPC_DIMENTIO_STG8:
                scale = 0.5f;
                break;
        }
        script->tempF[0] = 0.001f * time * scale;
    }
    script->tempF[0] -= npc->deltaSeconds;
    if (script->tempF[0] <= 0.0f)
        return EVT_RET_CONTINUE_WEAK;
    return EVT_RET_BLOCK_WEAK;
}

void fn_801CB580(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801E3B9C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801E3BB4(NPCEntry * npc, NPCPart * part, Vec3 * pos);

void fn_801E3B9C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->unitWork[12] = 1;
    npc->unitWorkF[1] = -npc->unitWorkF[1];
    fn_801CB580(npc, part, pos);
}

void fn_801E3BB4(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->unitWork[12] = 1;
    npc->unitWorkF[1] = -npc->unitWorkF[1];
    fn_801CB814(npc, part, pos);
}

}
