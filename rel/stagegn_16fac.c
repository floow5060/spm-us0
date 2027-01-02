// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_door.h>

extern "C" {

extern DokanDesc lbl_1_data_ABED8[3];

s32 fn_1_16FAC(EvtEntry * script, bool isFirstCall);

s32 fn_1_16FAC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 index = (u32) evtGetValue(script, args[0]);
    if (index >= sizeof(lbl_1_data_ABED8) / sizeof(lbl_1_data_ABED8[0]))
    {
        evtSetValue(script, args[1], 0);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(script, args[1], (s32) lbl_1_data_ABED8[index].name);
    return EVT_RET_CONTINUE;
}

}
