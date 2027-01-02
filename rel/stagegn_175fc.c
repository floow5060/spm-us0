// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/system.h>

extern "C" {

extern const char * lbl_1_data_B7630[5];
// The assertion uses "gn2_02.c" and "0 <= no && no <= 4".
extern const char lbl_1_rodata_23F34[];

s32 fn_1_175FC(EvtEntry * script, bool isFirstCall);

s32 fn_1_175FC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 no = evtGetValue(script, args[0]);
    if ((0 <= no && no <= 4) == false)
        __assert(lbl_1_rodata_23F34 + 9, 416, lbl_1_rodata_23F34 + 18);
    evtSetValue(script, args[1], (s32) lbl_1_data_B7630[no]);
    return EVT_RET_CONTINUE;
}

}
