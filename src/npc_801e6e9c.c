/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <msl/string.h>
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
/* 0x000 */ NPCEntry * npc;
/* 0x004 */ s32 evtId;
/* 0x008 */ s32 state;
/* 0x00C */ f32 elapsed; // seconds in this state
/* 0x010 */ s32 stage;
/* 0x014 */ u8 unknown_0x14[0x18 - 0x14];
/* 0x018 */ s32 done;
/* 0x01C */ u8 unknown_0x1c[0x3F4 - 0x1C];
/* 0x3F4 */ f32 blendDuration;
/* 0x3F8 */ f32 blendStart;
/* 0x3FC */ f32 blendEnd;
/* 0x400 */ f32 blendElapsed;
/* 0x404 */ f32 blendValue;
/* 0x408 */ f32 orbitPeriod;
/* 0x40C */ f32 orbitTime;
/* 0x410 */ Vec3 orbitPosition;
/* 0x41C */ f32 orbitAmplitudeX;
/* 0x420 */ f32 orbitAmplitudeY;
} NpcWork56DA18;
SIZE_ASSERT(NpcWork56DA18, 0x424)

extern NpcWork56DA18 * lbl_8056DA18;
extern EvtScriptCode lbl_8041D320[];

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBCA4(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801E6E9C(NPCEntry * npc);
void fn_801E6F18(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801E6F30(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801E6F48(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801E6F60(NPCEntry * npc);
void fn_801E6FA4();
s32 fn_801E6FE0(EvtEntry * script, bool isFirstCall);

// Stops the sounds and the effect of the NPC
void fn_801E6E9C(NPCEntry * npc)
{
    if (npc->unitWork[8] != -1)
    {
        spsndSFXOff(npc->unitWork[8]);
        npc->unitWork[8] = -1;
    }
    if (npc->unitWork[10] != -1)
    {
        spsndSFXOff(npc->unitWork[10]);
        npc->unitWork[10] = -1;
    }
    if (npc->unitWork[7] != 0)
    {
        effSoftDelete((EffEntry *) npc->unitWork[7]);
        npc->unitWork[7] = 0;
    }
    npc->unitWork[11] = 0;
}

void fn_801E6F18(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->flag8 &= ~0x8000000;
    npc->unitWork[11] = 0;
    fn_801CAEE0(npc, part, pos);
}

void fn_801E6F30(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->flag8 &= ~0x8000000;
    npc->unitWork[11] = 0;
    fn_801CB814(npc, part, pos);
}

void fn_801E6F48(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->flag8 &= ~0x8000000;
    npc->unitWork[11] = 0;
    fn_801CBCA4(npc, part, pos);
}

void fn_801E6F60(NPCEntry * npc)
{
    if (npc->unitWork[3] != 0)
    {
        effDelete((EffEntry *) npc->unitWork[3]);
        npc->unitWork[3] = 0;
    }
}

void fn_801E6FA4()
{
    evtDeleteID(lbl_8056DA18->evtId);
    __memFree(HEAP_MAP, lbl_8056DA18);
    lbl_8056DA18 = NULL;
}

// Creates the work and starts its script
s32 fn_801E6FE0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    lbl_8056DA18 = (NpcWork56DA18 *) __memAlloc(HEAP_MAP, sizeof(NpcWork56DA18));
    memset(lbl_8056DA18, 0, sizeof(NpcWork56DA18));
    lbl_8056DA18->npc = npc;
    EvtEntry * entry = evtEntryType(lbl_8041D320, 0, 0x20, 0);
    entry->ownerNPC = npc;
    lbl_8056DA18->evtId = entry->id;
    NpcWork56DA18 * work = lbl_8056DA18;
    work->orbitPeriod = 12.0f;
    work->orbitTime = 0.0f;
    work->orbitPosition = (Vec3) {0.0f, 0.0f, 0.0f};
    work->orbitAmplitudeX = 150.0f;
    work->orbitAmplitudeY = 32.0f;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801E70A4

s32 fn_801E7608(EvtEntry * script, bool isFirstCall);
void fn_801E77FC(NpcWork56DA18 * work);
s32 fn_801E79E4(EvtEntry * script, bool isFirstCall);
void fn_801EAA8C(NpcWork56DA18 * work);
void fn_801EAC88(NpcWork56DA18 * work);

// Changes the state. Nothing happens if it is already active.
s32 fn_801E7608(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 state = evtGetValue(script, args[0]);
    if (lbl_8056DA18->state != state)
    {
        lbl_8056DA18->state = state;
        lbl_8056DA18->elapsed = 0.0f;
        lbl_8056DA18->done = false;
        lbl_8056DA18->stage = 0;
    }
    return EVT_RET_CONTINUE;
}

void fn_801E7668(s32 animId);
void fn_801EBD74(NpcWork56DA18 * work);
void fn_801EBFC0(NpcWork56DA18 * work);

// Starts the change of blendValue that belongs to an animation
void fn_801E7668(s32 animId)
{
    switch (animId)
    {
        case 9:
        case 12:
        case 13:
        case 37:
            lbl_8056DA18->blendStart = 0.0f;
            lbl_8056DA18->blendEnd = 0.0f;
            lbl_8056DA18->blendValue = 0.0f;
            lbl_8056DA18->blendElapsed = 0.0f;
            lbl_8056DA18->blendDuration = 1.0f;
            break;
        case 14:
            lbl_8056DA18->blendStart = lbl_8056DA18->blendValue;
            lbl_8056DA18->blendEnd = 30.0f;
            lbl_8056DA18->blendElapsed = 0.0f;
            lbl_8056DA18->blendDuration = 0.5f;
            break;
        case 44:
            lbl_8056DA18->blendStart = lbl_8056DA18->blendValue;
            lbl_8056DA18->blendEnd = 360.0f;
            lbl_8056DA18->blendElapsed = 0.0f;
            lbl_8056DA18->blendDuration = 0.5f;
            break;
        case 45:
            lbl_8056DA18->blendStart = 0.0f;
            lbl_8056DA18->blendEnd = 360.0f;
            lbl_8056DA18->blendValue = 360.0f;
            lbl_8056DA18->blendElapsed = 0.0f;
            lbl_8056DA18->blendDuration = 1.0f;
            break;
        case 46:
            lbl_8056DA18->blendStart = lbl_8056DA18->blendValue;
            lbl_8056DA18->blendEnd = 60.0f;
            lbl_8056DA18->blendElapsed = 0.0f;
            lbl_8056DA18->blendDuration = 0.5f;
            break;
        default:
            lbl_8056DA18->blendStart = lbl_8056DA18->blendValue;
            lbl_8056DA18->blendEnd = 60.0f;
            lbl_8056DA18->blendElapsed = 0.0f;
            lbl_8056DA18->blendDuration = 1.0f;
            break;
    }
}

// Moves the pivot point of a part along with its offset
static inline void updatePartPivot(NPCEntry * npc, NPCPart * part)
{
    part->m_Anim.pivotPoint.x = part->positionDelta.x * npc->axisMovementUnit;
    part->m_Anim.pivotPoint.y = part->positionDelta.y;
    part->m_Anim.pivotPoint.z = part->positionDelta.z * npc->axisMovementUnit;
}

void fn_801E77FC(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    NPCPart * part11 = npcGetPartById(npc, 11);
    NPCPart * part12 = npcGetPartById(npc, 12);
    updatePartPivot(npc, part9);
    updatePartPivot(npc, part10);
    updatePartPivot(npc, part11);
    updatePartPivot(npc, part12);
    if (camCheck3d(CAM_ID_3D))
    {
        part9->m_Anim.rotation.y = 90.0f;
        part10->m_Anim.rotation.y = -90.0f;
        part11->m_Anim.rotation.y = 90.0f;
        part12->m_Anim.rotation.y = -90.0f;
    }
    else
    {
        part9->m_Anim.rotation.y = 0.0f;
        part10->m_Anim.rotation.y = 180.0f;
        part11->m_Anim.rotation.y = 180.0f;
        part12->m_Anim.rotation.y = 0.0f;
    }
}

// Waits for a stage of the current state, or for its end if the stage is 0 or less
s32 fn_801E79E4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 stage = evtGetValue(script, args[0]);
    if (stage <= 0)
        return lbl_8056DA18->done ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
    return lbl_8056DA18->stage >= stage ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_801E7A4C
// NOT_DECOMPILED fn_801E7DE0
// NOT_DECOMPILED fn_801E84BC
// NOT_DECOMPILED fn_801E90C0
// NOT_DECOMPILED fn_801E9C40
// NOT_DECOMPILED fn_801EA3BC

static inline void copyPartOffset(NPCPart * part, NPCPart * source)
{
    part->positionDelta.x = source->positionDelta.x;
    part->positionDelta.y = source->positionDelta.y;
    part->positionDelta.z = source->positionDelta.z;
}

// Places parts 2 to 5 around part 1
static inline void updateBodyParts(NPCEntry * npc)
{
    NPCPart * body = npcGetPartById(npc, 1);
    NPCPart * part = npcGetPartById(npc, 2);
    copyPartOffset(part, body);
    part->positionDelta.y += 40.0f;
    part = npcGetPartById(npc, 3);
    copyPartOffset(part, body);
    part->positionDelta.y += 20.0f;
    part = npcGetPartById(npc, 4);
    copyPartOffset(part, body);
    part = npcGetPartById(npc, 5);
    copyPartOffset(part, body);
    part->positionDelta.y += -20.0f;
}

// The path is a figure eight. Vertical motion runs at twice the horizontal frequency.
static inline void calcOrbitPosition(NpcWork56DA18 * orbit)
{
    orbit->orbitPosition.x = orbit->orbitAmplitudeX *
        -cosf(DEG_TO_RAD(reviseAngle(360.0f * orbit->orbitTime / orbit->orbitPeriod)));
    orbit->orbitPosition.y = orbit->orbitAmplitudeY *
        -cosf(DEG_TO_RAD(reviseAngle(720.0f * orbit->orbitTime / orbit->orbitPeriod))) +
        (175.0f + orbit->orbitAmplitudeY);
    orbit->orbitPosition.z = 0.0f;
}

// Starts in the middle of the path
static inline void resetOrbit()
{
    NpcWork56DA18 * orbit = lbl_8056DA18;
    orbit->orbitTime = orbit->orbitPeriod * 0.5f;
    calcOrbitPosition(orbit);
}

// Moves on along the path. unitWork[11] stops the movement.
static inline void updateOrbit()
{
    NpcWork56DA18 * orbit = lbl_8056DA18;
    f32 dt = orbit->npc->deltaSeconds;
    if (orbit->npc->unitWork[11] != 0)
        dt = 0.0f;
    orbit->orbitTime += dt;
    calcOrbitPosition(orbit);
}

static inline void setPartToOrbit(NPCPart * part)
{
    Vec3 * pos = &lbl_8056DA18->orbitPosition;
    part->positionDelta.x = pos->x;
    part->positionDelta.y = pos->y;
    part->positionDelta.z = pos->z;
}

void fn_801E8D74(NpcWork56DA18 * work);
void fn_801EA07C(NpcWork56DA18 * work);

// Puts all parts into their start positions
void fn_801E8D74(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    NPCPart * part11 = npcGetPartById(npc, 11);
    NPCPart * part12 = npcGetPartById(npc, 12);
    part6->positionDelta = (Vec3) {150.0f, 175.0f, 0.0f};
    part1->positionDelta = (Vec3) {0.0f, 130.0f, 0.0f};
    part9->positionDelta = (Vec3) {50.0f, 30.0f, -50.0f};
    part10->positionDelta = (Vec3) {-60.0f, 30.0f, 50.0f};
    part11->positionDelta = (Vec3) {-60.0f, 0.0f, -50.0f};
    part12->positionDelta = (Vec3) {60.0f, 0.0f, 50.0f};
    func_801c018c(part9, 38, true);
    func_801c018c(part10, 38, true);
    resetOrbit();
    work->done = true;
    updateBodyParts(npc);
}

// Lets the body dip by 20 units and come back within 0.15 seconds
void fn_801EA07C(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    // The original also looks up these parts, but doesn't use them
    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);
    updateOrbit();
    f32 t = work->elapsed;
    if (t < 0.075f)
    {
        part1->positionDelta.y =
            intplGetValue(INTPL_MODE_CUBIC_OUT, 130.0f, 110.0f, (s32) (1024.0f * t), 76);
        setPartToOrbit(part6);
        part6->positionDelta.y +=
            intplGetValue(INTPL_MODE_CUBIC_OUT, 0.0f, -20.0f, (s32) (1024.0f * t), 76);
    }
    else if (t < 0.15f)
    {
        t -= 0.075f;
        part1->positionDelta.y =
            intplGetValue(INTPL_MODE_LINEAR, 110.0f, 130.0f, (s32) (1024.0f * t), 76);
        setPartToOrbit(part6);
        part6->positionDelta.y +=
            intplGetValue(INTPL_MODE_LINEAR, -20.0f, 0.0f, (s32) (1024.0f * t), 76);
    }
    else
    {
        setPartToOrbit(part6);
        work->done = true;
    }
    updateBodyParts(npc);
}

// Lets the body move up and down for 2.25 seconds
void fn_801EAA8C(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    // The original also looks up these parts, but doesn't use them
    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);
    f32 t = work->elapsed;
    if (t < 2.25f)
    {
        while (t >= 1.0f)
            t -= 1.0f;
        part1->positionDelta.y = 80.0f + (-5.0f * sinf(DEG_TO_RAD(360.0f * t)));
        part6->positionDelta.y = 145.0f + (-5.0f * sinf(DEG_TO_RAD(360.0f * t)));
    }
    else
    {
        part1->positionDelta.y = 75.0f;
        part6->positionDelta.y = 140.0f;
        work->done = true;
    }
    updateBodyParts(npc);
}

// Lifts the body by 100 units
void fn_801EAC88(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    // The original also looks up these parts, but doesn't use them
    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);
    f32 t = work->elapsed;
    if (t < 0.35f)
    {
        part1->positionDelta.y =
            intplGetValue(INTPL_MODE_QUARTIC_OUT, 75.0f, 175.0f, (s32) (1024.0f * t), 512);
        part6->positionDelta.y =
            intplGetValue(INTPL_MODE_QUARTIC_OUT, 140.0f, 240.0f, (s32) (1024.0f * t), 512);
    }
    else
    {
        part1->positionDelta.y = 175.0f;
        part6->positionDelta.y = 240.0f;
        work->done = true;
    }
    if (work->stage <= 0 && work->elapsed >= 0.35f * 0.3f)
        work->stage = 1;
    updateBodyParts(npc);
}


// NOT_DECOMPILED fn_801EAE9C
// NOT_DECOMPILED fn_801EB298
// NOT_DECOMPILED fn_801EB930

// Prepares parts 9 and 10 for an attack
static inline void setAttackParts(NPCPart * part9, NPCPart * part10)
{
    part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
    part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
    part10->attackPower = 2;
    part9->attackPower = 2;
}

void fn_801EBD74(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    // The original also looks up these parts, but doesn't use them
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);
    if (work->stage <= 0)
    {
        work->stage = 1;
        func_801c018c(part1, 37, true);
        fn_801E7668(37);
        setAttackParts(part9, part10);
        func_801c018c(part6, 0, false);
    }
    if (work->stage == 1 && work->elapsed >= 8.0f / 60.0f)
        work->stage = 2;
    if (work->elapsed >= 1.6f)
    {
        work->stage = 99;
        work->done = true;
    }
    updateBodyParts(npc);
}

void fn_801EBFC0(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    npcGetPartById(npc, 1); // the original doesn't use the result
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    npcGetPartById(npc, 11); // the same
    npcGetPartById(npc, 12);
    if (work->stage <= 0)
    {
        work->stage = 1;
        func_801c018c(part6, 4, true);
        fn_801E7668(4);
        setAttackParts(part9, part10);
        work->done = true;
    }
    updateBodyParts(npc);
}

}
