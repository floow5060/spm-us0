/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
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

void fn_801D0E18(NPCEntry * npc);

void fn_801D0E18(NPCEntry * npc)
{
    if (npc->unitWork[10] != 0)
    {
        evtDeleteID(npc->unitWork[10]);
        npc->unitWork[10] = 0;
    }
}

void fn_801E2E80(NPCEntry * npc);
s32 fn_801D0E5C(EvtEntry * script, bool isFirstCall);
s32 fn_801D0F6C(EvtEntry * script, bool isFirstCall);
s32 fn_801D155C(EvtEntry * script, bool isFirstCall);
s32 fn_801D1C28(EvtEntry * script, bool isFirstCall);

s32 fn_801D0E5C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (script->lw[0] == 0)
    {
        script->lwF[1] = npc->unitWorkF[8];
        script->lw[0] = 1;
    }
    npc->m_Anim.pivotPoint.y = 25.0f;
    f32 diff = compAngle(npc->unitWorkF[8], script->lwF[1]);
    if (diff > 0.0f)
    {
        script->lwF[1] -= 5.0f;
        if (compAngle(npc->unitWorkF[8], script->lwF[1]) < 0.0f)
            script->lwF[1] = npc->unitWorkF[8];
    }
    else if (diff < 0.0f)
    {
        script->lwF[1] += 5.0f;
        if (compAngle(npc->unitWorkF[8], script->lwF[1]) >= 0.0f)
            script->lwF[1] = npc->unitWorkF[8];
    }
    if (!npc->flippedTo3d)
        npc->m_Anim.rotation.z = reviseAngle(180.0f + script->lwF[1]);
    else
        npc->m_Anim.rotation.x = reviseAngle(180.0f + script->lwF[1]);
    return EVT_RET_CONTINUE;
}

s32 fn_801D0F6C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWorkF[6] = irand(359);
    npc->unitWorkF[7] = irand(359);
    npc->unitWorkF[9] = 1.0f;
    npc->unknown_0x6d4 = fn_801E2E80;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801D100C

s32 fn_801D155C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801D1564

s32 fn_801D19F0(EvtEntry * script, bool isFirstCall);

// Look for another active NPC near the destination, on the same side as the movement.
s32 fn_801D19F0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 startX = evtGetFloat(script, args[0]);
    f32 startY = evtGetFloat(script, args[1]);
    evtGetFloat(script, args[2]); // Z is evaluated but ignored by the 2D test
    f32 endX = evtGetFloat(script, args[3]);
    f32 endY = evtGetFloat(script, args[4]);
    f32 endZ = evtGetFloat(script, args[5]);
    EvtScriptCode out = args[6];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, out, 0);
    if (npc->flippedTo3d != 0)
        return EVT_RET_CONTINUE;

    NPCWork * work = npcGetWorkPtr();
    NPCEntry * other = work->entries;
    for (s32 i = 0; i < work->num; i++, other++)
    {
        if (!(other->flag8 & 1) || other->flippedTo3d != 0 || (other->flag8 & 0x80000000))
            continue;
        if (other == npc)
            continue;
        if (endX >= startX && other->position.x < npc->position.x)
            continue;
        if (endX < startX && other->position.x >= npc->position.x)
            continue;
        if (endY >= startY && other->position.y < npc->position.y)
            continue;
        if (endY < startY && other->position.y >= npc->position.y)
            continue;

        Vec3 end = {endX, endY, endZ};
        Vec3 delta;
        PSVECSubtract(&other->position, &end, &delta);
        delta.z = 0.0f;
        if (PSVecMag(&delta) > 30.0f)
            continue;
        evtSetValue(script, out, 1);
        break;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801D1C28(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (!npc->flippedTo3d)
        npc->m_Anim.rotation.z = 0.0f;
    else
        npc->m_Anim.rotation.x = 0.0f;
    npc->unitWorkF[8] = 0.0f;
    return EVT_RET_CONTINUE;
}

}
