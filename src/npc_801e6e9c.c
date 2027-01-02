/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mapdrv.h>
#include <spm/wpadmgr.h>
#include <spm/shadowdrv.h>
#include <spm/animdrv.h>
#include <spm/mobjdrv.h>
#include <spm/mario_fairy.h>
#include <spm/mot_fairy_enemy.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <msl/string.h>
#include <msl/stdio.h>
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
#include <evt_cmd.h>

extern "C" {

// Animation and model names referenced by the part tables and event scripts.
extern const char lbl_8033A8F8[] = "A_2a";
extern const char lbl_8033A900[] = "A_2b";
extern const char lbl_8033A908[] = "A_2c";
extern const char lbl_8033A910[] = "A_2d";
extern const char lbl_8033A918[] = "A_2e";
extern const char lbl_8033A920[] = "A_3a";
extern const char lbl_8033A928[] = "A_3b";
extern const char lbl_8033A930[] = "A_3c";
extern const char lbl_8033A938[] = "A_3d";
extern const char lbl_8033A940[] = "A_3e";
extern const char lbl_8033A948[] = "A_6a";
extern const char lbl_8033A950[] = "A_6b";
extern const char lbl_8033A958[] = "A_6c";
extern const char lbl_8033A960[] = "H_1a";
extern const char lbl_8033A968[] = "H_1b";
extern const char lbl_8033A970[] = "H_1c";
extern const char lbl_8033A978[] = "A_1a";
extern const char lbl_8033A980[] = "A_1b";
extern const char lbl_8033A988[] = "A_1c";
extern const char lbl_8033A990[] = "e_Dmenl_k";
extern const char lbl_8033A99C[] = "e_Dmenl_f";
extern const char lbl_8033A9A8[] = "e_Dmenl_lh";
extern const char lbl_8033A9B4[] = "e_Dmenl_rh";
extern const char lbl_8033A9C0[] = "e_Dmenl_s";
extern const char lbl_8033A9CC[] = "e_Dmenl_r";
extern const char lbl_8033A9D8[] = "MOBJ_frame_beam";
extern const char lbl_8033A9E8[] = "p_dot_luigi";

// Horizontal distance threshold in fn_801E70A4.
extern const f64 lbl_8033A9F8 = 25.0;

typedef struct
{
/* 0x000 */ NPCEntry * npc;
/* 0x004 */ s32 evtId;
/* 0x008 */ s32 state;
/* 0x00C */ f32 elapsed; // seconds in this state
/* 0x010 */ s32 stage;
/* 0x014 */ s32 handId;
/* 0x018 */ s32 done;
/* 0x01C */ Vec3 startOffsets[41]; // indexed by part ID
/* 0x208 */ Vec3 targetOffsets[41];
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
void fn_801E7A4C(NpcWork56DA18 * work);
void fn_801E7DE0(NpcWork56DA18 * work);
void fn_801EBD74(NpcWork56DA18 * work);
void fn_801EBFC0(NpcWork56DA18 * work);

static inline void resetBlend()
{
    lbl_8056DA18->blendStart = 0.0f;
    lbl_8056DA18->blendEnd = 0.0f;
    lbl_8056DA18->blendValue = 0.0f;
    lbl_8056DA18->blendElapsed = 0.0f;
    lbl_8056DA18->blendDuration = 1.0f;
}

// Starts the change of blendValue that belongs to an animation
void fn_801E7668(s32 animId)
{
    switch (animId)
    {
        // US0 dispatches 37 separately from the other reset animations.
        case 37:
            resetBlend();
            break;
        case 9:
        case 12:
        case 13:
            resetBlend();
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

typedef struct
{
    f32 time;
    s32 partId;
} PartTiming;
SIZE_ASSERT(PartTiming, 0x8)
extern PartTiming lbl_8041D420[35];

void fn_801E7A4C(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    NPCPart * part11 = npcGetPartById(npc, 11);
    NPCPart * part12 = npcGetPartById(npc, 12);
    f32 t = work->elapsed;
    if (work->stage <= 0)
    {
        work->stage = 1;
        part6->positionDelta = (Vec3) {0.0f, 195.0f, 0.0f};
        part1->positionDelta = (Vec3) {0.0f, 130.0f, 0.0f};
        part9->positionDelta = (Vec3) {50.0f, 90.0f, -50.0f};
        part10->positionDelta = (Vec3) {-60.0f, 90.0f, 50.0f};
        part11->positionDelta = (Vec3) {-60.0f, 0.0f, -50.0f};
        part12->positionDelta = (Vec3) {60.0f, 0.0f, 50.0f};
        updateBodyParts(npc);
        fn_801E7668(0);
        for (s32 i = 1; i < 41; i++)
        {
            NPCPart * part = npcGetPartById(npc, i);
            func_801c018c(npcGetPartById(npc, i), 0, true);
            part->m_Anim.flags |= 0x80;
        }
    }
    if (work->stage == 1)
    {
        PartTiming * timing = lbl_8041D420;
        BOOL done = true;
        for (; timing->partId != 0; timing++)
        {
            NPCPart * part = npcGetPartById(npc, timing->partId);
            if (part->m_Anim.flags & 0x80)
            {
                done = false;
                if (t >= timing->time)
                {
                    func_801c018c(part, 47, true);
                    part->m_Anim.flags &= ~0x80;
                }
            }
        }
        if (done)
            work->stage = 2;
    }
    else
        work->done = true;
}

static inline void interpolateOffset(NPCPart * part, Vec3 * start, f32 t, f32 x, f32 y, f32 z)
{
    part->positionDelta.x = intplGetValue(INTPL_MODE_COS_IN_OUT, start->x, x, (s32) (1024.0f * t), 512);
    part->positionDelta.y = intplGetValue(INTPL_MODE_COS_IN_OUT, start->y, y, (s32) (1024.0f * t), 512);
    part->positionDelta.z = intplGetValue(INTPL_MODE_COS_IN_OUT, start->z, z, (s32) (1024.0f * t), 512);
}

void fn_801E7DE0(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    NPCPart * part11 = npcGetPartById(npc, 11);
    NPCPart * part12 = npcGetPartById(npc, 12);
    if (work->stage <= 0)
    {
        work->stage = 1;
        fn_801E7668(0);
        work->startOffsets[6] = part6->positionDelta;
        work->startOffsets[1] = part1->positionDelta;
        work->startOffsets[9] = part9->positionDelta;
        work->startOffsets[10] = part10->positionDelta;
        work->startOffsets[11] = part11->positionDelta;
        work->startOffsets[12] = part12->positionDelta;
    }
    f32 t = work->elapsed;
    if (t < 0.5f)
    {
        interpolateOffset(part6, &work->startOffsets[6], t, 150.0f, 175.0f, 0.0f);
        interpolateOffset(part1, &work->startOffsets[1], t, 0.0f, 130.0f, 0.0f);
        interpolateOffset(part9, &work->startOffsets[9], t, 50.0f, 30.0f, -50.0f);
        interpolateOffset(part10, &work->startOffsets[10], t, -60.0f, 30.0f, 50.0f);
        interpolateOffset(part11, &work->startOffsets[11], t, -60.0f, 0.0f, -50.0f);
        interpolateOffset(part12, &work->startOffsets[12], t, 60.0f, 0.0f, 50.0f);
    }
    else
    {
        if (work->stage <= 1)
        {
            work->stage = 2;
            func_801c018c(part9, 43, false);
            func_801c018c(part10, 43, false);
        }
        part6->positionDelta = (Vec3) {150.0f, 175.0f, 0.0f};
        part1->positionDelta = (Vec3) {0.0f, 130.0f, 0.0f};
        part9->positionDelta = (Vec3) {50.0f, 30.0f, -50.0f};
        part10->positionDelta = (Vec3) {-60.0f, 30.0f, 50.0f};
        part11->positionDelta = (Vec3) {-60.0f, 0.0f, -50.0f};
        part12->positionDelta = (Vec3) {60.0f, 0.0f, 50.0f};
        func_801c018c(part9, 38, true);
        func_801c018c(part10, 38, true);
        work->done = true;
    }
    updateBodyParts(npc);
}

// The path is a figure eight. Vertical motion runs at twice the horizontal frequency.
static inline void calcOrbitPosition(NpcWork56DA18 * orbit)
{
    orbit->orbitPosition.x = orbit->orbitAmplitudeX *
        -cosf(DEG_TO_RAD(reviseAngle(360.0f * orbit->orbitTime / orbit->orbitPeriod)));
    f32 vertical = -cosf(DEG_TO_RAD(reviseAngle(720.0f * orbit->orbitTime / orbit->orbitPeriod)));
    orbit->orbitPosition.y = orbit->orbitAmplitudeY * vertical + (175.0f + orbit->orbitAmplitudeY);
    orbit->orbitPosition.z = 0.0f;
}

// Starts in the middle of the path
static inline void resetOrbit()
{
    NpcWork56DA18 * orbit = lbl_8056DA18;
    orbit->orbitTime = orbit->orbitPeriod / 2.0f;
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

void fn_801E84BC(NpcWork56DA18 * work);

void fn_801E84BC(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    NPCPart * part11 = npcGetPartById(npc, 11);
    NPCPart * part12 = npcGetPartById(npc, 12);
    if (work->stage <= 0)
    {
        work->stage = 1;
        func_801c018c(part6, 0, false);
        fn_801E7668(0);
        work->startOffsets[6] = part6->positionDelta;
        work->startOffsets[1] = part1->positionDelta;
        work->startOffsets[9] = part9->positionDelta;
        work->startOffsets[10] = part10->positionDelta;
        work->startOffsets[11] = part11->positionDelta;
        work->startOffsets[12] = part12->positionDelta;
        part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->attackPower = 2;
        part9->attackPower = 2;
        work->targetOffsets[6] = lbl_8056DA18->orbitPosition;
        for (s32 i = 1; i < 41; i++)
            npcGetPartById(npc, i)->m_Anim.flags &= ~0x80;
    }
    f32 t = work->elapsed;
    if (t < 0.5f)
    {
        updateOrbit();
        work->targetOffsets[6] = lbl_8056DA18->orbitPosition;
        part6->positionDelta.x = intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[6].x,
            work->targetOffsets[6].x, (s32) (1024.0f * t), 512);
        part6->positionDelta.y = intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[6].y,
            work->targetOffsets[6].y, (s32) (1024.0f * t), 512);
        part6->positionDelta.z = intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[6].z,
            work->targetOffsets[6].z, (s32) (1024.0f * t), 512);
        interpolateOffset(part1, &work->startOffsets[1], t, 0.0f, 130.0f, 0.0f);
        interpolateOffset(part9, &work->startOffsets[9], t, 50.0f, 30.0f, -50.0f);
        interpolateOffset(part10, &work->startOffsets[10], t, -60.0f, 30.0f, 50.0f);
        interpolateOffset(part11, &work->startOffsets[11], t, -60.0f, 0.0f, -50.0f);
        interpolateOffset(part12, &work->startOffsets[12], t, 60.0f, 0.0f, 50.0f);
    }
    else
    {
        updateOrbit();
        setPartToOrbit(part6);
        part1->positionDelta = (Vec3) {0.0f, 130.0f, 0.0f};
        part9->positionDelta = (Vec3) {50.0f, 30.0f, -50.0f};
        part10->positionDelta = (Vec3) {-60.0f, 30.0f, 50.0f};
        part11->positionDelta = (Vec3) {-60.0f, 0.0f, -50.0f};
        part12->positionDelta = (Vec3) {60.0f, 0.0f, 50.0f};
        func_801c018c(part9, 38, true);
        func_801c018c(part10, 38, true);
        work->done = true;
    }
    updateBodyParts(npc);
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

extern u8 lbl_803F9F08[8];
extern u8 lbl_8041BC48[8];
s32 fn_80175E3C();
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_801E90C0(NpcWork56DA18 * work);

void fn_801E90C0(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);
    MarioWork * mp = marioGetPtr();
    updateOrbit();
    setPartToOrbit(part6);
    if (work->stage == 0)
    {
        if (mp->position.x > npc->position.x)
            work->handId = 10;
        else
            work->handId = 9;
    }
    NPCPart * hand = npcGetPartById(npc, work->handId);
    if (work->elapsed < 8.0f / 60.0f)
    {
        if (work->stage < 1)
        {
            work->stage = 1;
            func_801c018c(hand, 39, false);
            part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
            part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
            part10->attackPower = 2;
            part9->attackPower = 2;
            func_801c018c(part6, 0, false);
        }
    }
    else if (work->elapsed < 56.0f / 60.0f)
    {
        f32 t = work->elapsed - 8.0f / 60.0f;
        if (work->handId == 9)
        {
            hand->positionDelta.x =
                intplGetValue(INTPL_MODE_LINEAR, 50.0f, 120.0f, (s32) (1024.0f * t), 819);
            hand->positionDelta.y =
                intplGetValue(INTPL_MODE_CUBIC_IN, 30.0f, 170.0f, (s32) (1024.0f * t), 819);
        }
        else
        {
            hand->positionDelta.x =
                intplGetValue(INTPL_MODE_LINEAR, -60.0f, -130.0f, (s32) (1024.0f * t), 819);
            hand->positionDelta.y =
                intplGetValue(INTPL_MODE_CUBIC_IN, 30.0f, 170.0f, (s32) (1024.0f * t), 819);
        }
    }
    else if (work->elapsed < 128.0f / 60.0f)
    {
        if (work->stage < 2)
        {
            work->stage = 2;
            func_801c018c(hand, 40, false);
            spsndSFXOn_3D("SFX_BS_DMNL_BIG_HAND1", &hand->position);
            hand->attackPower = 3;
        }
        if (work->handId == 9)
        {
            hand->positionDelta.x = 120.0f;
            hand->positionDelta.y = 170.0f;
        }
        else
        {
            hand->positionDelta.x = -130.0f;
            hand->positionDelta.y = 170.0f;
        }
    }
    else if (work->elapsed < 158.0f / 60.0f)
    {
        hand->hitboxScale = (Vec3) {90.0f, 90.0f, 90.0f};
        if (work->stage < 3)
        {
            work->stage = 3;
            func_801c018c(hand, 41, false);
            work->targetOffsets[work->handId] = hand->positionDelta;
            if (work->handId == 9)
            {
                work->targetOffsets[work->handId].x = 180.0f;
                work->targetOffsets[work->handId].y = 30.0f;
            }
            else
            {
                work->targetOffsets[work->handId].x = -190.0f;
                work->targetOffsets[work->handId].y = 30.0f;
            }
            if (!fn_80175E3C())
            {
                // US0 measures from part 9 for either hand.
                f32 x = npc->position.x + part9->positionDelta.x * npc->axisMovementUnit;
                f32 z = npc->position.z + part9->positionDelta.z * npc->axisMovementUnit;
                f32 dx = npc->axisMovementUnit * (mp->position.x - x);
                if (dx > 80.0f)
                    dx = 80.0f;
                if (dx < -80.0f)
                    dx = -80.0f;
                work->targetOffsets[work->handId].x += dx;
                f32 dz = npc->axisMovementUnit * (mp->position.z - z);
                // The Z threshold is 50, but the offset beyond it is 80.
                if (dz > 50.0f)
                    dz = 80.0f;
                if (dz < -50.0f)
                    dz = -80.0f;
                work->targetOffsets[work->handId].z += dz;
            }
        }
        f32 t = work->elapsed - 128.0f / 60.0f;
        if (work->handId == 9)
        {
            hand->positionDelta.x =
                intplGetValue(INTPL_MODE_LINEAR, 120.0f, work->targetOffsets[work->handId].x,
                    (s32) (1024.0f * t), 512);
            hand->positionDelta.y =
                intplGetValue(INTPL_MODE_CUBIC_IN, 170.0f, work->targetOffsets[work->handId].y,
                    (s32) (1024.0f * t), 512);
            hand->positionDelta.z =
                intplGetValue(INTPL_MODE_LINEAR, -50.0f, work->targetOffsets[work->handId].z,
                    (s32) (1024.0f * t), 512);
        }
        else
        {
            hand->positionDelta.x =
                intplGetValue(INTPL_MODE_LINEAR, -130.0f, work->targetOffsets[work->handId].x,
                    (s32) (1024.0f * t), 512);
            hand->positionDelta.y =
                intplGetValue(INTPL_MODE_CUBIC_IN, 170.0f, work->targetOffsets[work->handId].y,
                    (s32) (1024.0f * t), 512);
            hand->positionDelta.z =
                intplGetValue(INTPL_MODE_LINEAR, 50.0f, work->targetOffsets[work->handId].z,
                    (s32) (1024.0f * t), 512);
        }
    }
    else if (work->elapsed < 218.0f / 60.0f)
    {
        if (work->stage < 4)
        {
            work->stage = 4;
            fn_800C7B40(12, hand->position.x, 0.0f, hand->position.z, 1.0f);
            camShakeInit(1.0f, 1.0f, 0.0f, CAM_ID_3D, 1000);
            spsndSFXOn_3D("SFX_BS_DMNL_BIG_HAND_LANDING1", &hand->position);
        }
        hand->positionDelta.x = work->targetOffsets[work->handId].x;
        hand->positionDelta.y = work->targetOffsets[work->handId].y;
    }
    else if (work->elapsed < 242.0f / 60.0f)
    {
        if (work->stage < 5)
        {
            work->stage = 5;
            func_801c018c(hand, 42, false);
            spsndSFXOn_3D("SFX_BS_DMNL_NORMAL_HAND1", &hand->position);
            hand->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
            hand->attackPower = 2;
        }
        hand->positionDelta.x = work->targetOffsets[work->handId].x;
        hand->positionDelta.y = work->targetOffsets[work->handId].y;
    }
    else if (work->elapsed < 272.0f / 60.0f)
    {
        if (npc->unitWork[0] != 0)
            hand->unknown_0x4c = (u32) lbl_803F9F08;
        hand->hitFlags |= 0x80000000;
        f32 t = work->elapsed - 242.0f / 60.0f;
        f32 lift;
        if (work->handId == 9)
        {
            hand->positionDelta.x =
                intplGetValue(INTPL_MODE_COS_IN_OUT, work->targetOffsets[work->handId].x, 50.0f,
                    (s32) (1024.0f * t), 512);
            lift = sinf(DEG_TO_RAD(180.0f * t / 0.5f));
            hand->positionDelta.y =
                intplGetValue(INTPL_MODE_COS_IN_OUT, work->targetOffsets[work->handId].y, 30.0f,
                    (s32) (1024.0f * t), 512) +
                30.0f * lift;
            hand->positionDelta.z =
                intplGetValue(INTPL_MODE_COS_IN_OUT, work->targetOffsets[work->handId].z, -50.0f,
                    (s32) (1024.0f * t), 512);
        }
        else
        {
            hand->positionDelta.x =
                intplGetValue(INTPL_MODE_COS_IN_OUT, work->targetOffsets[work->handId].x, -60.0f,
                    (s32) (1024.0f * t), 512);
            lift = sinf(DEG_TO_RAD(180.0f * t / 0.5f));
            hand->positionDelta.y =
                intplGetValue(INTPL_MODE_COS_IN_OUT, work->targetOffsets[work->handId].y, 30.0f,
                    (s32) (1024.0f * t), 512) +
                30.0f * lift;
            hand->positionDelta.z =
                intplGetValue(INTPL_MODE_COS_IN_OUT, work->targetOffsets[work->handId].z, 50.0f,
                    (s32) (1024.0f * t), 512);
        }
    }
    else if (work->elapsed < 280.0f / 60.0f)
    {
        if (work->stage < 6)
        {
            work->stage = 6;
            func_801c018c(hand, 43, false);
            if (npc->unitWork[0] != 0)
                hand->unknown_0x4c = (u32) lbl_8041BC48;
            hand->hitFlags &= ~0x80000000;
        }
    }
    else
    {
        if (work->handId == 9)
        {
            hand->positionDelta.x = 50.0f;
            hand->positionDelta.y = 30.0f;
            hand->positionDelta.z = -50.0f;
        }
        else
        {
            hand->positionDelta.x = -60.0f;
            hand->positionDelta.y = 30.0f;
            hand->positionDelta.z = 50.0f;
        }
        work->done = true;
    }
    updateBodyParts(npc);
}

void fn_801E9C40(NpcWork56DA18 * work);

void fn_801E9C40(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);
    updateOrbit();
    f32 t = work->elapsed;
    if (t < 0.25f)
    {
        part1->positionDelta.y =
            intplGetValue(INTPL_MODE_COS_IN_OUT, 130.0f, 100.0f, (s32) (1024.0f * t), 256);
        setPartToOrbit(part6);
        part6->positionDelta.y +=
            intplGetValue(INTPL_MODE_COS_IN_OUT, 0.0f, -30.0f, (s32) (1024.0f * t), 256);
        part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->attackPower = 2;
        part9->attackPower = 2;
        func_801c018c(part6, 0, false);
    }
    else if (t < 0.35f)
    {
        work->stage = 1;
        part1->positionDelta.y = 100.0f;
        setPartToOrbit(part6);
        part6->positionDelta.y += -30.0f;
    }
    else if (t < 0.45f)
    {
        t -= 0.35f;
        if (t < 0.05f)
            work->stage = 2;
        else
            work->stage = 3;
        part1->positionDelta.y =
            intplGetValue(INTPL_MODE_CUBIC_OUT, 100.0f, 130.0f, (s32) (1024.0f * t), 358);
        setPartToOrbit(part6);
        part6->positionDelta.y +=
            intplGetValue(INTPL_MODE_CUBIC_OUT, -30.0f, 0.0f, (s32) (1024.0f * t), 358);
    }
    else
    {
        work->stage = 4;
        work->done = true;
        setPartToOrbit(part6);
    }
    updateBodyParts(npc);
}

// Lets the body dip by 20 units and come back within 0.15 seconds
void fn_801EA07C(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    // The original also looks up these parts, but doesn't use them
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

static inline f32 partSinDeg(f32 angle)
{
    return sinf(DEG_TO_RAD(angle));
}

void fn_801EA3BC(NpcWork56DA18 * work);

void fn_801EA3BC(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);
    bool starting = false;
    if (work->stage <= 0)
    {
        work->stage = 1;
        starting = true;
    }
    if (starting)
    {
        func_801c018c(part6, 0, false);
        work->startOffsets[6] = part6->positionDelta;
        work->startOffsets[1] = part1->positionDelta;
        work->startOffsets[9] = part9->positionDelta;
        work->startOffsets[10] = part10->positionDelta;
        switch (part9->m_Anim.currentAnim)
        {
            case 39:
            case 40:
            case 41:
            case 42:
                func_801c018c(part9, 43, false);
                part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
                part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
                part10->attackPower = 2;
                part9->attackPower = 2;
                break;
        }
        switch (part10->m_Anim.currentAnim)
        {
            case 39:
            case 40:
            case 41:
            case 42:
                func_801c018c(part10, 43, false);
                part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
                part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
                part10->attackPower = 2;
                part9->attackPower = 2;
                break;
        }
    }

    f32 t = work->elapsed;
    if (t < 0.5f)
    {
        part6->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[6].x, 0.0f, (s32) (1024.0f * t), 512);
        part6->positionDelta.y =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[6].y, 145.0f, (s32) (1024.0f * t), 512) +
            30.0f * partSinDeg(180.0f * t / 0.5f) * partSinDeg(180.0f * t / 0.5f);
    }
    else
    {
        part6->positionDelta = (Vec3) {0.0f, 145.0f, 0.0f};
    }
    if (work->elapsed < 0.5f)
    {
        part1->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[1].x, 0.0f, (s32) (1024.0f * t), 512);
        part1->positionDelta.y =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[1].y, 80.0f, (s32) (1024.0f * t), 512);
    }
    else
    {
        part1->positionDelta = (Vec3) {0.0f, 80.0f, 0.0f};
        work->done = true;
    }
    if (work->elapsed < 0.5f)
    {
        part9->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[9].x, 50.0f, (s32) (1024.0f * t), 512);
        part9->positionDelta.y =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[9].y, 30.0f, (s32) (1024.0f * t), 512) +
            30.0f * partSinDeg(180.0f * t / 0.5f);
        part9->positionDelta.z =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[9].z, -50.0f, (s32) (1024.0f * t), 512);
    }
    else
    {
        part9->positionDelta = (Vec3) {50.0f, 30.0f, -50.0f};
    }
    if (work->elapsed < 0.5f)
    {
        part10->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[10].x, -60.0f, (s32) (1024.0f * t), 512);
        part10->positionDelta.y =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[10].y, 30.0f, (s32) (1024.0f * t), 512) +
            30.0f * partSinDeg(180.0f * t / 0.5f);
        part10->positionDelta.z =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[10].z, 50.0f, (s32) (1024.0f * t), 512);
    }
    else
    {
        part10->positionDelta = (Vec3) {-60.0f, 30.0f, 50.0f};
    }
    updateBodyParts(npc);
}

