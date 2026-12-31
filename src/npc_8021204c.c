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
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {

s32 fn_8012AA1C();
s32 fn_80175E3C();
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB9C4(NPCEntry * npc);
void fn_8021204C(NPCEntry * npc);
s32 fn_802120F4(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);
s32 fn_802123F8(EvtEntry * script, bool isFirstCall);
void fn_802129E0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80212A2C(NPCEntry * npc);
void fn_80212A30(NPCEntry * npc);
s32 fn_80212A58(EvtEntry * script, bool isFirstCall);

void fn_8021204C(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    if ((u32) part->work[2] != 0xffffffff)
    {
        func_8023b38c((u32) part->work[2], 500);
        part->work[2] = -1;
    }
    if ((u32) part->work[1] != 0xffffffff)
    {
        func_8023b38c((u32) part->work[1], 500);
        part->work[1] = -1;
    }
    if (npc->unitWork[8] == 0 && (u32) npc->unitWork[9] != 0xffffffff)
    {
        spsndSFXOff(npc->unitWork[9]);
        npc->unitWork[9] = -1;
    }
}

s32 fn_802120F4(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) originalDamageType;
    (void) damageType;
    (void) power;
    (void) flags;
    if (part->id >= 27)
        return 3;
    return part->id != 1 ? 1 : 4;
}

s32 fn_802123F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    animPoseWorldPositionEvalOn(npc->m_Anim.m_nPoseId);
    return EVT_RET_CONTINUE;
}

void fn_802129E0(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    if (part->id != 1)
    {
        npc->unknown_0x688 = fn_80212A30;
        npc->hitTimer680 = 0.35f;
    }
    else
    {
        npc->flag8 &= ~0x8000004;
        npc->unknown_0x688 = fn_80212A2C;
        fn_801CB814(npc, part, pos);
    }
}

void fn_80212A2C(NPCEntry * npc)
{
    fn_801CB9C4(npc);
}

void fn_80212A30(NPCEntry * npc)
{
    npc->hitTimer680 -= npc->deltaSeconds;
    if (npc->hitTimer680 <= 0.0f)
        npc->hitTimer680 = 0.0f;
}

s32 fn_80212A58(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, result, 1);
    if (fn_80175E3C())
    {
        evtSetValue(script, result, 0);
        return EVT_RET_CONTINUE;
    }
    if (!(npc->flagC & 0x2000) && fn_8012AA1C())
    {
        evtSetValue(script, result, 0);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_CONTINUE;
}

#define LEG_MAX 5

// Animation groups selected by the five NPC parts.
typedef struct
{
/* 0x00 */ u16 flags; // one bit for each of the parts 2 to 6
/* 0x02 */ u8 unknown_0x2[0x4 - 0x2];
/* 0x04 */ s32 legs[LEG_MAX];
/* 0x18 */ s32 hair; // shares its bit with the last leg
/* 0x1C */ s32 cubeFace;
} NpcManeraSpiderWork;
SIZE_ASSERT(NpcManeraSpiderWork, 0x20)

