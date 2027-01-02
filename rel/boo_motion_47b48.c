// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

extern const f32 lbl_1_rodata_47A38[];

s32 fn_1_47B48(EvtEntry * script, bool isFirstCall);

s32 fn_1_47B48(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 state = evtGetValue(script, args[0]);
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    entry->state = state;
    if (state == 4)
    {
        entry->turnState = 0;
        entry->turnAngle = entry->unknown_0x44 = lbl_1_rodata_47A38[0];
    }
    return EVT_RET_CONTINUE;
}

}
