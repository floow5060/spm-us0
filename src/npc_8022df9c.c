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
#include <spm/mobjdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {

bool fn_801BD0CC(MarioWork * mario, NPCEntry * npc);
s32 fn_801E2C64(NPCEntry * npc, s32 mode, NPCPart * part, u32 status);
s32 fn_8022E1B4(EvtEntry * script, bool isFirstCall);
s32 fn_8022E1D0(EvtEntry * script, bool isFirstCall);
s32 fn_8022E3B4(EvtEntry * script, bool isFirstCall);
s32 fn_8022E3D0(EvtEntry * script, bool isFirstCall);
s32 fn_8022E4B8(EvtEntry * script, bool isFirstCall);
s32 fn_8022E6D4(EvtEntry * script, bool isFirstCall);
void fn_8022DF9C(NPCEntry * npc);
void fn_8022DFE0(NPCEntry * npc);
s32 fn_8022E600(EvtEntry * script, bool isFirstCall);
s32 fn_8022E6E8(NPCEntry * npc, s32 mode);
s32 fn_8022E764(EvtEntry * script, bool isFirstCall);

void fn_8022DF9C(NPCEntry * npc)
{
    if (npc->unitWork[2] != 0)
    {
        evtDeleteID(npc->unitWork[2]);
        npc->unitWork[2] = 0;
    }
}

void fn_8022DFE0(NPCEntry * npc)
{
    npcGetPartById(npc, 1); // the original doesn't use the result
    npc->flag8 &= ~0x800;
    npc->unitWork[5] = 0;
    npc->m_Anim.rotation.y = 0.0f;
}

s32 fn_8022E600(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 animId = evtGetValue(script, args[0]);
    f32 previous = npc->m_Anim.rotation.y;
    if (isFirstCall)
        npc->m_Anim.rotation.y = 0.0f;
    npc->m_Anim.rotation.y += 180.0f / npc->unknown_0x614 * npc->deltaSeconds;
    if (previous < 270.0f && npc->m_Anim.rotation.y >= 270.0f)
    {
        if (npcSetAnim(npc, animId, 1))
            fn_801C144C(npc, 1);
    }
    if (npc->m_Anim.rotation.y < 360.0f)
        return EVT_RET_BLOCK_WEAK;
    npc->m_Anim.rotation.y = 0.0f;
    return EVT_RET_CONTINUE;
}

s32 fn_8022E6E8(NPCEntry * npc, s32 mode)
{
    npcGetPartById(npc, 1); // the original doesn't use the result
    if (npc->unitWork[7] != 0)
        return 1;
    return fn_801E2C64(npc, mode, npcGetMainPart(npc, fn_801BD0CC(marioGetPtr(), npc)), 0);
}

s32 fn_8022E764(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], npc->previousMoveMode);
    return EVT_RET_CONTINUE;
}

s32 fn_8022E798(EvtEntry * script, bool isFirstCall);

s32 fn_8022E798(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 enable = evtGetValue(script, args[0]);
    EvtScriptCode mask = args[1];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    AnimPose * pose = animPoseGetAnimPosePtr(npc->m_Anim.m_nPoseId);
    if (enable)
        pose->flag |= mask;
    else
        pose->flag &= ~mask;
    return EVT_RET_CONTINUE;
}

static inline void faceAngle(NPCEntry * npc, f32 angle)
{
    if (!npc->flippedTo3d)
    {
        if (angle > 180.0f && angle < 360.0f)
            npc->axisMovementUnit = -1;
        else
            npc->axisMovementUnit = 1;
    }
    else
    {
        if (angle > 90.0f && angle < 270.0f)
            npc->axisMovementUnit = 1;
        else
            npc->axisMovementUnit = -1;
    }
}

// NOT_DECOMPILED fn_8022E02C

s32 fn_8022E1B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    if (script->lw[0] == 0)
        script->lw[0] = 1;
    return EVT_RET_CONTINUE;
}

s32 fn_8022E1D0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 target, origin;
    target.x = mario->position.x;
    target.y = mario->position.y;
    target.z = mario->position.z;
    origin.x = npc->position.x;
    origin.y = npc->position.y;
    origin.z = npc->position.z;
    if (!npc->flippedTo3d)
        target.z = origin.z;
    f32 angle = angleABf(origin.x, origin.z, target.x, target.z);
    f32 x, z;
    f32 distance = distABf(origin.x, origin.z, target.x, target.z);
    distance += 50.0f;
    x = distance * sinf(DEG_TO_RAD(angle));
    z = distance * -cosf(DEG_TO_RAD(angle));
    faceAngle(npc, angle);
    evtSetValue(script, args[0], (s32) x);
    evtSetValue(script, args[1], (s32) z);
    if (npc->unitWorkF[8] == angle)
        evtSetValue(script, args[2], 1);
    else
        evtSetValue(script, args[2], 0);
    npc->unitWorkF[8] = angle;
    return EVT_RET_CONTINUE;
}

s32 fn_8022E3B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWorkF[3] = npc->position.x;
    npc->unitWorkF[4] = npc->position.z;
    return EVT_RET_CONTINUE;
}

s32 fn_8022E3D0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    if (80.0f > distABf(npc->unitWorkF[3], npc->unitWorkF[4], npc->position.x, npc->position.z))
    {
        evtSetValue(script, args[0], 2);
        return EVT_RET_CONTINUE;
    }
    s32 result = 0;
    if (npc->unknown_0x408 != NULL)
    {
        MobjEntry * block = npc->unknown_0x408->owner.mobj;
        if (block != NULL)
        {
            const char * model = mobjGetModelName(block);
            if (strcmp(model, "MOBJ_r_block") == 0 || strcmp(model, "MOBJ_tik_r_block") == 0)
            {
                fn_8002E9F0(block, 0x80000000);
                result = 1;
            }
        }
    }
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

s32 fn_8022E4B8(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
        npc->m_Anim.rotation.y = 0.0f;
    npc->m_Anim.rotation.y += 180.0f / npc->unknown_0x614 * npc->deltaSeconds;
    if (npc->m_Anim.rotation.y < 360.0f)
        return EVT_RET_BLOCK_WEAK;
    npc->m_Anim.rotation.y = 0.0f;
    Vec3 target, origin;
    target.x = mario->position.x;
    target.y = mario->position.y;
    target.z = mario->position.z;
    origin.x = npc->position.x;
    origin.y = npc->position.y;
    origin.z = npc->position.z;
    if (!npc->flippedTo3d)
        target.z = origin.z;
    f32 angle = angleABf(origin.x, origin.z, target.x, target.z);
    faceAngle(npc, angle);
    fn_801C90E4(npc);
    return EVT_RET_CONTINUE;
}

s32 fn_8022E6D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWorkF[8] = -1000.0f;
    return EVT_RET_CONTINUE;
}

}
