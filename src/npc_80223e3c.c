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
#include <spm/npc_802235e4.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {


s32 fn_801E2D1C(Vec3 * a, Vec3 * b, f32 * out1, f32 * out2);
s32 fn_80223E3C(EvtEntry * script, bool isFirstCall);

static inline void moveAlongHeading(NPCEntry * npc, f32 * angleA, f32 * angleB)
{
    if (!npc->flippedTo3d)
    {
        npc->moveDelta.x = npc->deltaSeconds *
            (npc->moveSpeed * (f32) sin(DEG_TO_RAD(*angleA)));
        npc->moveDelta.y = npc->deltaSeconds *
            (npc->moveSpeed * -(f32) cos(DEG_TO_RAD(*angleA)));
        npc->moveDelta.z = 0.0f;
    }
    else
    {
        npc->moveDelta.x = npc->deltaSeconds *
            (npc->moveSpeed * ((f32) sin(DEG_TO_RAD(*angleA)) *
                               (f32) sin(DEG_TO_RAD(*angleB))));
        f32 cosB = (f32) cos(DEG_TO_RAD(*angleB));
        f32 sinA = (f32) sin(DEG_TO_RAD(*angleA));
        npc->moveDelta.y = npc->deltaSeconds * (npc->moveSpeed * (sinA * -cosB));
        npc->moveDelta.z = npc->deltaSeconds *
            (npc->moveSpeed * (f32) cos(DEG_TO_RAD(*angleA)));
    }
}

// Move, pause and choose a new heading. Beyond 50 units, turn toward the origin.
s32 fn_80223E3C(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    f32 * angleA = &work->angleA;
    f32 * angleB = &work->angleB;
    if (isFirstCall)
    {
        npc->moveSpeed = npc->unitWorkF[6];
        work->origin.x = npc->position.x;
        work->origin.y = npc->position.y;
        work->origin.z = npc->position.z;
        npc->timerDuration[0] = 0.0f;
        npc->timerElapsed[0] = 0.0f;
        script->tempS[0] = 0;
    }
    switch (script->tempS[0])
    {
        case 0:
            if (npc->timerElapsed[0] >= npc->timerDuration[0])
                script->tempS[0] = 10;
            moveAlongHeading(npc, angleA, angleB);
            break;
        case 10:
            npc->timerDuration[0] = 1.0f + frand(0.5f);
            npc->timerElapsed[0] = 0.0f;
            script->tempS[0] = 11;
            // fall through
        case 11:
            if (npc->timerElapsed[0] >= npc->timerDuration[0])
                script->tempS[0] = 20;
            break;
        case 20:
            if (50.0f < PSVECDistance(&npc->position, &work->origin))
            {
                if (!npc->flippedTo3d)
                    *angleA = angleABf(npc->position.x, npc->position.y, work->origin.x,
                                       work->origin.y);
                else
                    fn_801E2D1C(&npc->position, &work->origin, angleA, angleB);
            }
            else
            {
                *angleA = irand(359);
                *angleB = irand(359);
            }
            npc->timerDuration[0] = 1.5f + frand(2.0f);
            npc->timerElapsed[0] = 0.0f;
            script->tempS[0] = 0;
            break;
    }
    npc->unitWorkF[6] = npc->moveSpeed;
    return EVT_RET_BLOCK_WEAK;
}


static inline void startChildAttack(NPCEntry * npc, s32 slot)
{
    NPCEntry * child = getChild(npc, slot);
    if (child != NULL)
        child->unitWork[1] = 10;
}

static inline void finishWindup(NPCEntry * npc, NpcWork2235E4 * work)
{
    if (!work->allSlotsMarked)
        npc->unitWork[2] = 100;
    else
        npc->unitWork[2] = 101;
}

static inline void endAttack(NPCEntry * npc, NpcWork2235E4 * work)
{
    npcSetAnim(npc, 0, true);
    if (!work->allSlotsMarked)
        npc->unitWork[2] = 102;
    else
        npc->unitWork[2] = 300;
}

s32 fn_80224150(EvtEntry * script, bool isFirstCall);

