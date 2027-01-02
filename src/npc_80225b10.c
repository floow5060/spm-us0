/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/evt_npc.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/animdrv.h>
#include <spm/dispdrv.h>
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


typedef struct
{
/* 0x000 */ u16 flags;
/* 0x002 */ u8 unknown_0x2[0x4 - 0x2];
/* 0x004 */ s32 state;
/* 0x008 */ f32 fraction;
/* 0x00C */ s32 segment;
/* 0x010 */ Vec3 points[16];
/* 0x0D0 */ Vec3 origin;
/* 0x0DC */ NPCPart * parts[15];
/* 0x118 */ s32 soundId; // -1 if no sound is playing
/* 0x11C */ u8 unknown_0x11c[0x120 - 0x11C];
} NpcWork56DA30Slot;
SIZE_ASSERT(NpcWork56DA30Slot, 0x120)

typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ s32 state;
/* 0x08 */ Vec3 position;
/* 0x14 */ f32 fraction; // 0 selects offsetB, 1 selects offsetA
/* 0x18 */ Vec3 rotation; // only z is used for drawing
/* 0x24 */ s32 poseIndex;
/* 0x28 */ u8 unknown_0x28[0x30 - 0x28];
} NpcWork56DA30Entry;
SIZE_ASSERT(NpcWork56DA30Entry, 0x30)

typedef struct
{
/* 0x000 */ NpcWork56DA30Entry entries[18];
/* 0x360 */ s32 unknown_0x360;
/* 0x364 */ u32 flags;
} NpcWork56DA30Face;
SIZE_ASSERT(NpcWork56DA30Face, 0x368)

typedef struct
{
/* 0x00 */ Vec3 offsetA;
/* 0x0C */ Vec3 offsetB;
/* 0x18 */ f32 angleZ;
/* 0x1C */ s32 poseIndex;
} NpcWork56DA30Offsets;
SIZE_ASSERT(NpcWork56DA30Offsets, 0x20)

extern NpcWork56DA30Offsets lbl_80484C50[];

typedef struct
{
/* 0x000 */ u16 flags;
/* 0x002 */ u8 unknown_0x2[0x4 - 0x2];
/* 0x004 */ s32 poseIds[7];
/* 0x020 */ NPCEntry * npc;
/* 0x024 */ char names[4][32];
/* 0x0A4 */ char extraNames[3][32];
/* 0x104 */ Vec3 positions[4][10]; // [0] belongs to npc, [1] to [3] to the children
/* 0x2E4 */ NpcWork56DA30Slot slots[3]; // one per child
/* 0x644 */ NpcWork56DA30Face face;
/* 0x9AC */ s32 removed[10];
} NpcWork56DA30;
SIZE_ASSERT(NpcWork56DA30, 0x9D4)
OFFSET_ASSERT(NpcWork56DA30, positions, 0x104)
OFFSET_ASSERT(NpcWork56DA30, slots, 0x2e4)
OFFSET_ASSERT(NpcWork56DA30, face, 0x644)
OFFSET_ASSERT(NpcWork56DA30, removed, 0x9ac)

typedef struct
{
/* 0x0 */ const char * modelName;
/* 0x4 */ const char * animName;
} NpcWork56DA30PoseDef;
SIZE_ASSERT(NpcWork56DA30PoseDef, 0x8)

extern NpcWork56DA30PoseDef lbl_804845E8[7];
extern NpcWork56DA30 * lbl_8056DA30;
extern NPCPartDef lbl_80484620[];

s32 fn_80226560(NPCEntry * attacker, NPCPart * part, s32 param_3, s32 damageType,
                s32 power, u32 flags);
s32 fn_80226624(EvtEntry * script, bool isFirstCall);

// Changes the states 1 and 2 of all slots to 3
static inline void advanceSlots()
{
    for (s32 i = 0; i < 3; i++)
    {
        if (lbl_8056DA30->slots[i].state > 0 && lbl_8056DA30->slots[i].state < 3)
            lbl_8056DA30->slots[i].state = 3;
    }
}

// Deletes the parts of a slot and stops its sound
static inline void releaseSlot(NpcWork56DA30Slot * slot)
{
    for (s32 i = 0; i < 15; i++)
    {
        if (slot->parts[i] != NULL)
        {
            fn_801C1330(slot->parts[i]->owner, slot->parts[i]->id);
            slot->parts[i] = NULL;
        }
    }
    if (slot->soundId != -1)
    {
        spsndSFXOff(slot->soundId);
        slot->soundId = -1;
    }
}

void fn_80225B10();
void fn_8022B230(NPCEntry * npc);
void fn_80225D5C();
void fn_8022626C();
void fn_802268B0();
void fn_802273B4();
void fn_80227ED4();
s32 fn_80227A88(EvtEntry * script, bool isFirstCall);
void fn_8022826C(s32 cameraId, void * param);
void fn_802282A4(s32 cameraId, void * param);
s32 fn_802282C0(EvtEntry * script, bool isFirstCall);
s32 fn_802283BC(EvtEntry * script, bool isFirstCall);
s32 fn_802263F8(EvtEntry * script, bool isFirstCall);
s32 fn_802264A4(EvtEntry * script, bool isFirstCall);

