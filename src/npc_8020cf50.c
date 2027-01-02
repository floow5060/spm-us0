/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/memory.h>
#include <spm/effdrv.h>
#include <spm/npc_80207178.h>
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
#include <spm/mario_hit.h>
#include <spm/mot_fairy_enemy.h>
#include <evt_cmd.h>

extern "C" {

void fn_8014AA24(Vec3 * direction, f32 speed);
EffEntry * fn_800A7858(s32 type, f32 x, f32 y, f32 z);
void fn_800A7998(EffEntry * entry, s32 evtId, const char * name);
void fn_8020CF50(NPCEntry * npc);
s32 fn_8020D0AC(EvtEntry * script, bool isFirstCall);
s32 fn_8020D13C(EvtEntry * script, bool isFirstCall);

void fn_8020CF50(NPCEntry * npc)
{
    if (npc->unitWork[13] != -1)
    {
        spsndSFXOff(npc->unitWork[13]);
        npc->unitWork[13] = -1;
    }
    if (npc->unitWork[14] != -1)
    {
        spsndSFXOff(npc->unitWork[14]);
        npc->unitWork[14] = -1;
    }
    fn_8014AA24(NULL, 0.0f);
    if (npc->unitWork[10] != 0)
    {
        effDelete((EffEntry *) npc->unitWork[10]);
        npc->unitWork[10] = 0;
    }
    if (npc->unitWork[11] != 0)
    {
        effSoftDelete((EffEntry *) npc->unitWork[11]);
        npc->unitWork[11] = 0;
    }
    if (npc->unitWork[12] != 0)
    {
        effSoftDelete((EffEntry *) npc->unitWork[12]);
        npc->unitWork[12] = 0;
    }
}

s32 fn_8020D0AC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part4 = npcGetPartById(npc, 4);
    NPCPart * part3 = npcGetPartById(npc, 3);
    if (part3->work[3] != 0)
    {
        effSoftDelete((EffEntry *) part3->work[3]);
        part3->work[3] = 0;
        evtDeleteID(part3->work[2]);
        part3->work[2] = 0;
    }
    part4->flag2c |= 6;
    return EVT_RET_CONTINUE;
}

s32 fn_8020D13C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (!npc->unitWork[5])
    {
        EffEntry * effect;
        if (npc->unitWork[0] == 8)
            effect = fn_800A7858(2, npc->position.x, npc->position.y, npc->position.z);
        else
            effect = fn_800A7858(3, npc->position.x, npc->position.y, npc->position.z);
        fn_800A7998(effect, -1, npc->name);
        npc->unitWork[5] = (s32) effect;
    }
    return EVT_RET_CONTINUE;
}

typedef void (NpcPartCallback)(NPCEntry * npc, NPCPart * part);

bool fn_8014A104();
void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
EffEntry * fn_80250550(f32 x, f32 y, f32 z);
void fn_80250628(EffEntry * entry, s32 evtId, const char * name);
void fn_8020D498(NPCEntry * npc);
void fn_8020D4DC(NPCEntry * npc);
void fn_8020D584(NPCEntry * npc);
s32 fn_8020D9A0(EvtEntry * script, bool isFirstCall);
s32 fn_8020DA20(EvtEntry * script, bool isFirstCall);
s32 fn_8020DA84(EvtEntry * script, bool isFirstCall);
s32 fn_8020DB74(EvtEntry * script, bool isFirstCall);
void fn_8020DBE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_8020DBF8(NPCEntry * npc);
void fn_8020DBFC(NPCEntry * npc);
void fn_8020DCC8(NPCEntry * npc);
s32 fn_8020DD0C(EvtEntry * script, bool isFirstCall);

// Ends the script in unitWork[4]
void fn_8020D498(NPCEntry * npc)
{
    if (npc->unitWork[4] != 0)
    {
        evtDeleteID(npc->unitWork[4]);
        npc->unitWork[4] = 0;
    }
}

