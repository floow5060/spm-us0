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

extern const char * lbl_8046B488[7];

BOOL fn_801B11C4(NPCEntry * npc);
BOOL fn_801B1728(NPCEntry * npc);
s32 fn_80212EC4(EvtEntry * script, bool isFirstCall);
s32 fn_80212F38(NPCEntry * npc);
s32 fn_80212F98(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_80213018(EvtEntry * script, bool isFirstCall);
BOOL fn_8021311C(NPCEntry * npc);
BOOL fn_80213134(NPCEntry * npc);
s32 fn_80213278(EvtEntry * script, bool isFirstCall);
// Returns whether the controls of the player are off
s32 fn_80212EC4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    if (marioKeyOffChk() || marioCtrlOffChk())
        evtSetValue(script, args[0], 1);
    else
        evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

s32 fn_80212F38(NPCEntry * npc)
{
    if (npc->unitWork[0] == 2)
        return 0;
    if (npc->m_Anim.currentAnim == 29)
        return 0;
    if (npc->moveMode == NPC_MOVE_WALK)
        return 0;
    if (npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE && npc->unitWork[4] != 0)
        return 1;
    return 0;
}

// Skips drawing the seven groups in the table
s32 fn_80212F98(void * param, s32 animGroupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    for (u32 i = 0; i < sizeof(lbl_8046B488) / sizeof(lbl_8046B488[0]); i++)
    {
        if (animGroupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_8046B488[i]))
            return 1;
    }
    return 0;
}

s32 fn_80213018(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = evtNpcNameToPtr(script, "me");
    animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_80212F98, npc);
    return EVT_RET_CONTINUE;
}

BOOL fn_8021311C(NPCEntry * npc)
{
    if (npc->unknown_0x40c != NULL)
        return fn_801B11C4(npc);
    return false;
}

BOOL fn_80213134(NPCEntry * npc)
{
    if (npc->unknown_0x40c != NULL)
        return fn_801B1728(npc);
    return false;
}

s32 fn_80213278(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    switch (npc->unitWork[5])
    {
        case 8:
        case 9:
        case 10:
            npc->unitWork[5] = 0;
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80213058(EvtEntry * script, bool isFirstCall);

s32 fn_80213058(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    NPCDisplayCallback * callback = (NPCDisplayCallback *) evtGetValue(script, args[2]);
    NPCAnim * anim = NULL;
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    if (partId != 0)
    {
        NPCPart * part = npcGetPartById(npc, partId);
        if (part != NULL)
            anim = &part->m_Anim;
    }
    else
    {
        anim = &npc->m_Anim;
    }
    if (anim != NULL)
        anim->displayCallback = callback;
    return EVT_RET_CONTINUE;
}

extern f32 lbl_8046B700[10]; // angles for the frames of animation 29
void fn_8021314C(NPCEntry * npc, NPCPart * drawnPart, NPCAnim * anim, s32 axisMovementUnit);

void fn_8021314C(NPCEntry * npc, NPCPart * drawnPart, NPCAnim * anim, s32 axisMovementUnit)
{
    (void) drawnPart;
    (void) axisMovementUnit;
    NPCPart * part = npcGetPartById(npc, 2);
    if (anim->currentAnim != 29)
    {
        part->flag2c |= 1;
    }
    else
    {
        AnimPose * pose = animPoseGetAnimPosePtr(anim->m_nPoseId);
        u64 elapsed = (u64) animTimeGetTime(pose->releaseType) - pose->startTime;
        s32 frame = (s32) ((f32) elapsed * 0.001f * 60.0f);
        frame++;
        if (frame < 0)
            frame = 0;
        if (frame > 9)
            frame = 9;
        f32 sine, cosine;
        sincosf(lbl_8046B700[frame], &sine, &cosine);
        part->positionDelta.x = 2.0f;
        part->positionDelta.y = 23.0f;
        part->positionDelta.z = 0.0f;
        part->positionDelta.x += 29.0f * sine;
        part->positionDelta.y += -29.0f * cosine;
        part->flag2c &= ~1;
    }
}

// NOT_DECOMPILED fn_80213260
// NOT_DECOMPILED fn_802132A4

// NOT_DECOMPILED fn_80213DD0

s32 fn_80213B30(NPCEntry * npc, f32 angle, f32 distance);

s32 fn_80213B30(NPCEntry * npc, f32 angle, f32 distance)
{
    MarioWork * mario = marioGetPtr();
    npc->unitWorkF[7] -= npc->deltaSeconds;
    if (npc->unitWorkF[7] <= 0.0f || npc->unknown_0x408 != NULL)
        return irand(2) + 1;
    npc->unitWorkF[6] -= npc->deltaSeconds;
    if (npc->unitWorkF[6] > 0.0f)
        return 0;
    if (mario->hitObjRide != NULL && mario->position.y <= 100.0f + npc->position.y &&
        (fabsf(compAngle(mario->directionWorld, reviseAngle(180.0f + angle))) < 60.0f ||
         mario->xzSpeed < 10.0f) &&
        fabsf(compAngle(npc->unitWorkF[4], reviseAngle(angle))) < 60.0f)
    {
        if (distance <= 100.0f)
            return irand(1) + 2;
        else if (distance <= 200.0f)
            return 3;
    }
    return 0;
}

static inline void moveHorizontal(NPCEntry * npc)
{
    npc->moveDelta.x += npc->deltaSeconds *
        (npc->unitWorkF[3] * (f32) sin(DEG_TO_RAD(npc->unitWorkF[4])));
    npc->moveDelta.z += npc->deltaSeconds *
        (npc->unitWorkF[3] * -(f32) cos(DEG_TO_RAD(npc->unitWorkF[4])));
}

s32 fn_80213CA8(EvtEntry * script, bool isFirstCall);

s32 fn_80213CA8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->deltaSeconds <= 0.0f)
        return EVT_RET_CONTINUE;
    switch (npc->unitWork[5])
    {
        case 0:
        case 1:
            moveHorizontal(npc);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            moveHorizontal(npc);
            break;
    }
    return EVT_RET_CONTINUE;
}

}
