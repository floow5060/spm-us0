// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

extern const f32 lbl_1_rodata_47A38[];

s32 fn_1_47280(EvtEntry * script, bool isFirstCall);

s32 fn_1_47280(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    // Index 8 converts the script argument using the shared 0.001f factor.
    f32 duration = lbl_1_rodata_47A38[8] * evtGetValue(script, args[0]);
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    if (isFirstCall)
        entry->waitElapsed = lbl_1_rodata_47A38[0];
    entry->waitElapsed += lbl_1_bss_E6C->timeStep;
    if (entry->waitElapsed >= duration)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

}