// Lets the body move up and down for 2.25 seconds
void fn_801EAA8C(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    // The original also looks up these parts, but doesn't use them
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
    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    // The original also looks up these parts, but doesn't use them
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

// US0 evaluates the sine twice for the squared lift in both transitions.
void fn_801EAE9C(NpcWork56DA18 * work);

void fn_801EAE9C(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    // The four lookups are shared with the attacks that move the hands.
    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);
    const f32 transition = 0.35f;
    const f32 duration = 3.0f;
    const s32 steps = (s32) (1024.0f * transition);
    const f32 holdEnd = transition + duration;
    f32 t = work->elapsed;
    if (t < transition)
    {
        part1->positionDelta.y =
            intplGetValue(INTPL_MODE_QUARTIC_OUT, 175.0f, 75.0f, (s32) (1024.0f * t), steps);
        part6->positionDelta.y =
            intplGetValue(INTPL_MODE_QUARTIC_OUT, 240.0f, 140.0f, (s32) (1024.0f * t), steps);
    }
    else if (t < holdEnd)
    {
        const f32 cycles = 3.0f;
        f32 elapsed = t - transition;
        part1->positionDelta.y = 75.0f - 10.0f * partSinDeg(cycles * (360.0f * elapsed / duration));
        part6->positionDelta.y = 140.0f - 10.0f * partSinDeg(cycles * (360.0f * elapsed / duration));
    }
    else if (t < holdEnd + transition)
    {
        t -= holdEnd;
        part1->positionDelta.y =
            intplGetValue(INTPL_MODE_SIN_OUT, 75.0f, 130.0f, (s32) (1024.0f * t), steps);
        part6->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, 0.0f, 150.0f, (s32) (1024.0f * t), steps);
        part6->positionDelta.y =
            intplGetValue(INTPL_MODE_COS_IN_OUT, 140.0f, 175.0f, (s32) (1024.0f * t), steps) +
            30.0f * partSinDeg(180.0f * t / transition) * partSinDeg(180.0f * t / transition);
    }
    else
    {
        part1->positionDelta.y = 130.0f;
        part6->positionDelta.y = 175.0f;
        resetOrbit();
        work->done = true;
    }
    updateBodyParts(npc);
}

