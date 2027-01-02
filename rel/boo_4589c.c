// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_4589C(EvtEntry * script, bool isFirstCall);

s32 fn_1_4589C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 out = args[0];
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    evtSetValue(script, out, entry->unknown_0xe0);
    return EVT_RET_CONTINUE;
}

}
