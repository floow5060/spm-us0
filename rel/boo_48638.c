// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_48638(EvtEntry * script, bool isFirstCall);

s32 fn_1_48638(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    if (entry->linkedId > 0)
    {
        BooGameEntry * linked = findBooGameEntry(entry->linkedId);
        if (linked)
            linked->unknown_0x04 = 0;
        entry->linkedId = 0;
    }
    return EVT_RET_CONTINUE;
}

}