void fn_801EB298(NpcWork56DA18 * work);

void fn_801EB298(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    NPCPart * part11 = npcGetPartById(npc, 11);
    NPCPart * part12 = npcGetPartById(npc, 12);
    if (work->stage <= 0)
    {
        work->stage = 1;
        work->startOffsets[6] = part6->positionDelta;
        work->startOffsets[1] = part1->positionDelta;
        work->startOffsets[9] = part9->positionDelta;
        work->startOffsets[10] = part10->positionDelta;
        work->startOffsets[11] = part11->positionDelta;
        work->startOffsets[12] = part12->positionDelta;
        switch (part9->m_Anim.currentAnim)
        {
            case 39:
            case 40:
            case 41:
            case 42:
                func_801c018c(part9, 43, false);
                part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
                part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
                break;
        }
        switch (part10->m_Anim.currentAnim)
        {
            case 39:
            case 40:
            case 41:
            case 42:
                func_801c018c(part10, 43, false);
                part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
                part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
                break;
        }
        func_801c018c(part6, 25, false);
        func_801c018c(part1, 44, false);
        fn_801E7668(44);
        part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        // US0 writes part 10's attack power twice here.
        part10->attackPower = 2;
        part9->attackPower = 2;
        func_801c018c(part6, 0, false);
    }

    f32 t = work->elapsed;
    if (t < 2.0f)
    {
        part1->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[1].x, 0.0f, (s32) (1024.0f * t), 2048);
        part1->positionDelta.y =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[1].y, 30.0f, (s32) (1024.0f * t), 2048);
        part6->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[6].x, 0.0f, (s32) (1024.0f * t), 2048);
        part6->positionDelta.y =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[6].y, 95.0f, (s32) (1024.0f * t), 2048) +
            30.0f * partSinDeg(180.0f * t / 2.0f) * partSinDeg(180.0f * t / 2.0f);
        part9->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[9].x, 0.0f, (s32) (1024.0f * t), 2048);
        part9->positionDelta.z =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[9].z, 0.0f, (s32) (1024.0f * t), 2048);
        part10->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[10].x, 0.0f, (s32) (1024.0f * t), 2048);
        part10->positionDelta.z =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[10].z, 0.0f, (s32) (1024.0f * t), 2048);
        part11->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[11].x, 0.0f, (s32) (1024.0f * t), 2048);
        part11->positionDelta.z =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[11].z, 0.0f, (s32) (1024.0f * t), 2048);
        part12->positionDelta.x =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[12].x, 0.0f, (s32) (1024.0f * t), 2048);
        part12->positionDelta.z =
            intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[12].z, 0.0f, (s32) (1024.0f * t), 2048);
    }
    else
    {
        part1->positionDelta.x = 0.0f;
        part1->positionDelta.y = 30.0f;
        part6->positionDelta.x = 0.0f;
        part6->positionDelta.y = 95.0f;
        work->done = true;
    }
    updateBodyParts(npc);
}

