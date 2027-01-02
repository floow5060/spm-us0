// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/block_overlap.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>

extern "C" {

s32 fn_1_11450(EvtEntry * script, bool isFirstCall);

s32 fn_1_11450(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    MobjEntry * block = mobjNameToPtrNoAssert("sw");
    NPCEntry * npc = mario->caught.npc;
    if (block && npc && mario->catchType == 1)
        checkBlockOverlap(block, block->pos, npc->position);
    return EVT_RET_BLOCK_WEAK;
}

}
