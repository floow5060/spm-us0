// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/shell_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_5A46C(EvtEntry * script, bool isFirstCall);

s32 fn_1_5A46C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 first = evtGetValue(script, args[0]);
    s32 second = evtGetValue(script, args[1]);
    s32 outA = args[2];
    s32 outB = args[3];
    if (lbl_1_bss_E90->unknown_0x4 == 0)
    {
        lbl_1_bss_E90->swapped = 0;
        evtSetValue(script, outA, first);
        evtSetValue(script, outB, second);
    }
    else if (lbl_1_bss_E90->swapped <= 0)
    {
        lbl_1_bss_E90->swapped = 1;
        evtSetValue(script, outA, second);
        evtSetValue(script, outB, first);
    }
    else
    {
        lbl_1_bss_E90->swapped = 0;
        evtSetValue(script, outA, first);
        evtSetValue(script, outB, second);
    }
    return EVT_RET_CONTINUE;
}

}