void fn_8020D4DC(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    npc->unitWork[3] = 1;
    npc->flag10 &= ~3;
    npc->flags_398 |= 1;
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npcDamageMario(npc, part, &pos, 0, part->attackPower, 4);
    NpcPartCallback * callback = (NpcPartCallback *) fn_801C258C(npc, 12);
    if (callback != NULL)
        callback(npc, part);
}

void fn_8020D584(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
    fn_801C91C4(&npc->m_Anim);
}

// Report whether bit 0 of the part flags is clear.
s32 fn_8020D9A0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 partId = evtGetValue(script, args[0]);
    EvtScriptCode result = args[1];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, partId);
    if (part->flag2c & 1)
        evtSetValue(script, result, 0);
    else
        evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

s32 fn_8020DA20(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    evtSetValue(script, result, 0);
    if (fn_8014A104())
        evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

// Returns whether the NPC has left the area of the fight
s32 fn_8020DA84(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, result, 0);
    if (npc->position.x < -230.0f || npc->position.x > 230.0f || npc->position.y < 0.0f ||
        npc->position.y > 300.0f || npc->position.z < -130.0f || npc->position.z > 130.0f)
    {
        evtSetValue(script, result, 1);
        return EVT_RET_CONTINUE;
    }
    // US0 repeats the lower bound test here, after excluding negative y.
    if (npc->unitWork[2] == 3 && npc->position.y < -50.0f)
    {
        evtSetValue(script, result, 1);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_CONTINUE;
}

// Waits until there are no more moving small missiles
s32 fn_8020DB74(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && npc->tribeId == NPC_BROBOT_SMALL_MISSILE &&
            npc->moveMode == NPC_MOVE_WALK)
            return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

void fn_8020DBE0(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->moveSpeed = 0.0f;
    npc->timerDuration[0] = 0.3f;
    npc->timerElapsed[0] = 0.0f;
    fn_801CAEE0(npc, part, pos);
}

void fn_8020DBF8(NPCEntry * npc)
{
    fn_801CB16C(npc);
}

// Sends the NPC back
void fn_8020DBFC(NPCEntry * npc)
{
    npc->moveMode = (NPCMoveMode) 12; // not in the enum yet
    npc->moveSpeed *= -1.0f;
    npc->timerDuration[0] = 3.0f;
    npc->timerElapsed[0] = 0.0f;
}

// Ends the effect in unitWork[0]
void fn_8020DCC8(NPCEntry * npc)
{
    if (npc->unitWork[0] != 0)
    {
        effSoftDelete((EffEntry *) npc->unitWork[0]);
        npc->unitWork[0] = 0;
    }
}

// Creates the short beam effect
s32 fn_8020DD0C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EffEntry * effect = fn_80250550(npc->position.x, npc->position.y, npc->position.z);
    npc->unitWork[0] = (s32) effect;
    fn_80250628(effect, -1, npc->name);
    return EVT_RET_CONTINUE;
}

f32 fn_801C2834(NPCEntry * npc);
s32 fn_8012AA1C();
s32 fn_8020E65C(EvtEntry * script, bool isFirstCall);
s32 fn_8020E9AC(EvtEntry * script, bool isFirstCall);
void fn_8020EF04(NPCEntry * npc);
s32 fn_8020F9F8(EvtEntry * script, bool isFirstCall);
void fn_8020FA68(NPCEntry * npc);
void fn_8020FA88(NPCEntry * npc);
void fn_8020FA98(NPCEntry * npc);
void fn_8020FAAC(NPCEntry * npc, NPCPart * part);

// Returns whether the player fits at a point 180 units in front of part 3
s32 fn_8020E65C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 3);
    marioGetPtr(); // the original doesn't use the result
    evtSetValue(script, result, 0);
    Vec3 pos;
    fn_801B3F84(part, &pos);
    pos.x += 180.0f * npc->axisMovementUnit;
    if (pos.y + fn_80130E40() >= 280.0f)
        return EVT_RET_CONTINUE;
    if (pos.y <= 100.0f)
        return EVT_RET_CONTINUE;
    if (pos.x - 0.5f * fn_80130D24() <= -50.0f)
        return EVT_RET_CONTINUE;
    if (pos.x + 0.5f * fn_80130D24() >= 250.0f)
        return EVT_RET_CONTINUE;
    evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

