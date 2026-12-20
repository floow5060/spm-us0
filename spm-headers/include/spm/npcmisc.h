#include <common.h>
#include <spm/npcdrv.h>

// Provisional grouping. The original source file is unknown.

CPP_WRAPPER(spm::npcmisc)

USING(spm::npcdrv::NPCEntry)

void npcDropItem(NPCEntry * npc, s32 itemType, s32 coinCount);

CPP_WRAPPER_END()