// Places ten segments between part 1 of the NPC and a part of each child, then adds a part for each
// segment of the NPC. The three children must exist.
void fn_80225B10()
{
    s32 i, j;
    for (i = 0; i < 4; i++)
    {
        BOOL isMain = i == 0;
        NPCEntry * npc = isMain ? lbl_8056DA30->npc : npcIdToPtr(0x10000000 | (i + 9));
        NPCPart * first = npcGetPartById(lbl_8056DA30->npc, 1);
        NPCPart * second = npcGetPartById(npc, 1 + (isMain != 0));
        if (first != NULL && second != NULL)
        {
            s32 count = 10;
            for (j = 0; j < count; j++)
            {
                Vec3 * pos = &lbl_8056DA30->positions[i][j];
                pos->x = first->position.x +
                         (f32) j * (second->position.x - first->position.x) / (f32) count;
                pos->y = first->position.y +
                         (f32) j * (second->position.y - first->position.y) / (f32) count;
                pos->z = first->position.z +
                         (f32) j * (second->position.z - first->position.z) / (f32) count;
            }
        }
    }
    for (j = 0; j < 10; j++)
        lbl_8056DA30->removed[j] = 0;
    for (j = 0; j < 10; j++)
    {
        NPCEntry * owner = lbl_8056DA30->npc;
        NPCPartDef * def = &lbl_80484620[0];
        def->id = (u16) (j + 4);
        def->minimum_damage = j;
        def->position.x = lbl_8056DA30->positions[0][j].x;
        def->position.y = lbl_8056DA30->positions[0][j].y;
        def->position.z = lbl_8056DA30->positions[0][j].z;
        npcAddPart(owner, def)->attackPower = 2;
    }
}

// NOT_DECOMPILED fn_80225D5C

// Draws the visible segments of the NPC and of its three children
void fn_8022626C()
{
    for (s32 i = 0; i < 4; i++)
    {
        NPCEntry * npc = i == 0 ? lbl_8056DA30->npc : npcIdToPtr(0x10000000 | (i + 9));
        if (lbl_8056DA30->flags & (1 << i))
            continue;
        if (npc == NULL)
            continue;
        if (i > 0 && (lbl_8056DA30->flags & 0x10) && npc->unitWork[0] == 2)
            continue;
        for (s32 j = 0; j < 10; j++)
        {
            if (i == 0 && j == 9)
                continue;
            if (i == 0 && lbl_8056DA30->removed[j] != 0)
                continue;
            s32 poseId = i > 0 ? lbl_8056DA30->poseIds[0] : lbl_8056DA30->poseIds[1];
            Mtx34 mtx;
            if (!camCheck3d(CAM_ID_3D))
            {
                Vec3 * pos = &lbl_8056DA30->positions[i][j];
                PSMTXTrans(mtx, pos->x, pos->y, pos->z - 5.0f);
            }
            else
            {
                Vec3 * pos = &lbl_8056DA30->positions[i][j];
                PSMTXTrans(mtx, pos->x, pos->y, pos->z);
            }
            animPoseDrawMtx(poseId, mtx, 2, 0.0f, 2.0f);
        }
    }
}

// Lets the NPC bounce from 10 to 0
s32 fn_802263F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 progress = evtGetValue(script, args[1]);
    s32 max = evtGetValue(script, args[2]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc != NULL)
    {
        if (max > 0)
            npc->m_Anim.unknown_0x58.y =
                intplGetValue(INTPL_MODE_COS_FAST_OVERSHOOT, 10.0f, 0.0f, progress, max);
        else
            npc->m_Anim.unknown_0x58.y = 0.0f;
    }
    return EVT_RET_CONTINUE;
}

// Like fn_802263F8, but for part 2
s32 fn_802264A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 progress = evtGetValue(script, args[1]);
    s32 max = evtGetValue(script, args[2]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc != NULL)
    {
        NPCPart * part = npcGetPartById(npc, 2);
        if (part != NULL)
        {
            if (max > 0)
                part->m_Anim.unknown_0x58.y =
                    intplGetValue(INTPL_MODE_COS_FAST_OVERSHOOT, 10.0f, 0.0f, progress, max);
            else
                part->m_Anim.unknown_0x58.y = 0.0f;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80226560(NPCEntry * attacker, NPCPart * part, s32 param_3, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) param_3;
    (void) power;
    (void) flags;
    NPCEntry * npc = part->owner;
    switch (damageType)
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 28:
        case 29:
        case 30:
        case 31:
        case 36:
            if (lbl_8056DA30->flags & 0x10)
            {
                advanceSlots();
                if (npc->moveMode == NPC_MOVE_WALK)
                    return 1;
            }
            break;
    }
    return 4;
}