// Moves the NPC toward the height of the player, and in 3D also toward their depth
s32 fn_8020E9AC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 delta;
    delta.x = mario->position.x;
    delta.y = mario->position.y;
    delta.z = mario->position.z;
    delta.y -= 0.5f * fn_801C2834(npc);
    PSVECSubtract(&delta, &npc->position, &delta);
    delta.x = 0.0f;
    if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
        delta.z = 0.0f;
    if (PSVecMag(&delta) > 0.0f)
    {
        PSVECNormalize(&delta, &delta);
        npc->moveDelta.x += 0.67f * (100.0f * delta.x * npc->deltaSeconds);
        npc->moveDelta.y += 0.67f * (100.0f * delta.y * npc->deltaSeconds);
        npc->moveDelta.z += 0.67f * (100.0f * delta.z * npc->deltaSeconds);
    }
    return EVT_RET_CONTINUE;
}

// Deletes the effect in unitWork[1] and frees the memory in unitWork[6]
void fn_8020EF04(NPCEntry * npc)
{
    if (npc->unitWork[1] != 0)
    {
        effDelete((EffEntry *) npc->unitWork[1]);
        npc->unitWork[1] = 0;
    }
    if (npc->unitWork[6] != 0)
    {
        __memFree(HEAP_MAP, (void *) npc->unitWork[6]);
        npc->unitWork[6] = 0;
    }
}

s32 fn_8020F9F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    f32 value = 1.0f;
    if (fn_8012AA1C())
        value = 0.1f;
    evtSetFloat(script, result, value);
    return EVT_RET_CONTINUE;
}

// Stops the sound in unitWork[4] if unitWork[3] is set
void fn_8020FA68(NPCEntry * npc)
{
    if (npc->unitWork[3] != 0)
    {
        npc->unitWork[3] = 0;
        spsndSFXOff(npc->unitWork[4]);
    }
}

void fn_8020FA88(NPCEntry * npc)
{
    __memFree(HEAP_MAP, (void *) npc->unitWork[0]);
}

void fn_8020FA98(NPCEntry * npc)
{
    if (npc->unitWork[10] != 0)
        effDelete((EffEntry *) npc->unitWork[10]);
}

void fn_8020FAAC(NPCEntry * npc, NPCPart * part)
{
    npc->unitWork[12] = 40;
    npcDamageMario(npc, part, &part->position, 0, part->attackPower, 0);
}

// NOT_DECOMPILED fn_8020D000
// NOT_DECOMPILED fn_8020D1D0

void fn_800A79A4(EffEntry * entry, s32 id);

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

s32 fn_8020D814(EvtEntry * script, bool isFirstCall);