static inline f32 partOffset(f32 start, f32 end, f32 t)
{
    return intplGetValue(INTPL_MODE_COS_IN_OUT, start, end, (s32) (1024.0f * t), 1024);
}

void fn_801EB930(NpcWork56DA18 * work);

void fn_801EB930(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    NPCPart * part11 = npcGetPartById(npc, 11);
    NPCPart * part12 = npcGetPartById(npc, 12);
    if (work->stage <= 0)
    {
        work->stage = 1;
        func_801c018c(part1, 46, false);
        fn_801E7668(46);
    }
    if (work->elapsed < 1.0f)
    {
        // Hold the initial pose for one second.
    }
    else if (work->elapsed < 2.0f)
    {
        f32 t = work->elapsed - 1.0f;
        part1->positionDelta.y = partOffset(30.0f, 130.0f, t);
        part6->positionDelta.x = partOffset(0.0f, 150.0f, t);
        part6->positionDelta.y = partOffset(95.0f, 175.0f, t) +
                                 30.0f * partSinDeg(180.0f * t) * partSinDeg(180.0f * t);
        part9->positionDelta.x = partOffset(0.0f, 50.0f, t);
        part9->positionDelta.z = partOffset(0.0f, -50.0f, t);
        part10->positionDelta.x = partOffset(0.0f, -60.0f, t);
        part10->positionDelta.z = partOffset(0.0f, 50.0f, t);
        part11->positionDelta.x = partOffset(0.0f, -60.0f, t);
        part11->positionDelta.z = partOffset(0.0f, -50.0f, t);
        part12->positionDelta.x = partOffset(0.0f, 60.0f, t);
        part12->positionDelta.z = partOffset(0.0f, 50.0f, t);
    }
    else
    {
        part1->positionDelta.x = 0.0f;
        part1->positionDelta.y = 130.0f;
        part6->positionDelta.x = 150.0f;
        part6->positionDelta.y = 175.0f;
        if (work->stage == 1)
        {
            work->stage = 2;
            func_801c018c(part6, 0, false);
        }
        work->done = true;
    }
    updateBodyParts(npc);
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
        part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->attackPower = 2;
        part9->attackPower = 2;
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
        part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->attackPower = 2;
        part9->attackPower = 2;
        work->done = true;
    }
    updateBodyParts(npc);
}

