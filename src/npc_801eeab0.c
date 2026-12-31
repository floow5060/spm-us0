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

extern "C" {

EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
s32 fn_801EEDFC(EvtEntry * script, bool isFirstCall);
void fn_80163394(BombWork * work);
void fn_80163430(BombWork * work);
void fn_80163478(BombWork * work);
void fn_80163488(BombWork * work);
s32 fn_801EECC4(EvtEntry * script, bool isFirstCall);
s32 fn_801EED68(EvtEntry * script, bool isFirstCall);
s32 fn_801EF0E0(EvtEntry * script, bool isFirstCall);
s32 fn_801EF130(EvtEntry * script, bool isFirstCall);
void fn_801EF1E8(NPCEntry * npc);

// NOT_DECOMPILED fn_801EEAB0

s32 fn_801EECC4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtGetValue(script, args[0]); // the original doesn't use the result
    EvtScriptCode result = args[1];
    BombWork * bomb = (BombWork *) fn_80130404(0);
    evtSetValue(script, result, 0);
    if (bomb == NULL)
        return EVT_RET_CONTINUE;
    if (bomb->flags & 0x30)
        return EVT_RET_CONTINUE;
    fn_80163394(bomb);
    evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

// Waits until the animation of the bomb has finished once
s32 fn_801EED68(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    evtGetValue(script, args[0]); // the original doesn't use the result
    BombWork * bomb = (BombWork *) fn_80130404(0);
    if (bomb == NULL)
        return EVT_RET_CONTINUE;
    if (isFirstCall)
        bomb->flags &= ~0x200;
    animPoseMain(bomb->poseId);
    if (animPoseGetLoopTimes(bomb->poseId) < 1.0f)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

// The calling event supplies 400 ms and expects the bomb to stay active throughout.
s32 fn_801EEDFC(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    evtGetValue(script, args[0]); // the original doesn't use the result
    s32 duration = evtGetValue(script, args[1]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    BombWork * bomb = (BombWork *) fn_80130404(0);
    Vec3 delta, offset, start, destination;
    f32 speed;
    if (isFirstCall)
    {
        destination.x = npc->position.x;
        destination.y = npc->position.y;
        destination.z = npc->position.z;
        if (!npc->flippedTo3d)
        {
            destination.x += 8 * npc->axisMovementUnit;
            destination.z += 2.0f;
            bomb->position.z = destination.z;
        }
        else
        {
            destination.z += 8 * npc->axisMovementUnit;
            destination.x -= 2.0f;
        }
        start.x = bomb->position.x;
        start.y = bomb->position.y;
        start.z = bomb->position.z;
        PSVECSubtract(&destination, &start, &offset);
        speed = 1000.0f / duration * PSVecMag(&offset);
        script->tempF[0] = speed;
    }
    else
    {
        speed = script->tempF[0];
    }

    // Update the destination each frame as the NPC moves.
    start.x = bomb->position.x;
    start.y = bomb->position.y;
    start.z = bomb->position.z;
    destination.x = npc->position.x;
    destination.y = npc->position.y;
    destination.z = npc->position.z;
    if (!npc->flippedTo3d)
    {
        destination.x += 8 * npc->axisMovementUnit;
        destination.z += 2.0f;
    }
    else
    {
        destination.z += 8 * npc->axisMovementUnit;
        destination.x -= 2.0f;
    }
    PSVECSubtract(&destination, &start, &delta);
    f32 distance = PSVecMag(&delta);
    PSVECNormalize(&delta, &delta);
    PSVECScale(&delta, &delta, speed * npc->deltaSeconds);
    if (PSVecMag(&delta) >= distance)
    {
        bomb->position.x = destination.x;
        bomb->position.y = destination.y;
        bomb->position.z = destination.z;
        return EVT_RET_CONTINUE;
    }
    bomb->position.x += delta.x;
    bomb->position.y += delta.y;
    bomb->position.z += delta.z;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_801EF0E0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    BombWork * bomb = (BombWork *) fn_80130404(0);
    if (bomb == NULL)
        return EVT_RET_CONTINUE;
    if (bomb->flags & 0x10)
        return EVT_RET_CONTINUE;
    fn_80163488(bomb);
    return EVT_RET_CONTINUE;
}

// Lets go of the bomb, with an effect if the argument is set
s32 fn_801EF130(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 showEffect = evtGetValue(script, args[0]);
    BombWork * bomb = (BombWork *) fn_80130404(0);
    if (bomb == NULL)
        return EVT_RET_CONTINUE;
    if (bomb->flags & 0x10)
        return EVT_RET_CONTINUE;
    if (showEffect)
        fn_800C7B40(0, bomb->position.x, bomb->position.y, bomb->position.z - 2.0f, 2.0f);
    fn_80163430(bomb);
    fn_80163478(bomb);
    npc->unitWork[0] = -1;
    return EVT_RET_CONTINUE;
}

void fn_801EF1E8(NPCEntry * npc)
{
    if (npc->unitWork[0] != -1)
    {
        BombWork * bomb = (BombWork *) fn_80130404(0);
        if (bomb != NULL)
        {
            fn_80163430(bomb);
            fn_80163478(bomb);
        }
        npc->unitWork[0] = -1;
    }
}

}