s32 fn_8020D814(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = NULL;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr(); // the original does not use the result
    if (npc != NULL)
        part = npcGetPartById(npc, id);
    if (isFirstCall)
    {
        Vec3 pos;
        fn_801B3F84(part, &pos);
        part->flag2c |= 1;
        part->m_Anim.flags |= 0x80;
        if (npc->unitWork[9] != 0)
            fn_800A79A4((EffEntry *) npc->unitWork[9], id);
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        setup->unitWork[0] = id;
        setup->unitWork[6] = npc->id;
        child = npcEntryFromSetupEnemy(0, &pos, 396, setup);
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
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_8020DC28

// NOT_DECOMPILED fn_8020DD5C
// NOT_DECOMPILED fn_8020E0FC
extern NpcWork56DA20 * lbl_8056DA20;
void fn_800A6CA0(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800A6CB4(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_8020E4F4(NPCEntry * npc, EffEntry * beam, Vec3 * points, s32 side);

void fn_8020E4F4(NPCEntry * npc, EffEntry * beam, Vec3 * points, s32 side)
{
    marioGetPtr();
    NPCPart * body = npcGetPartById(npc, 1);
    // US0 looks up the emitter but takes its position from the body pose.
    if (side == 0)
        npcGetPartById(npc, 6);
    else
        npcGetPartById(npc, 7);
    AnimPose * pose = animPoseGetAnimPosePtr(body->m_Anim.m_nPoseId);
    Vec3 * positions = (Vec3 *) pose->worldPositions->data;
    if (side == 0)
        points[0] = positions[lbl_8056DA20->unknown_0x18];
    else
        points[0] = positions[lbl_8056DA20->unknown_0x1c];

    Vec3 end;
    end = points[0];
    end.x -= 1000.0f;
    points[1] = end;
    points[2] = end;
    points[3] = end;
    points[2].z += 1.0f;
    points[3].z += -1.0f;
    fn_800A6CA0(beam, points[0].x, points[0].y, points[0].z);
    fn_800A6CB4(beam, points[1].x, points[1].y, points[1].z);
}

s32 fn_8020E7AC(EvtEntry * script, bool isFirstCall);

// Pushes the player in the direction in arg0 to arg2 for one second, by the distance in arg3. The
// movement gets slower toward the end. tempF[0] holds the time.
s32 fn_8020E7AC(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    f32 distance = evtGetFloat(script, args[3]);
    Vec3 direction = {x, y, z};
    f32 duration = 1.0f;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
    {
        script->tempF[0] = 0.0f;
        mario->unknown_0x134.x = 0.0f;
        mario->unknown_0x134.y = 0.0f;
        mario->unknown_0x134.z = 0.0f;
    }
    if (npc->deltaSeconds <= 0.0f)
        return EVT_RET_BLOCK_WEAK;

    f32 previous = script->tempF[0];
    script->tempF[0] += npc->deltaSeconds;
    if (script->tempF[0] > duration)
        script->tempF[0] = duration;
    if (script->tempF[0] - previous <= 0.0f)
        return EVT_RET_CONTINUE;
    f32 oldValue = intplGetValue(INTPL_MODE_CUBIC_OUT, 0.0f, distance, (s32) (1024.0f * previous),
                                 (s32) (1024.0f * duration));
    f32 newValue = intplGetValue(INTPL_MODE_CUBIC_OUT, 0.0f, distance,
                                 (s32) (1024.0f * script->tempF[0]), (s32) (1024.0f * duration));
    PSVECScale(&direction, &direction, newValue - oldValue);
    mario->position.x += direction.x;
    mario->position.y += direction.y;
    mario->position.z += direction.z;
    return EVT_RET_BLOCK_WEAK;
}
s32 fn_8020EABC(EvtEntry * script, bool isFirstCall);

// Lets the NPC swing along X and Y within its area. Uses the work of part 2: [3] turns it on, [4]
// and [7] are the durations in ms, [5] and [8] the times, [6] and [9] the amplitudes.
s32 fn_8020EABC(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 2);
    f32 durationX = 0.001f * part->work[4];
    f32 durationY = 0.001f * part->work[7];
    if (isFirstCall)
    {
        part->workF[5] = 0.75f * durationX;
        part->workF[8] = durationY - part->workF[5];
        part->workF[6] = 40.0f;
        part->workF[9] = 80.0f;
    }
    if (part->work[3] == 0)
        return EVT_RET_BLOCK_WEAK;
    if (npc->deltaSeconds <= 0.0f)
        return EVT_RET_BLOCK_WEAK;

    f32 previousX = part->workF[5];
    part->workF[5] += npc->deltaSeconds;
    if (part->workF[5] >= durationX)
        part->workF[5] -= durationX;
    f32 previousY = part->workF[8];
    part->workF[8] += npc->deltaSeconds;
    if (part->workF[8] >= durationY)
        part->workF[8] -= durationY;

    Vec3 delta;
    f32 oldX = (f32) sin(DEG_TO_RAD((360.0f * previousX / durationX)));
    f32 newX = (f32) sin(DEG_TO_RAD((360.0f * part->workF[5] / durationX)));
    delta.x = part->workF[6] * newX - part->workF[6] * oldX;
    f32 oldY = (f32) sin(DEG_TO_RAD((360.0f * previousY / durationY)));
    f32 newY = (f32) sin(DEG_TO_RAD((360.0f * part->workF[8] / durationY)));
    delta.y = part->workF[9] * newY - part->workF[9] * oldY;
    if (delta.x > 0.0f)
    {
        if (npc->position.x >= 230.0f)
            delta.x = 0.0f;
    }
    else if (delta.x < 0.0f)
    {
        if (npc->position.x <= -230.0f)
            delta.x = 0.0f;
    }
    if (delta.y > 0.0f)
    {
        if (npc->position.y >= 280.0f)
            delta.y = 0.0f;
    }
    else if (delta.y < 0.0f)
    {
        if (npc->position.y <= -70.0f)
            delta.y = 0.0f;
    }
    npc->moveDelta.x += delta.x;
    npc->moveDelta.y += delta.y;
    return EVT_RET_BLOCK_WEAK;
}

extern EvtScriptCode lbl_80462534[23];

EvtScriptCode * fn_8020ED7C(NPCEntry * npc, s32 damageType);

// Part 1 holds the active hit script ID in work[12].
static inline void restartHitScript(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    if (part != NULL)
    {
        if (part->work[12] != 0)
        {
            if (evtCheckID(part->work[12]))
                evtDeleteID(part->work[12]);
            part->work[12] = 0;
        }
        EvtEntry * entry = evtEntry(lbl_80462534, 0, 0x20);
        entry->ownerNPC = npc;
        part->work[12] = entry->id;
    }
}

// Returns the script for a hit, or NULL if the NPC goes on with its current one
EvtScriptCode * fn_8020ED7C(NPCEntry * npc, s32 damageType)
{
    marioGetPtr(); // the original doesn't use the result
    if ((s32) npc->hp <= 0)
        return npc->templateOnHitScript;
    NPCPart * part = npcGetPartById(npc, 1);
    if (part != NULL && part->work[13] != 0)
        return npc->templateOnHitScript;

    switch (damageType)
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 15:
        case 16:
        case 17:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 29:
        case 31:
        case 32:
        case 36:
            break;
        case 11:
        case 12:
        case 13:
        case 14:
            if (npc->hitPower > 0)
                restartHitScript(npc);
            return npc->templateOnHitScript;
        default:
            return npc->templateOnHitScript;
    }
    if (npc->hitPower > 0)
    {
        restartHitScript(npc);
        npc->attackedDamageType = 0;
    }
    return NULL;
}
// NOT_DECOMPILED fn_8020EF64
// NOT_DECOMPILED fn_8020F234
// NOT_DECOMPILED fn_8020F29C
double acos(double x);

extern const f32 lbl_805744DC; // NaN
extern const f32 lbl_805744E4; // Positive infinity
extern const f32 lbl_805744E8; // Negative infinity

void fn_8020F774(Vec3 * from, Vec3 * to, Vec3 * out, f32 maxAngle);

void fn_8020F774(Vec3 * from, Vec3 * to, Vec3 * out, f32 maxAngle)
{
    if (from->x == to->x && from->y == to->y && from->z == to->z)
    {
        *out = *from;
        return;
    }

    f32 dot = PSVECDotProduct(from, to);
    // US0 compares directly with NaN (always false) and with single-precision epsilon.
    if (lbl_805744DC == dot || 1.1920929e-7f == dot ||
        lbl_805744E4 == dot || lbl_805744E8 == dot)
    {
        *out = *from;
        return;
    }
    if (dot <= -1.0f)
        dot = -1.0f;
    if (dot >= 1.0f)
    {
        *out = *from;
        return;
    }

    f32 angle = 57.29578f * (f32) acos(dot);
    if (angle < 0.0f || angle > 180.0f)
    {
        *out = *from;
        return;
    }
    if (maxAngle >= angle)
    {
        *out = *to;
        return;
    }

    Vec3 axis;
    PSVECCrossProduct(from, to, &axis);
    f32 c = cosf(DEG_TO_RAD(maxAngle));
    f32 s = sinf(DEG_TO_RAD(maxAngle));
    f32 x = axis.x;
    f32 y = axis.y;
    f32 z = axis.z;

    // US0 uses the cross product as the rotation axis without normalizing it.
    Mtx34 rotation;
    rotation[0][3] = 0.0f;
    rotation[1][3] = 0.0f;
    rotation[2][3] = 0.0f;
    rotation[0][0] = (1.0f - c) * (x * x) + c;
    rotation[0][1] = (1.0f - c) * (x * y) - z * s;
    rotation[0][2] = (1.0f - c) * (x * z) + y * s;
    rotation[1][0] = (1.0f - c) * (x * y) + z * s;
    rotation[1][1] = (1.0f - c) * (y * y) + c;
    rotation[1][2] = (1.0f - c) * (y * z) - x * s;
    rotation[2][0] = (1.0f - c) * (x * z) - y * s;
    rotation[2][1] = (1.0f - c) * (y * z) + x * s;
    rotation[2][2] = (1.0f - c) * (z * z) + c;
    PSMTXMultVecSR(rotation, from, out);
}

s32 fn_8020DC2C(EvtEntry * script, bool isFirstCall);

s32 fn_8020DC2C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unknown_0x40c != NULL || npc->unknown_0x408 != NULL || npc->unknown_0x410 != 0)
        return EVT_RET_CONTINUE;
    if (npc->timerElapsed[0] >= npc->timerDuration[0])
        return EVT_RET_CONTINUE;
    npc->moveDelta.x = npc->unitWorkF[2] * (npc->unitWorkF[1] * npc->deltaSeconds);
    npc->moveDelta.y = npc->unitWorkF[3] * (npc->unitWorkF[1] * npc->deltaSeconds);
    npc->moveDelta.z = npc->unitWorkF[4] * (npc->unitWorkF[1] * npc->deltaSeconds);
    return EVT_RET_BLOCK_WEAK;
}

