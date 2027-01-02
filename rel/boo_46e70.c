// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_46E70(EvtEntry * script, bool isFirstCall);

s32 fn_1_46E70(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 outX = args[0];
    s32 outY = args[1];
    s32 outZ = args[2];
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    evtSetFloat(script, outX, entry->position.x);
    evtSetFloat(script, outY, entry->position.y);
    evtSetFloat(script, outZ, entry->position.z);
    return EVT_RET_CONTINUE;
}

}