// Resets the slot of a child. In every mode but 0, the slots of the other children also change.
s32 fn_80226624(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 mode = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (!(lbl_8056DA30->flags & 0x10))
        return EVT_RET_CONTINUE;
    advanceSlots();
    if (mode == 0)
    {
        if (!(npc != NULL && npc->tribeId == NPC_KING_CROACUS))
        {
            for (s32 i = 0; i < 3; i++)
            {
                NPCEntry * child = npcIdToPtr(0x10000000 | (i + 10));
                if (child != NULL && child == npc)
                {
                    lbl_8056DA30->slots[i].state = 0;
                    npc->unitWork[0] = 0;
                    releaseSlot(&lbl_8056DA30->slots[i]);
                }
            }
        }
    }
    else
    {
        if (!(npc != NULL && npc->tribeId == NPC_KING_CROACUS))
        {
            for (s32 i = 0; i < 3; i++)
            {
                NPCEntry * child = npcIdToPtr(0x10000000 | (i + 10));
                if (child != NULL)
                {
                    if (child == npc)
                    {
                        lbl_8056DA30->slots[i].state = 0;
                        npc->unitWork[0] = 0;
                        releaseSlot(&lbl_8056DA30->slots[i]);
                        lbl_8056DA30->slots[i].flags |= 2;
                    }
                    else if (lbl_8056DA30->slots[i].state == 2 || lbl_8056DA30->slots[i].state == 3)
                    {
                        lbl_8056DA30->slots[i].state = 4;
                    }
                }
            }
        }
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_802268B0
s32 fn_802286C0(EvtEntry * script, bool isFirstCall);
s32 fn_8022873C(EvtEntry * script, bool isFirstCall);

// Draws a line of segments, one every 20 units
static inline void drawSegments(Vec3 * start, Vec3 * end, f32 distance)
{
    Mtx34 rotation;
    f32 angle = end->x == start->x ? 0.0f : 90.0f;
    PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'z');
    for (f32 t = 0.0f; t < distance; t += 20.0f)
    {
        Vec3 offset;
        PSVECSubtract(end, start, &offset);
        PSVECScale(&offset, &offset, t / distance);
        PSVECAdd(start, &offset, &offset);
        Mtx34 mtx;
        PSMTXTrans(mtx, offset.x, offset.y, offset.z);
        PSMTXConcat(mtx, rotation, mtx);
        animPoseDrawMtx(lbl_8056DA30->poseIds[1], mtx, 2, 0.0f, 2.0f);
    }
}

// Draws the path of each child in state 2 and moves the child to its end
void fn_802273B4()
{
    for (s32 i = 0; i < 3; i++)
    {
        s32 id = 0x10000000 | (i + 10);
        NPCEntry * npc = npcIdToPtr(id);
        NpcWork56DA30Slot * slot = &lbl_8056DA30->slots[i];
        if ((lbl_8056DA30->flags & 0x10) && npc != NULL && npc->unitWork[0] == 2 &&
            !(lbl_8056DA30->flags & (1 << (i + 1))))
        {
            Vec3 * start;
            Vec3 * end;
            for (s32 j = 0; j < slot->segment; j++)
            {
                start = &slot->points[j];
                end = &slot->points[j + 1];
                drawSegments(start, end, PSVECDistance(end, start));
            }

            // The last section is only partly finished
            start = &slot->points[slot->segment];
            end = &slot->points[slot->segment + 1];
            Vec3 pos;
            pos.x = start->x + (end->x - start->x) * slot->fraction;
            pos.y = start->y + (end->y - start->y) * slot->fraction;
            pos.z = start->z + (end->z - start->z) * slot->fraction;
            npc = npcIdToPtr(id);
            npc->position.x = pos.x;
            npc->position.y = pos.y;
            npc->position.z = pos.z;
            drawSegments(start, &pos, PSVECDistance(start, &pos));
        }
    }
}
// NOT_DECOMPILED fn_80227700

s32 fn_80227A88(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 value = evtGetValue(script, args[0]);
    NpcWork56DA30Face * face = &lbl_8056DA30->face;
    npcGetPartById((NPCEntry *) script->ownerNPC, 2); // the original doesn't use the result
    s32 i;
    if (value != 0)
    {
        for (i = 0; i < 18; i++)
            face->entries[i].state = 3;
    }
    else
    {
        for (i = 0; i < 18; i++)
            face->entries[i].state = 9;
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80227B88
f32 fn_801C2B28(NPCEntry * npc);

static inline void faceOffset(NpcWork56DA30Entry * entry, s32 index, Vec3 * delta)
{
    delta->x = entry->fraction * lbl_80484C50[index].offsetA.x +
              (1.0f - entry->fraction) * lbl_80484C50[index].offsetB.x;
    delta->y = entry->fraction * lbl_80484C50[index].offsetA.y +
              (1.0f - entry->fraction) * lbl_80484C50[index].offsetB.y;
    delta->z = entry->fraction * lbl_80484C50[index].offsetA.z +
              (1.0f - entry->fraction) * lbl_80484C50[index].offsetB.z;
}

static inline void getSpinPivot(NPCEntry * npc, Vec3 * pivot)
{
    Vec3 center = {0};
    center.y = fn_801C2B28(npc);
    pivot->x = center.x;
    pivot->y = center.y;
    pivot->z = center.z;
}

void fn_80227ED4()
{
    NPCPart * part = npcGetPartById(lbl_8056DA30->npc, 2);
    f32 angle = 0.0f;
    MarioWork * mario = marioGetPtr();
    NpcWork56DA30Face * face = &lbl_8056DA30->face;
    s32 i;
    NpcWork56DA30Entry * entry = face->entries;
    for (i = 0; i < 18; i++, entry++)
    {
        Vec3 delta;
        delta = (Vec3) {0.0f, 0.0f, 0.0f};
        if (face->unknown_0x360 == 0)
        {
            NPCEntry * npc = lbl_8056DA30->npc;
            entry->position.x = npc->position.x;
            entry->position.y = npc->position.y;
            entry->position.z = npc->position.z;
            faceOffset(entry, i, &delta);
        }
        delta.z += 5.0f;
        if (entry->flags & 1)
            continue;

        Mtx34 trans, rotation, mtx;
        PSMTXIdentity(mtx);
        PSMTXRotRad(DEG_TO_RAD(entry->rotation.z), rotation, 'z');
        PSMTXConcat(rotation, mtx, mtx);
        PSMTXTrans(trans, delta.x, delta.y, delta.z);
        PSMTXConcat(trans, mtx, mtx);

        camGetPtr(CAM_ID_3D); // US0 discards the result.
        Vec3 pivot;
        getSpinPivot(lbl_8056DA30->npc, &pivot);
        Mtx34 spin, toOrigin, fromOrigin;
        PSMTXTrans(toOrigin, -pivot.x, -pivot.y, pivot.z);
        PSMTXTrans(fromOrigin, pivot.x, pivot.y, pivot.z);
        PSMTXRotRad(DEG_TO_RAD(reviseAngle(lbl_8056DA30->npc->spinAngle)), spin, 'z');
        PSMTXConcat(toOrigin, mtx, mtx);
        PSMTXConcat(spin, mtx, mtx);
        PSMTXConcat(fromOrigin, mtx, mtx);

        CamEntry * cam = camGetPtr(mario->camId);
        if (part->m_Anim.flags & 0x100)
        {
            if (camCheck3d(mario->camId))
                angle = -angleABf(cam->pos.x, cam->pos.z, entry->position.x, entry->position.z);
            else
                angle = -cam->targetAngle;
        }
        else if (part->m_Anim.flags & 0x200)
            angle = -cam->targetAngle;
        PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'y');
        PSMTXConcat(rotation, mtx, mtx);
        PSMTXRotRad(DEG_TO_RAD(lbl_8056DA30->npc->fleep.angle), rotation, 'y');
        PSMTXConcat(rotation, mtx, mtx);
        if (!camCheck3d(mario->camId))
            PSMTXTrans(trans, entry->position.x, entry->position.y, entry->position.z);
        else
            PSMTXTrans(trans, entry->position.x - 5.0f, entry->position.y, entry->position.z);
        PSMTXConcat(trans, mtx, mtx);
        animPoseDrawMtx(lbl_8056DA30->poseIds[entry->poseIndex], mtx, 2, 0.0f, 2.0f);
    }
}

void fn_8022826C(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (lbl_8056DA30->npc->flag8 & 1)
    {
        fn_8022626C();
        fn_802273B4();
    }
}

void fn_802282A4(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (lbl_8056DA30->npc->flag8 & 1)
        fn_80227ED4();
}

// Allocates the work and creates its poses
s32 fn_802282C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    lbl_8056DA30 = (NpcWork56DA30 *) __memAlloc(HEAP_MAP, sizeof(NpcWork56DA30));
    memset(lbl_8056DA30, 0, sizeof(NpcWork56DA30));
    s32 i;
    for (i = 0; i < 7; i++)
        lbl_8056DA30->poseIds[i] = -1;
    for (i = 0; i < 7; i++)
    {
        lbl_8056DA30->poseIds[i] = animPoseEntry(lbl_804845E8[i].modelName, 0);
        animPoseSetAnim(lbl_8056DA30->poseIds[i], lbl_804845E8[i].animName, true);
    }
    lbl_8056DA30->npc = (NPCEntry *) script->ownerNPC;
    return EVT_RET_CONTINUE;
}

// Updates and draws the segments until the NPC is gone
s32 fn_802283BC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    s32 i;
    if (isFirstCall)
    {
        fn_80225B10();
        NPCPart * part = npcGetPartById(lbl_8056DA30->npc, 1);
        for (i = 0; i < 3; i++)
        {
            NpcWork56DA30Slot * slot = &lbl_8056DA30->slots[i];
            slot->state = 0;
            slot->fraction = 1.0f;
            slot->segment = 0;
            for (s32 j = 0; j < 16; j++)
            {
                lbl_8056DA30->slots[i].points[j] = (Vec3) {0.0f, 0.0f, 0.0f};
            }
            lbl_8056DA30->slots[i].origin.x = part->position.x;
            lbl_8056DA30->slots[i].origin.y = part->position.y;
            lbl_8056DA30->slots[i].origin.z = part->position.z;
        }
    }
    if (!(lbl_8056DA30->npc->flag8 & 1))
        return EVT_RET_CONTINUE;
    for (i = 0; i < 7; i++)
    {
        if (lbl_8056DA30->poseIds[i] != -1)
            animPoseMain(lbl_8056DA30->poseIds[i]);
    }
    fn_80225D5C();
    fn_802268B0();
    dispEntry(CAM_ID_3D, 4, dispCalcZ(&lbl_8056DA30->npc->position), fn_8022826C, NULL);
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_802285A4(EvtEntry * script, bool isFirstCall);

// The event passes NPCEntry::name buffers for the parent and three children.
s32 fn_802285A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * parent = (const char *) evtGetValue(script, args[0]);
    const char * child1 = (const char *) evtGetValue(script, args[1]);
    const char * child2 = (const char *) evtGetValue(script, args[2]);
    const char * child3 = (const char *) evtGetValue(script, args[3]);
    if (parent != NULL)
        strcpy(lbl_8056DA30->names[0], parent);
    if (child1 != NULL)
        strcpy(lbl_8056DA30->names[1], child1);
    if (child2 != NULL)
        strcpy(lbl_8056DA30->names[2], child2);
    if (child3 != NULL)
        strcpy(lbl_8056DA30->names[3], child3);

    evtSetValue(script, args[4], (s32) lbl_8056DA30->names[0]);
    evtSetValue(script, args[5], (s32) lbl_8056DA30->names[1]);
    evtSetValue(script, args[6], (s32) lbl_8056DA30->names[2]);
    evtSetValue(script, args[7], (s32) lbl_8056DA30->names[3]);
    return EVT_RET_CONTINUE;
}

