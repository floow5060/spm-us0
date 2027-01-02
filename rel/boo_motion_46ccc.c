// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

// Shared constants include zero and the conversion from degrees to radians at index 39.
extern const f32 lbl_1_rodata_47A38[];

s32 fn_1_46CCC(EvtEntry * script, bool isFirstCall);

s32 fn_1_46CCC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 speed = evtGetFloat(script, args[0]);
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    f32 angle = irand(359);
    entry->velocity.x = speed * sinf(lbl_1_rodata_47A38[39] * angle);
    entry->velocity.y = speed * -cosf(lbl_1_rodata_47A38[39] * angle);
    entry->velocity.z = lbl_1_rodata_47A38[0];
    return EVT_RET_CONTINUE;
}

}
