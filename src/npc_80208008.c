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
#include <spm/mario_fairy.h>
#include <spm/mot_fairy_enemy.h>
#include <evt_cmd.h>

#include <spm/npc_80207178.h>

extern "C" {

extern NpcWork56DA20 * lbl_8056DA20;

f32 fn_801C2834(NPCEntry * npc);
void fn_800A79EC(EffEntry * entry, s32 id, s32 enabled);
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
s32 fn_80175E3C();
s32 fn_80208008(EvtEntry * script, bool isFirstCall);
s32 fn_802081C8(EvtEntry * script, bool isFirstCall);
s32 fn_802082A8(EvtEntry * script, bool isFirstCall);
s32 fn_80208764(EvtEntry * script, bool isFirstCall);
s32 fn_802087D4(EvtEntry * script, bool isFirstCall);
s32 fn_80208878(EvtEntry * script, bool isFirstCall);
s32 fn_802088D0(EvtEntry * script, bool isFirstCall);

// Turns the burner effect in unitWork[9] on or off
s32 fn_80208008(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 enabled = evtGetValue(script, args[0]);
    if (npc->unitWork[9] != 0)
        fn_800A79EC((EffEntry *) npc->unitWork[9], 1, enabled);
    return EVT_RET_CONTINUE;
}

// Remove eligible NPCs other than the script owner.
s32 fn_802081C8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && npc->moveMode != NPC_MOVE_DEATH && !(npc->flag8 & 0x80000000) &&
            npc != (NPCEntry *) script->ownerNPC && !(npc->flag8 & 0x400000))
        {
            fn_800C7B40(4, npc->position.x, npc->position.y + 0.5f * fn_801C2834(npc),
                        npc->position.z, 1.0f);
            fn_801A9F04(npc);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_802082A8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->fireImmunityTime = evtGetFloat(script, args[0]);
    return EVT_RET_CONTINUE;
}

s32 fn_80208764(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    if (fn_80175E3C())
    {
        evtSetValue(script, result, 1);
        return EVT_RET_CONTINUE;
    }
    else
    {
        evtSetValue(script, result, 0);
        return EVT_RET_CONTINUE;
    }
}

// Returns the position of part 2
s32 fn_802087D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    evtGetValue(script, args[0]); // the original doesn't use the result
    EvtScriptCode xOut = args[1];
    EvtScriptCode yOut = args[2];
    EvtScriptCode zOut = args[3];
    NPCPart * part = npcGetPartById(npc, 2);
    Vec3 pos;
    fn_801B3F84(part, &pos);
    evtSetFloat(script, xOut, pos.x);
    evtSetFloat(script, yOut, pos.y);
    evtSetFloat(script, zOut, pos.z);
    return EVT_RET_CONTINUE;
}

// Moves the pivot point of the player up by 20 units of their scaled model
s32 fn_80208878(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    Vec3 pivot = {0.0f, 0.0f, 0.0f};
    pivot.y = 20.0f * mario->scale.y;
    mario->pivotPoint.x = pivot.x;
    mario->pivotPoint.y = pivot.y;
    mario->pivotPoint.z = pivot.z;
    return EVT_RET_CONTINUE;
}

s32 fn_802088D0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    mario->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
    return EVT_RET_CONTINUE;
}

EffEntry * fn_800A73E8(f32 x, f32 y, f32 z);
void fn_800A74F0(EffEntry * entry, s32 evtId, const char * name);
void fn_800A74FC(EffEntry * entry, s32 count);
void fn_800A7524(EffEntry * entry);
void fn_800A7540(EffEntry * entry);

s32 fn_8020805C(EvtEntry * script, bool isFirstCall);
s32 fn_802080D8(EvtEntry * script, bool isFirstCall);
s32 fn_80209778(EvtEntry * script, bool isFirstCall);

s32 fn_8020805C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    s32 mask = evtGetValue(script, args[1]);
    if (on)
        lbl_8056DA20->flags |= mask;
    else
        lbl_8056DA20->flags &= ~mask;
    return EVT_RET_CONTINUE;
}