void fn_801EC1B0(NpcWork56DA18 * work);

void fn_801EC1B0(NpcWork56DA18 * work)
{
    NPCEntry * npc = work->npc;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part1 = npcGetPartById(npc, 1);
    NPCPart * part9 = npcGetPartById(npc, 9);
    NPCPart * part10 = npcGetPartById(npc, 10);
    NPCPart * part11 = npcGetPartById(npc, 11);
    NPCPart * part12 = npcGetPartById(npc, 12);
    if (work->stage <= 0)
    {
        work->stage = 1;
        func_801c018c(part6, 0, false);
        fn_801E7668(0);
        work->startOffsets[6] = part6->positionDelta;
        work->startOffsets[1] = part1->positionDelta;
        work->startOffsets[9] = part9->positionDelta;
        work->startOffsets[10] = part10->positionDelta;
        work->startOffsets[11] = part11->positionDelta;
        work->startOffsets[12] = part12->positionDelta;
        part9->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
        part10->attackPower = 2;
        part9->attackPower = 2;
        resetOrbit();
        work->targetOffsets[6] = lbl_8056DA18->orbitPosition;
    }
    f32 t = work->elapsed;
    if (t < 0.5f)
    {
        work->targetOffsets[6] = lbl_8056DA18->orbitPosition;
        part6->positionDelta.x = intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[6].x,
            work->targetOffsets[6].x, (s32) (1024.0f * t), 512);
        part6->positionDelta.y = intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[6].y,
            work->targetOffsets[6].y, (s32) (1024.0f * t), 512);
        part6->positionDelta.z = intplGetValue(INTPL_MODE_COS_IN_OUT, work->startOffsets[6].z,
            work->targetOffsets[6].z, (s32) (1024.0f * t), 512);
        interpolateOffset(part1, &work->startOffsets[1], t, 0.0f, 130.0f, 0.0f);
        interpolateOffset(part9, &work->startOffsets[9], t, 50.0f, 30.0f, -50.0f);
        interpolateOffset(part10, &work->startOffsets[10], t, -60.0f, 30.0f, 50.0f);
        interpolateOffset(part11, &work->startOffsets[11], t, -60.0f, 0.0f, -50.0f);
        interpolateOffset(part12, &work->startOffsets[12], t, 60.0f, 0.0f, 50.0f);
    }
    else
    {
        setPartToOrbit(part6);
        part1->positionDelta = (Vec3) {0.0f, 130.0f, 0.0f};
        part9->positionDelta = (Vec3) {50.0f, 30.0f, -50.0f};
        part10->positionDelta = (Vec3) {-60.0f, 30.0f, 50.0f};
        part11->positionDelta = (Vec3) {-60.0f, 0.0f, -50.0f};
        part12->positionDelta = (Vec3) {60.0f, 0.0f, 50.0f};
        func_801c018c(part9, 38, true);
        func_801c018c(part10, 38, true);
        work->done = true;
    }
    updateBodyParts(npc);
}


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
s32 fn_801EDA60(EvtEntry * script, bool isFirstCall);
void fn_801EDC64(NPCEntry * npc, NPCPart * part, s32 type, Vec3 * pos, s32 arg);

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
    child->elapsedTicks = 0;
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

