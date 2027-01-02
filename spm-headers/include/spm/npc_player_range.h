#pragma once

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>

extern "C" {

f32 fn_801C2834(NPCEntry * npc);

// Both events set the result to 2 before testing the bounds. All misses
// leave it unchanged and branch to the same event return in US0.
static inline s32 checkPlayerRange(EvtEntry * script, EvtVar out, NPCEntry * npc,
                                   const Vec3 & pos, f32 width, f32 depth, f32 scale)
{
    if (npc->position.y - 10.0f > 50.0f + pos.y)
        goto rangeChecked;
    if (npc->position.y + fn_801C2834(npc) < pos.y - 10.0f)
        goto rangeChecked;

    if (!npc->flippedTo3d)
    {
        if (npc->position.x - scale * fn_801C2824(npc) > pos.x + width)
            goto rangeChecked;
        if (npc->position.x + scale * fn_801C2824(npc) < pos.x - width)
            goto rangeChecked;
    }
    else
    {
        if (npc->position.z - scale * fn_801C2824(npc) > pos.z + width)
            goto rangeChecked;
        if (npc->position.z + scale * fn_801C2824(npc) < pos.z - width)
            goto rangeChecked;
        // US0 compares the NPC's X bounds with the same Z coordinate here.
        if (npc->position.x - scale * fn_801C2844(npc) > pos.z + depth)
            goto rangeChecked;
        if (npc->position.x + scale * fn_801C2844(npc) < pos.z - depth)
            goto rangeChecked;
    }
    evtSetValue(script, out, 1);
rangeChecked:
    return EVT_RET_CONTINUE;
}

}