// Negative counts delete the effect. The first call creates it with zero beams.
s32 fn_802080D8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 count = evtGetValue(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (count < 0)
    {
        if (npc->unitWork[10] != 0)
        {
            effDelete((EffEntry *) npc->unitWork[10]);
            npc->unitWork[10] = 0;
        }
    }
    else if (npc->unitWork[10] == 0)
    {
        EffEntry * effect = fn_800A73E8(npc->position.x, npc->position.y, npc->position.z);
        fn_800A74F0(effect, -1, npc->name);
        npc->unitWork[10] = (s32) effect;
        fn_800A74FC(effect, 0);
        if (lbl_8056DA20->flags & 8)
            fn_800A7524(effect);
        if (lbl_8056DA20->flags & 0x10)
            fn_800A7540(effect);
    }
    else
    {
        fn_800A74FC((EffEntry *) npc->unitWork[10], count);
    }
    return EVT_RET_CONTINUE;
}

// Returns whether one of the flags in arg0 is set. arg0 is used directly, without evtGetValue.
s32 fn_80209778(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mask = args[0];
    EvtScriptCode result = args[1];
    s32 value = 0;
    if (mask & lbl_8056DA20->flags)
        value = 1;
    evtSetValue(script, result, value);
    return EVT_RET_CONTINUE;
}

void fn_8014AA24(Vec3 * direction, f32 speed);
void fn_80163430(BombWork * work);
void fn_80163478(BombWork * work);
void fn_80163488(BombWork * work);
void fn_801637BC(BombWork * work, Vec3 * direction, f32 speed);
void * fn_801306A8(s32 slotId);
s32 fn_8020891C(EvtEntry * script, bool isFirstCall);
s32 fn_802091A0(EvtEntry * script, bool isFirstCall);
s32 fn_8020971C(EvtEntry * script, bool isFirstCall);
s32 fn_8020A5B8(EvtEntry * script, bool isFirstCall);

// Releases the bomb
s32 fn_8020891C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    evtGetValue(script, args[0]); // the original doesn't use the result
    BombWork * bomb = (BombWork *) fn_80130404(0);
    if (bomb == NULL)
        return EVT_RET_CONTINUE;
    if (bomb->flags & 0x10)
        return EVT_RET_CONTINUE;
    fn_80163430(bomb);
    fn_80163478(bomb);
    npc->unitWork[15] = -1;
    return EVT_RET_CONTINUE;
}

s32 fn_802091A0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unitWork[15] != -1)
        fn_80163488((BombWork *) npc->unitWork[15]);
    return EVT_RET_CONTINUE;
}

// Stops the player and the bombs
s32 fn_8020971C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    s32 slotId;
    fn_8014AA24(NULL, 0.0f);
    for (slotId = fn_801305D8(0); slotId >= 0; slotId = fn_80130648())
    {
        BombWork * bomb = (BombWork *) fn_801306A8(slotId);
        if (bomb == NULL)
            break;
        fn_801637BC(bomb, NULL, 0.0f);
    }
    return EVT_RET_CONTINUE;
}