// Sets or clears flags of the work
s32 fn_802286C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 enabled = evtGetValue(script, args[0]);
    s32 mask = evtGetValue(script, args[1]);
    if (enabled)
        lbl_8056DA30->flags = (u16) (lbl_8056DA30->flags | mask);
    else
        lbl_8056DA30->flags = (u16) (lbl_8056DA30->flags & ~mask);
    return EVT_RET_CONTINUE;
}

// Starts all paths at the position of their child, then waits until flag 0x10 is clear
s32 fn_8022873C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    if (isFirstCall)
    {
        for (s32 i = 0; i < 3; i++)
        {
            lbl_8056DA30->slots[i].state = 0;
            lbl_8056DA30->slots[i].fraction = 1.0f;
            lbl_8056DA30->slots[i].segment = 0;
            NPCEntry * child = npcIdToPtr(0x10000000 | (10 + i));
            if (child != NULL)
            {
                lbl_8056DA30->slots[i].origin.x = child->position.x;
                lbl_8056DA30->slots[i].origin.y = child->position.y;
                lbl_8056DA30->slots[i].origin.z = child->position.z;
            }
            else
            {
                lbl_8056DA30->slots[i].origin = (Vec3) {0.0f, 0.0f, 25.0f * i - 25.0f};
            }
            for (s32 j = 0; j < 16; j++)
            {
                lbl_8056DA30->slots[i].points[j].x = lbl_8056DA30->slots[i].origin.x;
                lbl_8056DA30->slots[i].points[j].y = lbl_8056DA30->slots[i].origin.y;
                lbl_8056DA30->slots[i].points[j].z = lbl_8056DA30->slots[i].origin.z;
            }
        }
        lbl_8056DA30->flags |= 0x10;
    }
    if (lbl_8056DA30->flags & 0x10)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