s32 fn_8021211C(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_80212218(EvtEntry * script, bool isFirstCall);
s32 fn_80212DB4(EvtEntry * script, bool isFirstCall);

// Hair and the last leg share one visibility bit.
s32 fn_8021211C(void * param, s32 animGroupIdx, Mtx34 model)
{
    (void) model;
    NpcManeraSpiderWork * work = (NpcManeraSpiderWork *) param;
    animGetPtr(); // the original doesn't use the result
    if (work->legs[0] == animGroupIdx && (work->flags & 1))
        return 1;
    if (work->legs[1] == animGroupIdx && (work->flags & 2))
        return 1;
    if (work->legs[2] == animGroupIdx && (work->flags & 4))
        return 1;
    if (work->legs[3] == animGroupIdx && (work->flags & 8))
        return 1;
    if (work->legs[4] == animGroupIdx && (work->flags & 0x10))
        return 1;
    if (work->hair == animGroupIdx && (work->flags & 0x10))
        return 1;
    return 0;
}

// Track the leg parts and the cube while the event runs.
s32 fn_80212218(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = evtNpcNameToPtr(script, "me");
    NpcManeraSpiderWork * work;
    if (isFirstCall)
    {
        work = (NpcManeraSpiderWork *) __memAlloc(HEAP_MAP, sizeof(NpcManeraSpiderWork));
        script->tempS[0] = (s32) work;
        memset(work, 0, sizeof(NpcManeraSpiderWork));
        work->legs[0] = animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "kumoashi5");
        work->legs[1] = animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "kumoashi3");
        work->legs[2] = animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "kumoashi1");
        work->legs[3] = animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "kumoashi6");
        work->legs[4] = animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "kumoashi2");
        work->hair = animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "hair_L_parts");
        animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_8021211C, work);
        animPoseWorldPositionEvalOn(npc->m_Anim.m_nPoseId);
        work->cubeFace = animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "cube_face");
    }
    work = (NpcManeraSpiderWork *) script->tempS[0];
    for (s32 i = 0; i < LEG_MAX; i++)
    {
        NPCPart * part = npcGetPartById(npc, i + 2);
        if (part != NULL)
        {
            if (part->m_Anim.flags & 0x80)
                work->flags &= ~(1 << i);
            else
                work->flags |= 1 << i;
        }
    }
    AnimPose * pose = animPoseGetAnimPosePtr(npc->m_Anim.m_nPoseId);
    Vec3 * positions = (Vec3 *) pose->worldPositions->data;
    NPCPart * part = npcGetPartById(npc, 1);
    if (part != NULL)
    {
        PSVECSubtract(&positions[work->cubeFace], &npc->position, &part->positionDelta);
        part->positionDelta.x *= part->owner->axisMovementUnit;
        part->positionDelta.z *= 0.25f;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Keeps part 1 at the cube. Never ends by itself.
s32 fn_80212DB4(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = evtNpcNameToPtr(script, "me");
    if (isFirstCall)
    {
        animPoseWorldPositionEvalOn(npc->m_Anim.m_nPoseId);
        script->tempS[0] = animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "cube_face");
    }
    if (npc->m_Anim.m_nPoseId != -1)
    {
        AnimPose * pose = animPoseGetAnimPosePtr(npc->m_Anim.m_nPoseId);
        if (pose != NULL)
        {
            Vec3 * positions = (Vec3 *) pose->worldPositions->data;
            NPCPart * part = npcGetPartById(npc, 1);
            if (part != NULL)
            {
                PSVECSubtract(&positions[script->tempS[0]], &npc->position, &part->positionDelta);
                part->positionDelta.x *= part->owner->axisMovementUnit;
                part->positionDelta.z *= 0.5f;
            }
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

extern const char * lbl_80465EE8[10]; // names of the first and last group of each leg
s32 fn_80212444(EvtEntry * script, bool isFirstCall);

s32 fn_80212444(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 id = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 poseId = npc->m_Anim.m_nPoseId;
    AnimPose * pose = animPoseGetAnimPosePtr(poseId);
    Vec3 * positions = (Vec3 *) pose->worldPositions->data;
    s32 first = animPoseGetGroupIdx(poseId, lbl_80465EE8[id * 2]);
    s32 second = animPoseGetGroupIdx(poseId, lbl_80465EE8[id * 2 + 1]);
    Vec3 delta;
    PSVECSubtract(&positions[first], &positions[second], &delta);
    f32 rotX = angleABf(0.0f, 0.0f, delta.y, delta.z) - 90.0f;
    f32 rotY = 0.0f;
    f32 rotZ = 180.0f + angleABf(0.0f, 0.0f, delta.x, delta.y);
    if (id == 1 || id == 2)
        rotY = 180.0f;
    evtSetFloat(script, args[2], positions[second].x);
    evtSetFloat(script, args[3], positions[second].y);
    evtSetFloat(script, args[4], positions[second].z);
    evtSetFloat(script, args[5], rotX);
    evtSetFloat(script, args[6], rotY);
    evtSetFloat(script, args[7], rotZ);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_802125E8
// Flight of a part of Mimi
typedef struct
{
/* 0x00 */ f32 gravity;
/* 0x04 */ f32 speedY;
/* 0x08 */ f32 speed; // along the ground
/* 0x0C */ f32 angle; // in degrees
/* 0x10 */ s32 frames; // until the landing
} NpcManeraPartFlight;
SIZE_ASSERT(NpcManeraPartFlight, 0x14)

s32 fn_802126D4(EvtEntry * script, bool isFirstCall);

// Throws a part in an arc to a point on the ground, and turns it in the direction of the flight
s32 fn_802126D4(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCPart * part = npcGetPartById(npc, partId);
    Vec3 previous = part->position;
    f32 hitX, hitY, hitZ;
    f32 distance = 1000.0f;
    f32 normalX, normalY, normalZ;
    if (hitCheckFilter(x, 1.0f + y, z, 0.0f, -1.0f, 0.0f, NULL, &hitX, &hitY, &hitZ, &distance,
                       &normalX, &normalY, &normalZ))
        y = hitY;
    NpcManeraPartFlight * work;
    if (isFirstCall)
    {
        work = (NpcManeraPartFlight *) __memAlloc(HEAP_MAP, sizeof(NpcManeraPartFlight));
        memset(work, 0, sizeof(NpcManeraPartFlight));
        f32 length = distABf(part->position.x, part->position.z, x, z);
        work->angle = angleABf(part->position.x, part->position.z, x, z);
        f32 height = y - part->position.y;
        work->speed = 3.0f;
        work->frames = (s32) (length / 3.0f);
        if (work->frames < 40)
        {
            work->frames = 40;
            work->speed = length / 40.0f;
        }
        work->gravity = 1.0f / 3.0f;
        work->speedY = height / work->frames + work->gravity * work->frames / 2.0f;
        script->tempS[0] = (s32) work;
    }
    work = (NpcManeraPartFlight *) script->tempS[0];
    part->position.x += work->speed * sinf(DEG_TO_RAD(work->angle));
    part->position.z += work->speed * -cosf(DEG_TO_RAD(work->angle));
    part->position.y += work->speedY;
    work->speedY -= work->gravity;
    part->m_Anim.rotation.z = reviseAngle(angleABf(part->position.x, part->position.y,
                                                   previous.x, previous.y));
    if (--work->frames < 0)
    {
        part->position = (Vec3) {x, y, z};
        __memFree(HEAP_MAP, work);
        return EVT_RET_CONTINUE_WEAK;
    }
    return EVT_RET_BLOCK_WEAK;
}

#define EXTRA_PART_MAX 192

// Extra parts of Mimi, in unitWork[5]
typedef struct
{
/* 0x000 */ NPCPart * parts[EXTRA_PART_MAX];
/* 0x300 */ s32 num;
} NpcWork212CF8;
SIZE_ASSERT(NpcWork212CF8, 0x304)

extern NPCPartDef lbl_80467CC0;

s32 fn_80212B00(EvtEntry * script, bool isFirstCall);

// Creates 192 extra parts in rows of four, at y = -50
s32 fn_80212B00(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 i;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork212CF8 * work = (NpcWork212CF8 *) npc->unitWork[5];
    if (work != NULL)
    {
        for (i = 0; i < work->num; i++)
            fn_801C1330(work->parts[i]->owner, work->parts[i]->id);
        __memFree(HEAP_MAP, work);
        npc->unitWork[5] = 0;
    }
    work = (NpcWork212CF8 *) __memAlloc(HEAP_MAP, sizeof(NpcWork212CF8));
    memset(work, 0, sizeof(NpcWork212CF8));
    work->num = EXTRA_PART_MAX;
    for (i = 0; i < work->num; i++)
    {
        lbl_80467CC0.id = (u16) (i + 27);
        lbl_80467CC0.position.x = npc->position.x - 12.0f * (i / 4);
        lbl_80467CC0.position.y = -50.0f;
        lbl_80467CC0.position.z = npc->position.z + 20.0f * (i % 4) - 40.0f;
        work->parts[i] = npcAddPart(npc, &lbl_80467CC0);
        switch (npc->tribeId)
        {
            case NPC_MIMI_STG8:
                work->parts[i]->attackPower = 4;
                break;
            default:
                work->parts[i]->attackPower = 1;
                break;
        }
        work->parts[i]->m_Anim.flags |= 0xC0;
    }
    npc->unitWork[5] = (s32) work;
    return EVT_RET_CONTINUE;
}

s32 fn_80212CF8(EvtEntry * script, bool isFirstCall);

s32 fn_80212CF8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if ((u32) npc->unitWork[9] != 0xffffffff)
    {
        func_8023b38c((u32) npc->unitWork[9], 500);
        npc->unitWork[9] = 1;
    }
    npc->unitWork[8] = 0;
    NpcWork212CF8 * work = (NpcWork212CF8 *) npc->unitWork[5];
    if (work != NULL)
    {
        for (s32 i = 0; i < work->num; i++)
            fn_801C1330(work->parts[i]->owner, work->parts[i]->id);
        __memFree(HEAP_MAP, work);
        npc->unitWork[5] = 0;
    }
    return EVT_RET_CONTINUE;
}

}
