// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/block_overlap.h>
#include <spm/mario.h>

extern "C" {

extern const char lbl_1_rodata_1A32C[];

s32 fn_1_10B4C(EvtEntry * script, bool isFirstCall);

s32 fn_1_10B4C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    MobjEntry * other = mobjNameToPtrNoAssert(lbl_1_rodata_1A32C); // b_00
    MobjEntry * block = mobjNameToPtrNoAssert(lbl_1_rodata_1A32C + 5); // b_01
    if (other && block && mario->catchType == 3)
        checkBlockOverlap(block, other->pos, block->pos);
    return EVT_RET_BLOCK_WEAK;
}

}