f32 fn_801C2834(NPCEntry * npc);

// Slots 12 and 13 are the elapsed times for the X and Y cycles.
// At each turning point the remaining span determines the next amplitude.
static inline void croacusStep(NPCEntry * npc, Vec3 * step, bool narrow)
{
    if (npc->position.z < npc->unknown_0x2e0.z - 40.0f && npc->unitWorkF[11] < 0.0f)
        npc->unitWorkF[11] = -1.0f * npc->unitWorkF[11];
    if (npc->position.z > npc->unknown_0x2e0.z + 40.0f && npc->unitWorkF[11] > 0.0f)
        npc->unitWorkF[11] = -1.0f * npc->unitWorkF[11];
    npc->unitWorkF[12] += npc->deltaSeconds;
    npc->unitWorkF[13] += npc->deltaSeconds;

    if (npc->unitWorkF[13] >= 0.25f * npc->unitWorkF[15] &&
        npc->unitWorkF[13] - npc->deltaSeconds < 0.25f * npc->unitWorkF[15])
    {
        if (narrow)
            npc->unitWorkF[10] = npc->position.y - 90.0f;
        else
            npc->unitWorkF[10] = 0.5f * (npc->position.y - 90.0f);
    }
    else if (npc->unitWorkF[13] >= 0.75f * npc->unitWorkF[15] &&
             npc->unitWorkF[13] - npc->deltaSeconds < 0.75f * npc->unitWorkF[15])
    {
        npc->unitWorkF[10] = 0.5f * (140.0f - npc->position.y);
    }
    f32 newY, oldY, oldX, newX;
    oldY = npc->unitWorkF[10] *
        sinf(DEG_TO_RAD(360.0f * (npc->unitWorkF[13] - npc->deltaSeconds) / npc->unitWorkF[15]));
    newY = npc->unitWorkF[10] *
        sinf(DEG_TO_RAD(360.0f * npc->unitWorkF[13] / npc->unitWorkF[15]));

    if (npc->unitWorkF[12] >= 0.25f * npc->unitWorkF[14] &&
        npc->unitWorkF[12] - npc->deltaSeconds < 0.25f * npc->unitWorkF[14])
    {
        f32 minX = npc->unknown_0x2e0.x - (narrow ? 75.0f : 100.0f);
        npc->unitWorkF[9] = 0.5f * (npc->position.x - minX);
    }
    else if (npc->unitWorkF[12] >= 0.75f * npc->unitWorkF[14] &&
             npc->unitWorkF[12] - npc->deltaSeconds < 0.75f * npc->unitWorkF[14])
    {
        if (narrow)
        {
            f32 span = npc->unknown_0x2e0.x + 75.0f - npc->position.x;
            npc->unitWorkF[9] = 0.5f * (0.5f * span);
        }
        else
            npc->unitWorkF[9] = 0.5f * (npc->unknown_0x2e0.x + 100.0f - npc->position.x);
    }
    oldX = npc->unitWorkF[9] *
        sinf(DEG_TO_RAD(360.0f * (npc->unitWorkF[12] - npc->deltaSeconds) / npc->unitWorkF[14]));
    newX = npc->unitWorkF[9] *
        sinf(DEG_TO_RAD(360.0f * npc->unitWorkF[12] / npc->unitWorkF[14]));
    step->x = newX - oldX;
    step->y = newY - oldY;
    step->z = npc->unitWorkF[11] * npc->deltaSeconds;
}

