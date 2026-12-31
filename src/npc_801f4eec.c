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
#include <evt_cmd.h>

extern "C" {

extern NPCPartDef lbl_80432828[2];

void fn_801F4F38(NPCPart * part, Unk updateArg);

// Moves the part along with the current animation of the NPC
void fn_801F4F38(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    f32 t = animPoseGetLoopTimes(npc->m_Anim.m_nPoseId);
    part->positionDelta.x = lbl_80432828[1].positionDelta.x;
    part->positionDelta.y = lbl_80432828[1].positionDelta.y;
    part->positionDelta.z = lbl_80432828[1].positionDelta.z;
    switch (npc->m_Anim.currentAnim)
    {
        case 0:
            part->positionDelta.x += 5.0f;
            part->positionDelta.y += 2.0f * sinf(2.0f * PI * (t / 0.33846155f - 0.2f)) + 1.2f;
            break;
        case 1:
        case 2:
            part->positionDelta.x += 4.0f;
            part->positionDelta.y += 4.0f;
            break;
        case 26:
        {
            f32 frame = 15.0f * t;
            if (frame < 6.5f)
            {
                part->positionDelta.x -= 36.0f * sinf(PI / 2.0f * (frame / 6.0f)) + 2.0f;
                part->positionDelta.y += 9.0f * cosf(PI / 2.0f * (frame / 6.0f)) - 3.0f;
            }
            else if (frame < 11.5f)
            {
                part->positionDelta.x -= 44.0f * cosf(PI * ((frame - 7.0f) / 6.0f)) - 8.0f;
                part->positionDelta.y +=
                    14.0f * sinf(3.0f * PI / 2.0f * ((frame - 7.0f) / 5.0f)) + 2.0f;
            }
            else
            {
                part->positionDelta.x += 35.0f;
                part->positionDelta.y -= lbl_80432828[1].positionDelta.y;
            }
            break;
        }
        case 27:
        {
            f32 frame = 14.0f * t;
            if (frame < 3.5f)
            {
                part->positionDelta.x += 35.0f;
                part->positionDelta.y -= lbl_80432828[1].positionDelta.y;
            }
            else if (frame < 8.5f)
            {
                part->positionDelta.x +=
                    30.0f * cosf(PI / 2.0f * ((frame - 4.0f) / 4.0f)) + 5.0f;
                part->positionDelta.y +=
                    33.0f * sinf(PI / 2.0f * ((frame - 4.0f) / 4.0f)) - 25.0f;
            }
            else
            {
                part->positionDelta.x += 4.0f;
                part->positionDelta.y += 4.0f;
            }
            break;
        }
    }
    fn_801C14D8(part, updateArg);
}

BOOL fn_801B165C(NPCEntry * npc);
BOOL fn_801F5228(NPCEntry * npc);
s32 fn_801F52E4(EvtEntry * script, bool isFirstCall);

// fn_801B165C, but false for some states of the player while unitWork[1] is 0
BOOL fn_801F5228(NPCEntry * npc)
{
    if (npc->unitWork[1] == 0)
    {
        MarioWork * mario = marioGetPtr();
        if (mario->unknown_0x154 == 0.0f)
            return false;
        if (mario->motionId == MOT_WALK && mario->character != PLAYER_BOWSER)
            return false;
        if (mario->motionId == MOT_SLIT)
            return false;
        if (mario->motionId == MOT_GLIDE)
            return false;
        if (mario->miscFlags & 0x800000)
            return false;
        if (mario->miscFlags & 0x4000)
            return false;
    }
    return fn_801B165C(npc);
}

// Returns the distance to the player, or 8192 if they are behind the NPC or in the other dimension
s32 fn_801F52E4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    s32 is3d = npc->flippedTo3d;
    f32 distance;
    if (is3d != marioCheck3d())
    {
        distance = 8192.0f;
    }
    else if (!is3d)
    {
        f32 diff = npc->position.x - mario->position.x;
        distance = diff * npc->axisMovementUnit < 0.0f ? fabsf(diff) : 8192.0f;
    }
    else
    {
        f32 angle = angleABf(npc->position.x, npc->position.z, mario->position.x,
                             mario->position.z);
        if ((npc->axisMovementUnit < 0 && angle >= 180.0f) ||
            (npc->axisMovementUnit > 0 && angle < 180.0f))
            distance = distABf(npc->position.x, npc->position.z, mario->position.x,
                               mario->position.z);
        else
            distance = 8192.0f;
    }
    evtSetFloat(script, args[0], distance);
    return EVT_RET_CONTINUE;
}

typedef struct
{
/* 0x0 */ s32 group;
/* 0x4 */ NPCEntry * npc;
} NpcPatternParam;
SIZE_ASSERT(NpcPatternParam, 0x8)

s32 fn_801F5438(EvtEntry * script, bool isFirstCall);
void fn_801F546C(NPCEntry * npc);
s32 fn_801F54B0(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_801F55F4(EvtEntry * script, bool isFirstCall);

s32 fn_801F5438(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], npc->unknown_0x2f4);
    return EVT_RET_CONTINUE;
}

// Stops the sound in unitWork[10]
void fn_801F546C(NPCEntry * npc)
{
    if (npc->unitWork[10] != -1)
    {
        spsndSFXOff(npc->unitWork[10]);
        npc->unitWork[10] = -1;
    }
}

// Colors the pattern of the NPC red, blue or yellow, depending on unitWork[1]
s32 fn_801F54B0(void * param, s32 animGroupIdx, Mtx34 model)
{
    (void) model;
    NpcPatternParam * pattern = (NpcPatternParam *) param;
    AnimPose * pose = animGetPtr()->currentPose;
    s32 type = pattern->npc->unitWork[1];
    if (animGroupIdx == pattern->group)
    {
        switch (type)
        {
            case 0:
                pose->flag_f4 |= 0x1000;
                pose->materialEvtColor2 = (GXColor) {0xff, 0x20, 0x2a, 0xff};
                break;
            case 1:
                pose->flag_f4 |= 0x1000;
                pose->materialEvtColor2 = (GXColor) {0x33, 0x8c, 0xff, 0xff};
                break;
            case 2:
                pose->flag_f4 |= 0x1000;
                pose->materialEvtColor2 = (GXColor) {0xff, 0xe9, 0x20, 0xff};
                break;
        }
    }
    else
    {
        pose->flag_f4 &= ~0x1000;
    }
    return 0;
}

s32 fn_801F55F4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcPatternParam * param = (NpcPatternParam *) __memAlloc(HEAP_MAP, sizeof(NpcPatternParam));
    param->group = animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, "moyou");
    param->npc = npc;
    animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_801F54B0, param);
    return EVT_RET_CONTINUE;
}

s32 fn_801F5664(EvtEntry * script, bool isFirstCall);

s32 fn_801F5664(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->lastAttackedDamageType = 0;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801F4EEC

}