// Returns the position of one of two animation groups of part 1
s32 fn_8020A5B8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    EvtScriptCode xOut = args[1];
    EvtScriptCode yOut = args[2];
    EvtScriptCode zOut = args[3];
    NPCPart * part = npcGetPartById(npc, 1);
    AnimPose * pose = animPoseGetAnimPosePtr(part->m_Anim.m_nPoseId);
    Vec3 * positions = (Vec3 *) pose->worldPositions->data;
    if (mode == 0)
    {
        evtSetFloat(script, xOut, positions[lbl_8056DA20->unknown_0x18].x);
        evtSetFloat(script, yOut, positions[lbl_8056DA20->unknown_0x18].y);
        evtSetFloat(script, zOut, positions[lbl_8056DA20->unknown_0x18].z);
    }
    else
    {
        evtSetFloat(script, xOut, positions[lbl_8056DA20->unknown_0x1c].x);
        evtSetFloat(script, yOut, positions[lbl_8056DA20->unknown_0x1c].y);
        evtSetFloat(script, zOut, positions[lbl_8056DA20->unknown_0x1c].z);
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80208598
// NOT_DECOMPILED fn_802089A0
// NOT_DECOMPILED fn_80208FB4
// NOT_DECOMPILED fn_802091D4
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

s32 fn_802097C0(EvtEntry * script, bool isFirstCall);

s32 fn_802097C0(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original does not use the result
    if (isFirstCall)
    {
        NPCPart * part = npcGetPartById(npc, 2);
        s32 templateId = 434;
        if (npc->tribeId == NPC_BROBOT)
            templateId = 139;
        Vec3 pos;
        pos.x = part->position.x;
        pos.y = part->position.y;
        pos.z = part->position.z;
        pos.y += 10.0f;
        if (!npc->flippedTo3d)
            pos.x -= 50 * npc->axisMovementUnit;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        setup->gravityRotation = npc->gravRotation;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        script->tempS[0] = (s32) child;
        child->unitWork[2] = 180;
        child->unitWork[3] = 1000 * npc->axisMovementUnit;
        child->unitWork[4] = (s32) npc->position.y;
        child->unitWork[5] = 0;
        child->unitWork[0] = npc->id;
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

// NOT_DECOMPILED fn_802099A0
// NOT_DECOMPILED fn_80209DBC
// NOT_DECOMPILED fn_8020A210
void fn_800A6CA0(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800A6CB4(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_8020A278(NPCEntry * npc, EffEntry * beam, Vec3 * points, s32 side, f32 sweep);

void fn_8020A278(NPCEntry * npc, EffEntry * beam, Vec3 * points, s32 side, f32 sweep)
{
    MarioWork * mario = marioGetPtr();
    f32 * x;
    f32 * y;
    f32 * z;
    f32 * speed;
    f32 * lastSweep;
    s32 * reset;
    NPCPart * emitter;
    NPCPart * body = npcGetPartById(npc, 1);
    // Part 1 stores a reset flag, endpoint, speed and last sweep value for each beam.
    if (side == 0)
    {
        x = &body->workF[1];
        y = &body->workF[2];
        z = &body->workF[3];
        speed = &body->workF[4];
        lastSweep = &body->workF[5];
        reset = &body->work[0];
        emitter = npcGetPartById(npc, 6);
    }
    else
    {
        x = &body->workF[7];
        y = &body->workF[8];
        z = &body->workF[9];
        speed = &body->workF[10];
        lastSweep = &body->workF[11];
        reset = &body->work[6];
        emitter = npcGetPartById(npc, 7);
    }

    AnimPose * pose = animPoseGetAnimPosePtr(body->m_Anim.m_nPoseId);
    Vec3 * positions = (Vec3 *) pose->worldPositions->data;
    if (side == 0)
        points[0] = positions[lbl_8056DA20->unknown_0x18];
    else
        points[0] = positions[lbl_8056DA20->unknown_0x1c];
    if (*reset)
    {
        *reset = 0;
        *x = points[0].x;
        *y = 0.0f;
        *z = points[0].z;
        *speed = 120.0f;
        *lastSweep = sweep;
    }

    Vec3 end, target, direction;
    target = mario->position;
    end.x = *x;
    end.y = *y;
    end.z = *z;
    if (*lastSweep != sweep)
    {
        *lastSweep = sweep;
        target.y = *y;
        if (!fn_80175E3C())
            PSVECSubtract(&target, &end, &direction);
        else
        {
            direction.x = emitter->workF[0];
            direction.y = emitter->workF[1];
            direction.z = emitter->workF[2];
        }
        if (0.0f != direction.x || 0.0f != direction.z)
        {
            PSVECNormalize(&direction, &direction);
            emitter->workF[0] = direction.x;
            emitter->workF[1] = direction.y;
            emitter->workF[2] = direction.z;
            PSVECScale(&direction, &direction, *speed * npc->deltaSeconds);
            end.x += direction.x;
            *x = end.x;
            end.y += direction.y;
            *y = end.y;
            end.z += direction.z;
            *z = end.z;
            if (npc->axisMovementUnit >= 0)
            {
                if (end.x < points[0].x)
                    *x = end.x = points[0].x;
            }
            else if (end.x > points[0].x)
                *x = end.x = points[0].x;
        }
    }

    // The collision triangle uses points 0, 2 and 3. Point 1 is the visible endpoint.
    points[1] = end;
    points[2] = end;
    points[3] = end;
    points[2].z += 1.0f;
    points[3].z += -1.0f;
    fn_800A6CA0(beam, points[0].x, points[0].y, points[0].z);
    fn_800A6CB4(beam, points[1].x, points[1].y, points[1].z);
}

// NOT_DECOMPILED fn_8020A6EC
typedef struct
{
    Vec3 vertices[3];
    Vec3 normal;
    f32 planeOffset;
    f32 radius;
    Vec3 center;
} NpcTriangle;
SIZE_ASSERT(NpcTriangle, 0x44)

void fn_8020AAB4(NpcTriangle * triangle);

static inline f32 vertexDistance(const Vec3 * center, const Vec3 * vertex)
{
    return sqrtf((center->x - vertex->x) * (center->x - vertex->x) +
                 (center->y - vertex->y) * (center->y - vertex->y) +
                 (center->z - vertex->z) * (center->z - vertex->z));
}

void fn_8020AAB4(NpcTriangle * triangle)
{
    Vec3 * v = triangle->vertices;
    f32 minX, minY, minZ, maxX, maxY, maxZ;
    minX = maxX = v[0].x;
    minY = maxY = v[0].y;
    minZ = maxZ = v[0].z;
    if (v[1].x < minX)
        minX = v[1].x;
    if (v[2].x < minX)
        minX = v[2].x;
    if (v[1].y < minY)
        minY = v[1].y;
    if (v[2].y < minY)
        minY = v[2].y;
    if (v[1].z < minZ)
        minZ = v[1].z;
    if (v[2].z < minZ)
        minZ = v[2].z;
    if (v[1].x > maxX)
        maxX = v[1].x;
    if (v[2].x > maxX)
        maxX = v[2].x;
    if (v[1].y > maxY)
        maxY = v[1].y;
    if (v[2].y > maxY)
        maxY = v[2].y;
    if (v[1].z > maxZ)
        maxZ = v[1].z;
    if (v[2].z > maxZ)
        maxZ = v[2].z;

    triangle->center.x = (minX + maxX) / 2.0f;
    triangle->center.y = (minY + maxY) / 2.0f;
    triangle->center.z = (minZ + maxZ) / 2.0f;
    f32 radius = vertexDistance(&triangle->center, &v[0]);
    if (vertexDistance(&triangle->center, &v[1]) > radius)
        radius = vertexDistance(&triangle->center, &v[1]);
    if (vertexDistance(&triangle->center, &v[2]) > radius)
        radius = vertexDistance(&triangle->center, &v[2]);
    triangle->radius = radius;
}

typedef struct
{
    Vec3 position;
    Vec3 size;
} BeamTarget;
SIZE_ASSERT(BeamTarget, 0x18)

BOOL fn_8020B5C8(NpcTriangle plane, NpcTriangle other, Vec3 * hit);
BOOL fn_8020AD0C(BOOL in3d, Vec3 * points, BeamTarget * target, Vec3 * hit);

enum BoxSide { BOX_LEFT, BOX_RIGHT };
enum BoxLevel { BOX_BOTTOM, BOX_TOP };

static inline void setBoxCorner(Vec3 * v, const BeamTarget * box, BoxSide side, BoxLevel level)
{
    if (side == BOX_RIGHT)
        v->x = box->position.x + 0.5f * box->size.x;
    else
        v->x = box->position.x - 0.5f * box->size.x;
    if (level == BOX_TOP)
        v->y = box->position.y + box->size.y;
    else
        v->y = box->position.y;
}

BOOL fn_8020AD0C(BOOL in3d, Vec3 * points, BeamTarget * target, Vec3 * hit)
{
    NpcTriangle beam, face;
    beam.vertices[0] = points[0];
    beam.vertices[1] = points[2];
    beam.vertices[2] = points[3];
    beam.normal.x = 0.0f;
    beam.normal.y = 0.0f;
    beam.normal.z = 0.0f;
    beam.planeOffset = 0.0f;
    if (!in3d)
    {
        beam.vertices[0].z = 0.0f;
        beam.vertices[1].z = -1.0f;
        beam.vertices[2].z = 1.0f;
    }
    fn_8020AAB4(&beam);

    // Check both triangles on each face of the target's box.
    for (s32 i = 0; i < 12; i++)
    {
        Vec3 * v = face.vertices;
        switch (i)
        {
            // Front
            case 0:
                setBoxCorner(&v[0], target, BOX_LEFT, BOX_TOP);
                setBoxCorner(&v[1], target, BOX_LEFT, BOX_BOTTOM);
                setBoxCorner(&v[2], target, BOX_RIGHT, BOX_BOTTOM);
                v[0].z = 0.5f * target->size.z;
                v[1].z = 0.5f * target->size.z;
                v[2].z = 0.5f * target->size.z;
                break;
            case 1:
                setBoxCorner(&v[0], target, BOX_LEFT, BOX_TOP);
                setBoxCorner(&v[1], target, BOX_RIGHT, BOX_TOP);
                setBoxCorner(&v[2], target, BOX_RIGHT, BOX_BOTTOM);
                v[0].z = 0.5f * target->size.z;
                v[1].z = 0.5f * target->size.z;
                v[2].z = 0.5f * target->size.z;
                break;
            // Top
            case 2:
                setBoxCorner(&v[0], target, BOX_LEFT, BOX_TOP);
                setBoxCorner(&v[1], target, BOX_LEFT, BOX_TOP);
                setBoxCorner(&v[2], target, BOX_RIGHT, BOX_TOP);
                v[0].z = 0.5f * -target->size.z;
                v[1].z = 0.5f * target->size.z;
                v[2].z = 0.5f * target->size.z;
                break;
            case 3:
                setBoxCorner(&v[0], target, BOX_LEFT, BOX_TOP);
                setBoxCorner(&v[1], target, BOX_RIGHT, BOX_TOP);
                setBoxCorner(&v[2], target, BOX_RIGHT, BOX_TOP);
                v[0].z = 0.5f * -target->size.z;
                v[1].z = 0.5f * -target->size.z;
                v[2].z = 0.5f * target->size.z;
                break;
            // Left
            case 4:
                setBoxCorner(&v[0], target, BOX_LEFT, BOX_TOP);
                setBoxCorner(&v[1], target, BOX_LEFT, BOX_BOTTOM);
                setBoxCorner(&v[2], target, BOX_LEFT, BOX_BOTTOM);
                v[0].z = 0.5f * -target->size.z;
                v[1].z = 0.5f * -target->size.z;
                v[2].z = 0.5f * target->size.z;
                break;
            case 5:
                setBoxCorner(&v[0], target, BOX_LEFT, BOX_TOP);
                setBoxCorner(&v[1], target, BOX_LEFT, BOX_TOP);
                setBoxCorner(&v[2], target, BOX_LEFT, BOX_BOTTOM);
                v[0].z = 0.5f * -target->size.z;
                v[1].z = 0.5f * target->size.z;
                v[2].z = 0.5f * target->size.z;
                break;
            // Right
            case 6:
                setBoxCorner(&v[0], target, BOX_RIGHT, BOX_TOP);
                setBoxCorner(&v[1], target, BOX_RIGHT, BOX_BOTTOM);
                setBoxCorner(&v[2], target, BOX_RIGHT, BOX_BOTTOM);
                v[0].z = 0.5f * target->size.z;
                v[1].z = 0.5f * target->size.z;
                v[2].z = 0.5f * -target->size.z;
                break;
            case 7:
                setBoxCorner(&v[0], target, BOX_RIGHT, BOX_TOP);
                setBoxCorner(&v[1], target, BOX_RIGHT, BOX_TOP);
                setBoxCorner(&v[2], target, BOX_RIGHT, BOX_BOTTOM);
                v[0].z = 0.5f * target->size.z;
                v[1].z = 0.5f * -target->size.z;
                v[2].z = 0.5f * -target->size.z;
                break;
            // Back
            case 8:
                setBoxCorner(&v[0], target, BOX_LEFT, BOX_TOP);
                setBoxCorner(&v[1], target, BOX_LEFT, BOX_BOTTOM);
                setBoxCorner(&v[2], target, BOX_RIGHT, BOX_BOTTOM);
                v[0].z = 0.5f * -target->size.z;
                v[1].z = 0.5f * -target->size.z;
                v[2].z = 0.5f * -target->size.z;
                break;
            case 9:
                setBoxCorner(&v[0], target, BOX_LEFT, BOX_TOP);
                setBoxCorner(&v[1], target, BOX_RIGHT, BOX_TOP);
                setBoxCorner(&v[2], target, BOX_RIGHT, BOX_BOTTOM);
                v[0].z = 0.5f * -target->size.z;
                v[1].z = 0.5f * -target->size.z;
                v[2].z = 0.5f * -target->size.z;
                break;
            // Bottom
            case 10:
                setBoxCorner(&v[0], target, BOX_LEFT, BOX_BOTTOM);
                setBoxCorner(&v[1], target, BOX_LEFT, BOX_BOTTOM);
                setBoxCorner(&v[2], target, BOX_RIGHT, BOX_BOTTOM);
                v[0].z = 0.5f * -target->size.z;
                v[1].z = 0.5f * target->size.z;
                v[2].z = 0.5f * target->size.z;
                break;
            case 11:
                setBoxCorner(&v[0], target, BOX_LEFT, BOX_BOTTOM);
                setBoxCorner(&v[1], target, BOX_RIGHT, BOX_BOTTOM);
                setBoxCorner(&v[2], target, BOX_RIGHT, BOX_BOTTOM);
                v[0].z = 0.5f * -target->size.z;
                v[1].z = 0.5f * -target->size.z;
                v[2].z = 0.5f * target->size.z;
                break;
        }
        if (in3d == 1)
        {
            v[0].z += target->position.z;
            v[1].z += target->position.z;
            v[2].z += target->position.z;
        }
        face.normal.x = 0.0f;
        face.normal.y = 0.0f;
        face.normal.z = 0.0f;
        face.planeOffset = 0.0f;
        fn_8020AAB4(&face);
        f32 combinedRadius = beam.radius + face.radius;
        if (vertexDistance(&face.center, &beam.center) < combinedRadius)
        {
            if (fn_8020B5C8(beam, face, hit))
                return 1;
            if (fn_8020B5C8(face, beam, hit))
                return 1;
        }
    }
    return 0;
}

// NOT_DECOMPILED fn_8020B5C8
// NOT_DECOMPILED fn_8020BEEC
// NOT_DECOMPILED fn_8020C018
// NOT_DECOMPILED fn_8020C38C
// NOT_DECOMPILED fn_8020C570
// NOT_DECOMPILED fn_8020CA60
// NOT_DECOMPILED fn_8020CD90

static inline f32 interpolateOffset(EvtEntry * script, s32 slot, f32 end)
{
    return intplGetValue(INTPL_MODE_COS_IN_OUT, script->tempF[slot], end,
                         (s32) (1024.0f * script->tempF[0]), (s32) (1024.0f * script->tempF[1]));
}

s32 fn_802082E4(EvtEntry * script, bool isFirstCall);

s32 fn_802082E4(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    Vec3 pos = {0.0f, 0.0f, 0.0f};
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part8 = npcGetPartById(npc, 8);
    if (isFirstCall)
    {
        script->tempF[0] = 0.0f;
        script->tempF[1] = 0.5f;
        script->tempF[2] = part9->positionDelta.x;
        script->tempF[3] = part9->positionDelta.y;
        script->tempF[4] = part9->positionDelta.z;
        script->tempF[5] = part8->positionDelta.x;
        script->tempF[6] = part8->positionDelta.y;
        script->tempF[7] = part8->positionDelta.z;
    }

    script->tempF[0] += npc->deltaSeconds;
    if (script->tempF[0] >= script->tempF[1])
        script->tempF[0] = script->tempF[1];

    pos.x = interpolateOffset(script, 2, 85.0f);
    pos.y = interpolateOffset(script, 3, 60.0f);
    pos.z = interpolateOffset(script, 4, 100.0f);
    part9->positionDelta = pos;
    pos.x = interpolateOffset(script, 5, -50.0f);
    pos.y = interpolateOffset(script, 6, 60.0f);
    pos.z = interpolateOffset(script, 7, -100.0f);
    part8->positionDelta = pos;
    if (script->tempF[0] >= script->tempF[1])
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

}