static inline void applyCroacusStep(NPCEntry * npc, Vec3 * step)
{
    npc->moveDelta.x += step->x;
    npc->moveDelta.y += step->y;
    npc->moveDelta.z += step->z;
    if (npc->unitWorkF[12] >= npc->unitWorkF[14])
        npc->unitWorkF[12] -= npc->unitWorkF[14];
    if (npc->unitWorkF[13] >= npc->unitWorkF[15])
        npc->unitWorkF[13] -= npc->unitWorkF[15];
}

s32 fn_802289C0(EvtEntry * script, bool isFirstCall);

s32 fn_802289C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc != NULL)
    {
        npc->unitWorkF[14] = 8.0f;
        npc->unitWorkF[15] = 4.0f;
        npc->unitWorkF[12] = 0.0f;
        npc->unitWorkF[13] = 0.0f;
        npc->unitWorkF[9] = 0.5f * (npc->unknown_0x2e0.x + 100.0f - npc->position.x);
        npc->unitWorkF[11] = 50.0f;
        npc->unitWorkF[10] = 0.5f * (140.0f - npc->position.y);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80228A64(EvtEntry * script, bool isFirstCall);

s32 fn_80228A64(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    Vec3 step;
    croacusStep(npc, &step, false);
    if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
    {
        NPCWork * work = npcGetWorkPtr();
        NPCEntry * other = work->entries;
        for (s32 i = 0; i < work->num; i++, other++)
        {
            if (!(other->flag8 & 1) || (other->flag8 & 0x80000000))
                continue;
            if (other == npc)
                continue;
            // The king and his three segments occupy consecutive tribe IDs.
            u32 index = (u32) other->tribeId - NPC_KING_CROACUS;
            if (index > NPC_CROACUS_SEGMENT_BLUE - NPC_KING_CROACUS)
                continue;
            if (fabsf(other->position.y - npc->position.y) > 50.0f + fn_801C2834(npc))
                continue;
            if (fabsf(other->position.x - npc->position.x) > 50.0f + fn_801C2824(npc))
                continue;
            if (fabsf(other->position.z - npc->position.z) > fn_801C2844(npc))
                continue;
            if ((npc->position.z > other->position.z && step.z < 0.0f) ||
                (npc->position.z < other->position.z && step.z > 0.0f))
            {
                step.z = 0.0f;
                break;
            }
            if (fabsf(npc->position.z - other->position.z) < 5.0f && npc->id < other->id)
                step.z = 0.0f;
        }
    }
    applyCroacusStep(npc, &step);
    return EVT_RET_CONTINUE;
}

s32 fn_80228F14(EvtEntry * script, bool isFirstCall);

s32 fn_80228F14(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc != NULL)
    {
        npc->unitWorkF[14] = 8.0f;
        npc->unitWorkF[15] = 4.0f;
        npc->unitWorkF[12] = 0.0f;
        npc->unitWorkF[13] = 0.0f;
        npc->unitWorkF[9] = 65.0f;
        npc->unitWorkF[11] = 65.0f;
        npc->unitWorkF[10] = 140.0f - npc->position.y;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80228F98(EvtEntry * script, bool isFirstCall);

s32 fn_80228F98(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    Vec3 step;
    croacusStep(npc, &step, true);
    if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
    {
        NPCWork * work = npcGetWorkPtr();
        NPCEntry * other = work->entries;
        for (s32 i = 0; i < work->num; i++, other++)
        {
            if (!(other->flag8 & 1) || (other->flag8 & 0x80000000))
                continue;
            if (other->unitWork[0] != 0)
                continue;
            switch (other->tribeId)
            {
                case NPC_KING_CROACUS:
                    other->position.z = 20.0f;
                    break;
                case NPC_CROACUS_SEGMENT_PINK:
                    other->position.z = -20.0f;
                    break;
                case NPC_CROACUS_SEGMENT_ORANGE:
                    other->position.z = -30.0f;
                    break;
                case NPC_CROACUS_SEGMENT_BLUE:
                    other->position.z = -40.0f;
                    break;
            }
        }
    }
    applyCroacusStep(npc, &step);
    return EVT_RET_CONTINUE;
}

s32 fn_8012AA1C();
s32 fn_80175E3C();
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
s32 fn_80229398(EvtEntry * script, bool isFirstCall);
s32 fn_80229568(EvtEntry * script, bool isFirstCall);
s32 fn_802296A4(EvtEntry * script, bool isFirstCall);
s32 fn_80229810(EvtEntry * script, bool isFirstCall);

// In certain player states, replaces a target by a random point around the first named NPC
s32 fn_80229398(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode varX = args[0];
    f32 x = evtGetFloat(script, varX);
    EvtScriptCode varY = args[1];
    f32 y = evtGetFloat(script, varY);
    EvtScriptCode varZ = args[2];
    f32 z = evtGetFloat(script, varZ);
    NPCEntry * npc = npcNameToPtr(lbl_8056DA30->names[0]);
    MarioWork * mario = marioGetPtr();
    if (fn_8012AA1C() || fn_80175E3C())
    {
        do
        {
            x = npc->position.x + irand(180) - 90.0f;
        } while (fabsf(x) < 40.0f);
        do
        {
            z = npc->position.z + irand(100) - 50.0f;
        } while (fabsf(z) < 25.0f);
    }
    if (mario->ridePart != NULL)
        y = 0.0f;
    evtSetFloat(script, varX, x);
    evtSetFloat(script, varY, y);
    evtSetFloat(script, varZ, z);
    return EVT_RET_CONTINUE;
}

// Deletes parts 4 to 13 of the NPC one after another, one every 0.3 seconds
s32 fn_80229568(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 count = 10;
    if (isFirstCall)
        script->tempF[0] = 0.0f;
    script->tempF[0] += npc->deltaSeconds;
    for (s32 i = 0; i < count; i++)
    {
        if (script->tempF[0] >= 0.3f * i && npcGetPartById(npc, i + 4) != NULL)
        {
            lbl_8056DA30->removed[i] = 1;
            fn_801C1330(npc, i + 4);
        }
    }
    if (script->tempF[0] >= 0.3f * count)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_802296A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->lastAttackedDamageType = npc->unknown_0x1c;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_802296B8

// Starts an effect at the segments of the NPC
s32 fn_80229810(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 i;
    NPCEntry * owner = (NPCEntry *) script->ownerNPC;
    for (i = 0; i < 4; i++)
    {
        BOOL isMain = i == 0;
        NPCEntry * npc = isMain ? lbl_8056DA30->npc : npcIdToPtr(0x10000000 | (i + 9));
        if (npc == owner)
        {
            NPCPart * first = npcGetPartById(lbl_8056DA30->npc, 1);
            npcGetPartById(npc, 1 + (isMain != 0)); // the original doesn't use the result
            fn_800C7B40(0, first->position.x, first->position.y + 0.5f * fn_801C2834(npc),
                        first->position.z - 2.0f, 2.0f);
            fn_800C7B40(0, lbl_8056DA30->positions[i][9].x, lbl_8056DA30->positions[i][9].y,
                        lbl_8056DA30->positions[i][9].z - 2.0f, 2.0f);
            for (s32 j = 0; j < 8; j++)
            {
                Vec3 * pos = &lbl_8056DA30->positions[i][j];
                fn_800C7B40(0, pos->x, pos->y, pos->z - 2.0f, 2.0f);
            }
        }
    }
    return EVT_RET_CONTINUE;
}



s32 fn_8022996C(EvtEntry * script, bool isFirstCall);

s32 fn_8022996C(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
    {
        script->tempF[5] = 4.0f;
        script->tempF[4] = 0.0f;
        script->tempF[0] = 80.0f;
        script->tempF[2] = 80.0f;
        script->tempF[1] = 0.5f * (160.0f - npc->position.y);
    }
    if (npc->position.x < -270.0f && script->tempF[0] < 0.0f)
        script->tempF[0] = -1.0f * script->tempF[0];
    if (npc->position.x > 270.0f && script->tempF[0] > 0.0f)
        script->tempF[0] = -1.0f * script->tempF[0];
    if (npc->position.z < -75.0f && script->tempF[2] < 0.0f)
        script->tempF[2] = -1.0f * script->tempF[2];
    if (npc->position.z > 75.0f && script->tempF[2] > 0.0f)
        script->tempF[2] = -1.0f * script->tempF[2];

    script->tempF[4] += npc->deltaSeconds;
    if (script->tempF[4] >= 0.25f * script->tempF[5] &&
        script->tempF[4] - npc->deltaSeconds < 0.25f * script->tempF[5])
        script->tempF[1] = 0.5f * (npc->position.y - 15.0f);
    else if (script->tempF[4] >= 0.75f * script->tempF[5] &&
             script->tempF[4] - npc->deltaSeconds < 0.75f * script->tempF[5])
        script->tempF[1] = 0.5f * (160.0f - npc->position.y);

    f32 oldY = script->tempF[1] *
        sinf(DEG_TO_RAD(360.0f * (script->tempF[4] - npc->deltaSeconds) / script->tempF[5]));
    f32 newY = script->tempF[1] *
        sinf(DEG_TO_RAD(360.0f * script->tempF[4] / script->tempF[5]));
    npc->moveDelta.x += script->tempF[0] * npc->deltaSeconds;
    npc->moveDelta.y += newY - oldY;
    npc->moveDelta.z += script->tempF[2] * npc->deltaSeconds;
    if (script->tempF[4] >= script->tempF[5])
        script->tempF[4] -= script->tempF[5];
    return EVT_RET_BLOCK_WEAK;
}


void fn_80229CC8(NPCEntry * npc, NpcWork56DA30Entry * entry, Vec3 * out, s32 index, f32 * angle);
s32 fn_80229BEC(EvtEntry * script, bool isFirstCall);
s32 fn_8022A69C(EvtEntry * script, bool isFirstCall);
s32 fn_8022A7A0(EvtEntry * script, bool isFirstCall);
s32 fn_8022B1D0(EvtEntry * script, bool isFirstCall);
s32 fn_8022B320(EvtEntry * script, bool isFirstCall);

// Hide all face entries that use the selected pose.
s32 fn_80229BEC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 value = evtGetValue(script, args[0]);
    NpcWork56DA30Entry * entry = lbl_8056DA30->face.entries;
    for (s32 i = 0; i < 18; i++, entry++)
    {
        if (entry->poseIndex == value)
            entry->flags |= 1;
    }
    return EVT_RET_CONTINUE;
}

// Returns the position of an entry, moved by its offset in the direction of the camera
void fn_80229CC8(NPCEntry * npc, NpcWork56DA30Entry * entry, Vec3 * out, s32 index, f32 * angle)
{
    (void) npc;
    MarioWork * mario = marioGetPtr();
    CamEntry * cam = camGetPtr(mario->camId);
    if (camCheck3d(mario->camId))
        *angle = -angleABf(cam->pos.x, cam->pos.z, entry->position.x, entry->position.z);
    else
        *angle = -cam->targetAngle;
    *out = entry->position;

    Vec3 delta;
    faceOffset(entry, index, &delta);

    Mtx34 mtx, trans, rotation;
    PSMTXIdentity(mtx);
    PSMTXTrans(trans, delta.x, delta.y, delta.z);
    PSMTXConcat(trans, mtx, mtx);
    PSMTXRotRad(DEG_TO_RAD(*angle), rotation, 'y');
    PSMTXConcat(rotation, mtx, mtx);
    delta.x = mtx[0][3];
    delta.y = mtx[1][3];
    delta.z = mtx[2][3];
    out->x += delta.x;
    out->y += delta.y;
    out->z += delta.z;
}

// NOT_DECOMPILED fn_80229E54
// NOT_DECOMPILED fn_8022A3A8

// Waits until all entries are in state 6
s32 fn_8022A69C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    BOOL done;
    s32 i;
    NpcWork56DA30Face * face = &lbl_8056DA30->face;
    if (isFirstCall)
        face->flags |= 1;
    NpcWork56DA30Entry * entry = face->entries;
    done = true;
    for (i = 0; i < 18; i++, entry++)
    {
        if (entry->state != 6)
        {
            done = false;
            break;
        }
    }
    if (done)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_8022A7A0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NpcWork56DA30 * work = lbl_8056DA30;
    work->face.flags &= ~1;
    NpcWork56DA30Entry * entry = work->face.entries;
    for (s32 i = 0; i < 18; i++, entry++)
        entry->state = 7;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8022A804
// NOT_DECOMPILED fn_8022A8B8
// NOT_DECOMPILED fn_8022A9FC
// NOT_DECOMPILED fn_8022AF00

// Ends the script in unitWork[8] and the sound in unitWork[9]
s32 fn_8022B1D0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unitWork[8] != 0)
    {
        evtDeleteID(npc->unitWork[8]);
        npc->unitWork[8] = 0;
    }
    if (npc->unitWork[9] != 0xffffffff)
    {
        spsndSFXOff(npc->unitWork[9]);
        npc->unitWork[9] = -1;
    }
    return EVT_RET_CONTINUE;
}