void fn_801ED0A0(NPCPart * part, Unk updateArg);

static inline void placeSegment(NPCPart * segment, Unk updateArg, f32 angle, f32 time,
                                Vec3 * points, f32 * knots, Vec3 * coeff)
{
    spline_getvalue(&segment->positionDelta, 3, points, knots, coeff, time);
    fn_801C14D8(segment, updateArg);
    segment->m_Anim.unknown_0x8c = angle;
}

static inline void copyOffset(Vec3 * out, NPCPart * part)
{
    out->x = part->positionDelta.x;
    out->y = part->positionDelta.y;
    out->z = part->positionDelta.z;
}

static inline void bendSegments(Vec3 * points, const Vec3 & start, const Vec3 & end)
{
    points[0].x = start.x;
    points[0].y = start.y;
    points[0].z = start.z;
    points[2].x = end.x;
    points[2].y = end.y;
    points[2].z = end.z;
    points[1].x = 0.25f * start.x + 0.75f * end.x;
    points[1].y = 0.6f * start.y + 0.4f * end.y;
}

// Place the connecting segments along five curves defined by Super Dimentio's parts.
void fn_801ED0A0(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    f32 angle = -camGetPtr(CAM_ID_3D)->targetAngle;
    NPCPart * part6 = npcGetPartById(npc, 6);
    NPCPart * part7 = npcGetPartById(npc, 7);
    NPCPart * part8 = npcGetPartById(npc, 8);
    NPCPart * root = npcGetPartById(npc, 1);
    NPCPart * part11 = npcGetPartById(npc, 11);
    NPCPart * part12 = npcGetPartById(npc, 12);
    NPCPart * leftHand = npcGetPartById(npc, 9);
    NPCPart * rightHand = npcGetPartById(npc, 10);
    // The three spline buffers each have space for ten entries. This pose uses three.
    Vec3 points[10], coeff[10];
    f32 knots[10];
    NPCPart * segment;
    s32 i;
    Vec3 start, end;

    // Parts 7 and 8 use part 6 as their anchor.
    if (part6 != NULL)
    {
        copyOffset(&start, part6);
        start.y -= 10.0f;
        copyOffset(&end, root);
        end.y += 75.0f;
        bendSegments(points, start, end);
        if (points[1].y < 3.0f + end.y)
            points[1].y = 3.0f + end.y;
        points[1].z = 0.5f * start.z + 0.5f * end.z;
        spline_maketable(3, points, knots, coeff);
        for (i = 13; i < 17; i++)
        {
            segment = npcGetPartById(npc, i);
            if (segment != NULL)
            {
                f32 time = (16 - i) / 3.0f;
                placeSegment(segment, updateArg, angle, time, points, knots, coeff);
            }
        }
    }
    if (part7 != NULL)
    {
        part7->positionDelta.x = part6->positionDelta.x;
        part7->positionDelta.y = part6->positionDelta.y;
        part7->positionDelta.z = part6->positionDelta.z;
        part7->positionDelta.y += 50.0f;
        part7->positionDelta.x -= 36.0f * cosf(DEG_TO_RAD(part6->m_Anim.unknown_0x8c));
        part7->positionDelta.z -= 36.0f * -sinf(DEG_TO_RAD(part6->m_Anim.unknown_0x8c));
    }
    if (part8 != NULL)
    {
        part8->positionDelta.x = part6->positionDelta.x;
        part8->positionDelta.y = part6->positionDelta.y;
        part8->positionDelta.z = part6->positionDelta.z;
        part8->positionDelta.y += 38.0f;
        part8->positionDelta.x += 36.0f * cosf(DEG_TO_RAD(part6->m_Anim.unknown_0x8c));
        part8->positionDelta.z += 36.0f * -sinf(DEG_TO_RAD(part6->m_Anim.unknown_0x8c));
    }
    if (part11 != NULL)
    {
        copyOffset(&start, root);
        start.y += 15.0f;
        start.x -= 10.0f;
        start.z -= 10.0f;
        copyOffset(&end, part11);
        end.y += 70.0f;
        end.x += 20.0f;
        end.z += 20.0f;
        bendSegments(points, start, end);
        points[1].z = 0.5f * start.z + 0.5f * end.z;
        spline_maketable(3, points, knots, coeff);
        for (i = 17; i < 23; i++)
        {
            segment = npcGetPartById(npc, i);
            if (segment != NULL)
            {
                f32 time = (22 - i) / 5.0f;
                placeSegment(segment, updateArg, angle, time, points, knots, coeff);
            }
        }
    }
    if (part12 != NULL)
    {
        copyOffset(&start, root);
        start.y += 15.0f;
        start.x -= 10.0f;
        start.z -= 10.0f;
        copyOffset(&end, part12);
        end.y += 70.0f;
        end.x -= 20.0f;
        end.z -= 20.0f;
        bendSegments(points, start, end);
        points[1].z = 0.5f * start.z + 0.5f * end.z;
        spline_maketable(3, points, knots, coeff);
        for (i = 23; i < 29; i++)
        {
            segment = npcGetPartById(npc, i);
            if (segment != NULL)
            {
                f32 time = (28 - i) / 5.0f;
                placeSegment(segment, updateArg, angle, time, points, knots, coeff);
            }
        }
    }

    // US0 gates both arm chains on part 11, even though their endpoints are parts 9 and 10.
    if (part11 != NULL)
    {
        copyOffset(&start, root);
        start.y += 15.0f;
        start.x += 10.0f;
        start.z -= 10.0f;
        copyOffset(&end, leftHand);
        end.y += 30.0f;
        end.x -= 5.0f;
        end.z += 20.0f;
        bendSegments(points, start, end);
        if (points[1].y > 76.0f)
            points[1].y = 76.0f;
        if (points[2].y > 40.0f)
        {
            f32 limit = 80.0f * (points[2].x - 40.0f) / 76.0f;
            if (points[1].x < limit)
                points[1].x = limit;
        }
        if (points[1].x > 130.0f)
            points[1].x = 130.0f;
        points[1].z = 0.5f * start.z + 0.5f * end.z;
        spline_maketable(3, points, knots, coeff);
        for (i = 29; i < 35; i++)
        {
            segment = npcGetPartById(npc, i);
            if (segment != NULL)
            {
                f32 time = (34 - i) / 5.0f;
                placeSegment(segment, updateArg, angle, time, points, knots, coeff);
            }
        }
    }
    if (part11 != NULL)
    {
        copyOffset(&start, root);
        start.y += 15.0f;
        start.x -= 10.0f;
        start.z += 10.0f;
        copyOffset(&end, rightHand);
        end.y += 30.0f;
        end.x += 5.0f;
        end.z -= 20.0f;
        bendSegments(points, start, end);
        if (points[1].y > 76.0f)
            points[1].y = 76.0f;
        if (points[2].y > 40.0f)
        {
            f32 limit = -80.0f * (points[2].x - 40.0f) / 76.0f;
            if (points[1].x > limit)
                points[1].x = limit;
        }
        if (points[1].x < -30.0f)
            points[1].x = -30.0f;
        points[1].z = 0.5f * start.z + 0.5f * end.z;
        spline_maketable(3, points, knots, coeff);
        for (i = 35; i < 41; i++)
        {
            segment = npcGetPartById(npc, i);
            if (segment != NULL)
            {
                f32 time = (40 - i) / 5.0f;
                placeSegment(segment, updateArg, angle, time, points, knots, coeff);
            }
        }
    }
}