static inline f32 interpolateOffset(EvtEntry * script, f32 start, f32 end)
{
    return intplGetValue(INTPL_MODE_COS_IN_OUT, start, end,
                         (s32) (1024.0f * script->tempF[0]), (s32) (1024.0f * script->tempF[1]));
}

s32 fn_8020D598(EvtEntry * entry, bool isFirstCall);

s32 fn_8020D598(EvtEntry * entry, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) entry->ownerNPC;
    NPCPart * part8 = npcGetPartById(npc, 8);
    NPCPart * part9 = npcGetPartById(npc, 9);
    if (isFirstCall)
    {
        entry->tempF[0] = 0.0f;
        entry->tempF[1] = 1.0f;
        entry->lwF[0] = part8->positionDelta.x;
        entry->lwF[1] = part8->positionDelta.y;
        entry->lwF[2] = part8->positionDelta.z;
        entry->lwF[3] = part9->positionDelta.x;
        entry->lwF[4] = part9->positionDelta.y;
        entry->lwF[5] = part9->positionDelta.z;
    }

    entry->tempF[0] += npc->deltaSeconds;
    if (entry->tempF[0] < entry->tempF[1])
    {
        part8->positionDelta.x = interpolateOffset(entry, entry->lwF[0], -50.0f);
        part8->positionDelta.y = interpolateOffset(entry, entry->lwF[1], 30.0f);
        part8->positionDelta.z = interpolateOffset(entry, entry->lwF[2], -100.0f);
        part9->positionDelta.x = interpolateOffset(entry, entry->lwF[3], -50.0f);
        part9->positionDelta.y = interpolateOffset(entry, entry->lwF[4], 80.0f);
        part9->positionDelta.z = interpolateOffset(entry, entry->lwF[5], 100.0f);
        return EVT_RET_BLOCK_WEAK;
    }
    part8->positionDelta.x = -50.0f;
    part8->positionDelta.y = 30.0f;
    part8->positionDelta.z = -100.0f;
    part9->positionDelta.x = -50.0f;
    part9->positionDelta.y = 80.0f;
    part9->positionDelta.z = 100.0f;
    return EVT_RET_CONTINUE;
}

}