s32 fn_80224150(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    MarioWork * mario = marioGetPtr();
    f32 * angleA = &work->angleA;
    f32 * angleB = &work->angleB;
    if (isFirstCall)
        npc->moveSpeed = npc->unitWorkF[6];

    s32 & state = npc->unitWork[2];
    switch (state)
    {
        case 0:
            npc->timerDuration[0] = 0.0f;
            npc->timerElapsed[0] = 0.0f;
            state = 10;
            break;
        case 5:
            npc->timerDuration[0] = 5.0f;
            npc->timerElapsed[0] = 0.0f;
            state = 10;
            break;
        case 10:
            npc->timerDuration[1] = 0.0f;
            npc->timerElapsed[1] = 0.0f;
            npc->moveSpeed = 25.0f;
            npc->flag8 &= ~0x800;
            npc->unitWorkF[7] = irand(40) + 170;
            state = 11;
            // fall through
        case 11:
        {
            if (npc->timerElapsed[1] >= npc->timerDuration[1])
            {
                npc->timerDuration[1] = 1.8f + frand(1.2f);
                npc->timerElapsed[1] = 0.0f;
                if (!npc->flippedTo3d)
                    *angleA = angleABf(npc->position.x, npc->position.y, mario->position.x, mario->position.y);
                else
                    fn_801E2D1C(&npc->position, &mario->position, angleA, angleB);
            }
            s32 ready = fn_80223B84(npc);
            f32 distance = distABf(npc->position.x, npc->position.y, mario->position.x, mario->position.y);
            if (npc->timerElapsed[0] >= npc->timerDuration[0] && ready && distance < npc->unitWorkF[7])
            {
                npc->flag8 |= 0x800;
                npc->unitWork[3] = 1;
                state = 13;
            }
            moveAlongHeading(npc, angleA, angleB);
            break;
        }
        case 13:
            npc->moveSpeed -= 30.0f * npc->deltaSeconds;
            if (npc->moveSpeed <= 0.0f)
            {
                npc->moveSpeed = 0.0f;
                s32 ready = fn_80223B84(npc);
                if (ready == 1)
                {
                    startChildAttack(npc, 0);
                    startChildAttack(npc, 1);
                    startChildAttack(npc, 2);
                    work->allSlotsMarked = 0;
                    state = 15;
                }
                else if (ready == 2)
                {
                    work->allSlotsMarked = 1;
                    state = 15;
                }
            }
            moveAlongHeading(npc, angleA, angleB);
            break;
        case 15:
            npcSetAnim(npc, 25, true);
            state = 16;
            // fall through
        case 16:
            if (npc->m_Anim.m_nPoseId == -1)
                finishWindup(npc, work);
            else if (1.0f <= animPoseGetLoopTimes(npc->m_Anim.m_nPoseId))
                finishWindup(npc, work);
            break;
        case 100:
            if (fn_80223CE0(npc))
            {
                npcSetAnim(npc, 26, true);
                spsndSFXOn_3D("SFX_E_PHOTON_ATTACK1", &npc->position);
                state = 101;
            }
            break;
        case 101:
            // Unlike state 16, US0 still calls the loop check after a missing pose.
            // animPoseGetLoopTimes asserts if the ID remains invalid.
            if (npc->m_Anim.m_nPoseId == -1)
                endAttack(npc, work);
            if (1.0f <= animPoseGetLoopTimes(npc->m_Anim.m_nPoseId))
                endAttack(npc, work);
            break;
        case 102:
            npc->timerDuration[0] = 5.0f;
            npc->timerElapsed[0] = 0.0f;
            state = 5;
            break;
        case 200:
            npc->unitWork[3] = 1;
            state = 0;
            break;
        case 300:
            work->unknown_0x0[0] = 0;
            work->unknown_0x0[1] = 0;
            work->unknown_0x0[2] = 0;
            npc->unitWork[3] = 1;
            state = 0;
            break;
    }
    npc->unitWorkF[6] = npc->moveSpeed;
    return EVT_RET_BLOCK_WEAK;
}

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
s32 fn_8022487C(EvtEntry * script, bool isFirstCall);
void fn_80224894(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_802248DC(NPCEntry * npc);
void fn_80224924(NPCEntry * npc);

s32 fn_8022487C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unknown_0x3e4 |= 1;
    return EVT_RET_CONTINUE;
}

static inline BOOL isChildState1To99(NPCEntry * child)
{
    s32 state = child->unitWork[1];
    if (state >= 1 && state < 10)
        return true;
    if (state >= 10 && state < 100)
        return true;
    return false;
}

void fn_80224894(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    if (!isChildState1To99(npc))
        fn_801CAEE0(npc, part, pos);
}

void fn_802248DC(NPCEntry * npc)
{
    if (!isChildState1To99(npc))
        fn_801CB16C(npc);
}

void fn_80224924(NPCEntry * npc)
{
    if (!isChildState1To99(npc))
    {
        npc->moveMode = (NPCMoveMode) 12;
        npc->moveSpeed *= -1.0f;
    }
}

// NOT_DECOMPILED fn_80224980

}