// Movement and jump timer for the 8-bit Luigis.
s32 fn_801EDA60(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
    {
        if (npc->position.x < mario->position.x)
            npc->unitWork[2] = 100;
        else
            npc->unitWork[2] = -100;
        npc->unitWork[3] = 0;
        npc->unitWork[4] = irand(2000) + 100;
    }

    npc->moveDelta.x = npc->unitWork[2] * npc->deltaSeconds;
    npc->moveDelta.z = npc->unitWork[3] * npc->deltaSeconds;
    if (npc->unknown_0x40c != NULL)
    {
        if (npc->unitWork[4] > 0)
        {
            npc->unitWork[4] -= (s32) (1000.0f * npc->deltaSeconds);
            if (npc->unitWork[4] <= 0)
            {
                npc->unknown_0x3bc = 200.0f + irand(200);
                npc->gravity = 0.8f;
                fn_801C8FB0(npc, &npc->m_Anim);
                npcSetAnim(npc, 26, true);
                spsndSFXOn_3D("SFX_BS_DMNL_DOTRUIGI_JUMP1", &npc->position);
            }
            else
                fn_801C9044(npc, &npc->m_Anim);
        }
        else
        {
            npc->unitWork[4] = irand(2000) + 100;
            fn_801C9044(npc, &npc->m_Anim);
        }
    }
    else
    {
        fn_801C8FB0(npc, &npc->m_Anim);
        npcSetAnim(npc, 26, false);
    }

    if (npc->unknown_0x408 != NULL)
    {
        npc->flags_398 |= 1;
        npc->unitWork[5] = 1;
        return EVT_RET_BLOCK_WEAK;
    }
    return (npc->unknown_0x654 & 1) ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

void fn_801EDC64(NPCEntry * npc, NPCPart * part, s32 type, Vec3 * pos, s32 arg)
{
    (void) part;
    (void) type;
    (void) arg;
    npcSfxOn(npc, "SFX_BS_DMNL_DOTRUIGI_DAMAGE1", pos);
}

BOOL fn_801EDCD0()
{
    if (!animGroupBaseAsync("MOBJ_frame_block", 0, NULL))
        return false;
    NpcWork56DA1C * bwp = lbl_8056DA1C;
    bwp->state = 1;
    bwp->max = sizeof(lbl_8041EEB8) / sizeof(*lbl_8041EEB8);
    if (bwp->max > LBBLOCK_MAX)
        __assert2("npc_dimeen_l.c", 4147, "bwp->max <= LBBLOCK_MAX",
                  "ブロック定義数オーバー max=%d > LBBLOCK_MAX", bwp->max);

    NpcWork56DA1CEntry * entry = bwp->entries;
    NpcData41EEB8 * def = lbl_8041EEB8;
    for (s32 i = 0; i < bwp->max; entry++, def++, i++)
    {
        char name[16];
        sprintf(name, "LBB_%d", i);
        if (!mobjNameToPtrNoAssert(name))
            mobjEntry(name, "MOBJ_frame_block");
        entry->position.x = def->points[0].position.x;
        entry->position.y = def->points[0].position.y;
        entry->position.z = def->points[0].position.z;
        mobjSetPosition(name, entry->position.x, entry->position.y, entry->position.z);
        MobjEntry * obj = mobjNameToPtr(name);
        mobjHitEntry(obj, 4);
        mobjCalcMtx(obj);
        entry->mobj = obj;
        animPoseSetAnim(obj->animPoseId, "Z_2", true);
    }
    return true;
}

// NOT_DECOMPILED fn_801EDEA0

extern MiscSetupDataV6 lbl_803EADC8;
s32 fn_801D0B64();
s32 fn_801EE108(EvtEntry * script, bool isFirstCall);
s32 fn_801EE6D8(EvtEntry * script, bool isFirstCall);
s32 fn_801EE8D4(EvtEntry * script, bool isFirstCall);

static inline BOOL blocksFinished(NpcWork56DA1C * bwp)
{
    BOOL done = true;
    NpcWork56DA1CEntry * entry = bwp->entries;
    for (s32 i = 0; i < bwp->max; i++, entry++)
    {
        if (entry->npc->unitWork[2] > 0)
        {
            done = false;
            break;
        }
    }
    return done;
}

s32 fn_801EE108(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NpcWork56DA1C * bwp = lbl_8056DA1C;
    MarioWork * mario = marioGetPtr();
    f32 dt = 0.0f;
    if (bwp == NULL)
        return EVT_RET_CONTINUE;
    if (bwp->entries[0].npc != NULL)
        dt = bwp->entries[0].npc->deltaSeconds;

    s32 i;
    NpcWork56DA1CEntry * entry;
    switch (bwp->state)
    {
        case 3:
            bwp->state = 4;
            entry = bwp->entries;
            for (i = 0; i < bwp->max; entry++, i++)
            {
                animPoseSetAnim(entry->mobj->animPoseId, "E_1", true);
                entry->npc = npcEntryFromSetupEnemy(0, &entry->position, 102, &lbl_803EADC8);
                entry->npc->unitWork[0] = i;
            }
            // fallthrough
        case 4:
        {
            BOOL ready = true;
            NpcWork56DA1CEntry * block = bwp->entries;
            for (i = 0; i < bwp->max; block++, i++)
            {
                if (evtCheckID(block->npc->onSpawnEvtId))
                    ready = false;
            }
            if (ready)
            {
                entry = bwp->entries;
                for (i = 0; i < bwp->max; entry++, i++)
                    startChildScript(entry->npc);
                bwp->state = 5;
            }
            break;
        }
        case 5:
            fn_801EDF44(bwp);
            if (lbl_8056DA1C->unknown_0x308 > 0.0f)
            {
                lbl_8056DA1C->unknown_0x308 -= dt;
                if (lbl_8056DA1C->unknown_0x308 < 0.0f)
                    lbl_8056DA1C->unknown_0x308 = 0.0f;
            }
            else
            {
                lbl_8056DA1C->unknown_0x308 = 10.0f;
                if (marioKeyOffChk())
                    break;
                for (i = 0; i < 100; i++)
                {
                    entry = &bwp->entries[irand(bwp->max - 1)];
                    NPCEntry * npc = entry->npc;
                    if (npc->unitWork[1] || npc->unitWork[3])
                        continue;
                    if (fabsf(npc->position.x - mario->position.x) > 300.0f ||
                        fabsf(npc->position.y - mario->position.y) > 300.0f)
                        continue;
                    if (npc->unitWork[2] <= 0)
                        break;
                }
                if (i < 100)
                    entry->npc->unitWork[2] = 1;
            }
            break;
        case 6:
            bwp->state = 7;
            // fallthrough
        case 7:
        {
            if (!blocksFinished(bwp))
            {
                fn_801EDF44(bwp);
                break;
            }
            s32 parity = irand(1);
            bwp->state = 8;
            entry = bwp->entries;
            for (i = 0; i < bwp->max; entry++, i++)
            {
                NPCEntry * npc = entry->npc;
                if (i % 2 == parity)
                {
                    npc->unitWork[4] = i * 500;
                    npc->unitWork[2] = 3;
                }
                else
                {
                    npc->unitWork[4] = 0;
                    npc->unitWork[2] = 0;
                }
            }
        }
            // fallthrough
        case 8:
            fn_801EDF44(bwp);
            if (blocksFinished(bwp))
                bwp->state = 5;
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_801EE678

s32 fn_801EE6D8(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    EffEntry * effect = (EffEntry *) evtGetValue(script, script->pCurData[0]);
    if (isFirstCall)
    {
        // US0 looks up the target but uses the owner for the spawn position.
        evtNpcNameToPtr(script, "target");
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y -= 40.0f;
        memset(setup, 0, sizeof(*setup));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (u32) npc->axisMovementUnit;
        setup->unknown_0x54 = (u32) npc->flippedTo3d;
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        if (fn_801D0B64() <= 3)
            return EVT_RET_CONTINUE;
        child = npcEntryFromSetupEnemy(0, &pos, 103, setup);
        script->tempS[0] = (s32) child;
        if (!marioCheck3d())
            child->flippedTo3d = 0;
        else
            child->flippedTo3d = 1;
        npcFinishFlipInstant(child);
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
        MarioWork * mario = marioGetPtr();
        // US0 initializes the position before reading the marker coordinates.
        Vec3 target;
        target.x = mario->position.x;
        target.y = mario->position.y;
        target.z = mario->position.z;
        s32 state;
        fn_8009A07C(effect, &state, &target.x, &target.y, &target.z);
        fn_8009A050(effect, target.x, target.y, target.z);
        child->unitWork[6] = (s32) effect;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_801EE8D4(EvtEntry * script, bool isFirstCall)
{
    s32 mode = evtGetValue(script, script->pCurData[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 & elapsed = npc->unitWorkF[5];
    if (isFirstCall)
    {
        Vec3 pos = npc->position;
        Vec3 target = marioGetPtr()->position;
        if (mode == 0)
        {
            Vec3 dir;
            target.y += 20.0f;
            PSVECSubtract(&target, &pos, &dir);
            PSVECNormalize(&dir, &dir);
            npc->unitWorkF[4] = 150.0f;
            elapsed = 0.0f;
            npc->unitWorkF[1] = dir.x;
            npc->unitWorkF[2] = dir.y;
            npc->unitWorkF[3] = dir.z;
        }
        else
        {
            npc->unitWorkF[4] = 200.0f;
            elapsed = 0.0f;
            npc->unitWorkF[1] = -1.0f * npc->unitWorkF[1];
            npc->unitWorkF[2] = -1.0f * npc->unitWorkF[2];
            npc->unitWorkF[3] = -1.0f * npc->unitWorkF[3];
        }
        spsndSFXOn_3D("SFX_BS_DMNL_BEAM1", &npc->position);
    }
    if (npc->unknown_0x40c || npc->unknown_0x408 || npc->unknown_0x410)
        return EVT_RET_CONTINUE;
    elapsed += npc->deltaSeconds;
    npc->moveDelta.x += npc->unitWorkF[1] * (npc->unitWorkF[4] * npc->deltaSeconds);
    npc->moveDelta.y += npc->unitWorkF[2] * (npc->unitWorkF[4] * npc->deltaSeconds);
    npc->moveDelta.z += npc->unitWorkF[3] * (npc->unitWorkF[4] * npc->deltaSeconds);
    if (elapsed > 10.0f)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

}
