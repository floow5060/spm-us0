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

s32 fn_80213260(EvtEntry * script, bool isFirstCall);
s32 fn_802132A4(EvtEntry * script, bool isFirstCall);
s32 fn_80213B30(NPCEntry * npc, f32 angle, f32 distance);
void fn_80213DD0(NPCEntry * npc);
BOOL fn_80213FBC(NPCEntry * npc);
void fn_800CD750(s32 type, f32 x, f32 y, f32 z, f32 arg4, f32 arg5, f32 arg6, s32 arg7);

s32 fn_80213260(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWorkF[3] = 0.0f;
    npc->unitWorkF[4] = 0.0f;
    return EVT_RET_CONTINUE;
}

static inline void resetJump(NPCEntry * npc)
{
    npc->unknown_0x3bc = 0.0f;
    npc->unknown_0x498 = 1.0f;
    npc->gravity = 1.0f;
    npc->unitWork[5] = 0;
}

static inline void startJump(NPCEntry * npc)
{
    npc->moveResult = 0;
    npc->elapsedTicks = 0;
    npc->unknown_0x418 = 0;
    npc->moveDuration = 0.0f;
}

static inline void accelerate(NPCEntry * npc)
{
    npc->unitWorkF[4] = npc->unitWorkF[2];
    npc->unitWorkF[3] += (130.0 / 0.45) * npc->deltaSeconds;
    if (npc->unitWorkF[3] > 130.0f)
        npc->unitWorkF[3] = 130.0f;
}

static inline void reverseAtZero(NPCEntry * npc)
{
    if (npc->unitWorkF[3] <= 0.0f)
    {
        npc->unitWorkF[3] = -1.0f * npc->unitWorkF[3];
        npc->unitWorkF[4] = npc->unitWorkF[2];
    }
}

