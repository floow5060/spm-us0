#pragma once

#include <common.h>
#include <spm/npcdrv.h>

extern "C" {

s32 fn_80223B84(NPCEntry * npc);
s32 fn_80223CE0(NPCEntry * npc);

static inline NPCEntry * getChild(NPCEntry * npc, s32 slot)
{
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    NPCEntry * child = NULL;
    if (work->unknown_0x0[slot] == 0 && work->unknown_0x18[slot] == 1)
        child = npcIdToPtr(work->childIds[slot]);
    return child;
}

}