void fn_8022B230(NPCEntry * npc)
{
    animPoseRelease(npc->unitWork[4]);
    npc->unitWork[4] = -1;
    evtDeleteID(npc->unitWork[3]);
    npc->unitWork[3] = 0;
    if (npc->unitWork[8] != 0)
    {
        evtDeleteID(npc->unitWork[8]);
        npc->unitWork[8] = 0;
    }
    if (npc->unitWork[9] != 0xffffffff)
    {
        spsndSFXOff(npc->unitWork[9]);
        npc->unitWork[9] = -1;
    }
    NPCEntry * target = npcNameToPtr_NoAssert((const char *) npc->unitWork[1]);
    if (target != NULL)
    {
        switch (npc->unitWork[0])
        {
            case 2:
                target->timerDuration[1] = 8000.0f;
                target->timerElapsed[1] = 0.0f;
                break;
            case 3:
                target->timerDuration[2] = 8000.0f;
                target->timerElapsed[2] = 0.0f;
                break;
            case 4:
                target->timerDuration[3] = 8000.0f;
                target->timerElapsed[3] = 0.0f;
                break;
        }
    }
}

// Removes three NPCs with an effect
s32 fn_8022B320(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    for (s32 i = 0; i < 3; i++)
    {
        NPCEntry * npc = npcNameToPtr_NoAssert(lbl_8056DA30->extraNames[i]);
        if (npc != NULL)
        {
            fn_800C7B40(0, npc->position.x, npc->position.y + fn_801C2834(npc) / 2.0f,
                        npc->position.z - 2.0f, 2.0f);
            fn_801A9F04(npc);
        }
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8022B420

void fn_8022B7A8(NPCPart * part, Unk arg);
s32 fn_8022B840(EvtEntry * script, bool isFirstCall);
s32 fn_8022B858(EvtEntry * script, bool isFirstCall);

void fn_8022B7A8(NPCPart * part, Unk arg)
{
    (void) arg;
    NPCPart * parent = npcGetPartById(part->owner, 2);
    part->position = parent->position;
    part->position.x += part->positionDelta.x * part->owner->axisMovementUnit;
    part->position.y += part->positionDelta.y;
    part->position.z += part->positionDelta.z;
}

s32 fn_8022B840(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    lbl_8056DA30->face.flags |= 4;
    return EVT_RET_CONTINUE;
}

s32 fn_8022B858(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    lbl_8056DA30->face.flags &= ~4;
    return EVT_RET_CONTINUE;
}

}