s32 fn_802132A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (npc->deltaSeconds <= 0.0f)
        return EVT_RET_CONTINUE;

    npc->unitWork[1] = npc->unitWork[0];
    npc->unitWork[0] = 0;
    s32 & state = npc->unitWork[5];
    if ((state == 5 || state == 3 || state == 7) && !(npc->flag46C & 1))
    {
        resetJump(npc);
        npc->flag46C |= 0x100;
    }

    Vec3 to, from;
    switch (state)
    {
        case 0:
            fn_801C9044(npc, &npc->m_Anim);
            npc->unitWorkF[7] = 0.001f * (irand(3000) + 200);
            npc->unitWorkF[6] = 0.001f * irand(500);
            state = 1;
            npc->unitWorkF[9] = 0.0f;
            npc->flag8 &= ~0x20000000;
            // fall through
        case 1:
        {
            f32 previous = npc->unitWorkF[9];
            npc->unitWorkF[9] += npc->deltaSeconds;
            if (previous < 1.0f / 6.0f && npc->unitWorkF[9] >= 1.0f / 6.0f)
                spsndSFXOn_3D("SFX_P_MARIO_MOVE1L", &npc->position);
            if (npc->unitWorkF[9] >= 1.0f / 3.0f)
            {
                npc->unitWorkF[9] -= 1.0f / 3.0f;
                spsndSFXOn_3D("SFX_P_MARIO_MOVE1R", &npc->position);
            }

            from = npc->position;
            to = mario->position;
            f32 angle, distance;
            if (!marioCheck3d())
            {
                angle = angleABf(from.x, 0.0f, to.x, 0.0f);
                distance = fabsf(from.x - to.x);
            }
            else
            {
                angle = angleABf(from.x, from.z, to.x, to.z);
                // US0 measures the distance in XY even though the angle is in XZ.
                distance = distABf(from.x, from.y, to.x, to.y);
            }
            npc->unitWorkF[2] = angle;
            if (fabsf(compAngle(npc->unitWorkF[2], npc->unitWorkF[4])) <= 50.0f)
                accelerate(npc);
            else
            {
                npc->unitWorkF[3] -= 650.0f * npc->deltaSeconds;
                reverseAtZero(npc);
            }

            s32 jump = fn_80213B30(npc, angle, distance);
            if (jump > 0)
            {
                startJump(npc);
                switch (jump)
                {
                    case 1:
                        npc->unknown_0x3bc = 425.0f;
                        break;
                    case 2:
                        npc->unknown_0x3bc = 525.0f;
                        break;
                    default:
                        npc->unknown_0x3bc = 675.0f;
                        break;
                }
                npc->unknown_0x498 = 0.6f;
                state = 4;
                npc->flag46C |= 0x100;
            }

            if (state == 1)
            {
                BOOL attack = false;
                if (!(npc->flippedTo3d == 0 && marioCheck3d()) &&
                    !(npc->flippedTo3d == 1 && !marioCheck3d()) && fn_801C8680(npc))
                {
                    if (fn_80213FBC(npc))
                        attack = true;
                    if (npc->timerDuration[2] > 0.0f && npc->timerElapsed[2] >= npc->timerDuration[2])
                        attack = true;
                }
                if (attack && npc->timerElapsed[1] >= npc->timerDuration[1])
                {
                    if (npc->timerDuration[2] > 0.0f)
                    {
                        if (npc->timerElapsed[2] >= npc->timerDuration[2])
                        {
                            state = 8;
                            npc->timerDuration[1] = 0.001f * (irand(1000) + 100);
                            npc->timerElapsed[1] = 0.0f;
                            npc->timerDuration[2] = 0.0f;
                            npc->timerElapsed[2] = 0.0f;
                        }
                    }
                    else
                    {
                        npc->timerDuration[2] = 0.016f * irand(3) + 0.001f;
                        npc->timerElapsed[2] = 0.0f;
                    }
                }
            }
            break;
        }

        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        {
            from = npc->position;
            to = mario->position;
            f32 angle;
            if (marioCheck3d())
                angle = angleABf(from.x, from.z, to.x, to.z);
            else
                angle = angleABf(from.x, 0.0f, to.x, 0.0f);
            if (state == 2 || state == 3)
            {
                npc->unitWorkF[2] = angle;
                npc->unitWorkF[4] = reviseAngle(180.0f + angle);
                if (state == 2)
                    npc->unitWorkF[3] = 250.0f;
            }
            else
                npc->unitWorkF[2] = angle;
            if (fabsf(compAngle(npc->unitWorkF[2], npc->unitWorkF[4])) <= 50.0f)
                accelerate(npc);
            else
            {
                if (state == 3)
                {
                    if (npc->unitWorkF[3] > 130.0f)
                        npc->unitWorkF[3] -= 1000.0f * npc->deltaSeconds;
                    else
                        npc->unitWorkF[3] -= 260.0f * npc->deltaSeconds;
                }
                else
                    npc->unitWorkF[3] -= 650.0f * npc->deltaSeconds;
                reverseAtZero(npc);
            }

            if (state == 4)
            {
                fn_801C8FB0(npc, &npc->m_Anim);
                npcSetAnim(npc, 25, false);
                state = 5;
                spsndSFXOn_3D("SFX_P_MARIO_JUMP1", &npc->position);
                npc->flag8 |= 0x20000000;
            }
            else if (state == 6)
            {
                fn_801C8FB0(npc, &npc->m_Anim);
                npcSetAnim(npc, 26, false);
                state = 7;
            }
            else if (state == 2)
            {
                fn_801C8FB0(npc, &npc->m_Anim);
                npcSetAnim(npc, 25, false);
                state = 3;
                spsndSFXOn_3D("SFX_P_MARIO_JUMP1", &npc->position);
            }
            else if (!(npc->flag46C & 1))
            {
                resetJump(npc);
                spsndSFXOn_3D("SFX_P_MARIO_LAND1", &npc->position);
            }
            break;
        }

        case 8:
            fn_801C8FB0(npc, &npc->m_Anim);
            npcSetAnim(npc, 29, false);
            state = 9;
            npc->flag8 |= 0x20000000;
            npc->unitWorkF[3] = 0.0f;
            npc->timerDuration[0] = 8.0f / 60.0f;
            npc->timerElapsed[0] = 0.0f;
            spsndSFXOn_3D("SFX_F_HAMMER_SWING1", &npc->position);
            // fall through
        case 9:
            if (npc->timerElapsed[0] >= npc->timerDuration[0])
            {
                state = 10;
                npc->timerDuration[0] = 0.5f;
                npc->timerElapsed[0] = 0.0f;
                spsndSFXOn_3D("SFX_F_HAMMER_HIT1", &npc->position);
            }
            // fall through
        case 10:
            if (npc->timerElapsed[0] >= npc->timerDuration[0])
            {
                fn_801C9044(npc, &npc->m_Anim);
                npcSetAnim(npc, 0, false);
                resetJump(npc);
                npc->timerElapsed[1] = 0.0f;
            }
            break;
    }
    return EVT_RET_CONTINUE;
}

void fn_80213DD0(NPCEntry * npc)
{
    if (npc->unitWork[5] == 5 || npc->unitWork[5] == 3 || npc->unitWork[5] == 7)
    {
        startJump(npc);
        npc->unknown_0x3bc = 450.0f;
        npc->unknown_0x498 = 1.0f;
        npc->unitWork[5] = 2;
        npc->flag46C |= 0x100;
        fn_800CD750(2, npc->position.x, npc->position.y, npc->position.z, 0.0f, -1.0f, 0.0f, 5);
        spsndSFXOn_3D("SFX_E_SMASH_KOURA1", &npc->position);
    }
}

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
