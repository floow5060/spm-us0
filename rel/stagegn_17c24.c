// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/map_cycle.h>

extern "C" {

extern const char * lbl_1_data_BA2C0[5];

s32 fn_1_17C24(EvtEntry * script, bool isFirstCall);

s32 fn_1_17C24(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    advanceMapObject(lbl_1_data_BA2C0, sizeof(lbl_1_data_BA2C0) / sizeof(lbl_1_data_BA2C0[0]), index);
    return EVT_RET_CONTINUE;
}

}
