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

// NOT_DECOMPILED fn_801D0E5C
// NOT_DECOMPILED fn_801D0F6C
// NOT_DECOMPILED fn_801D100C
// NOT_DECOMPILED fn_801D155C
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

// NOT_DECOMPILED fn_801D1C28

}
