// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_CE9C(EvtEntry * script, bool isFirstCall);

s32 fn_1_CE9C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 * used = (u32 *) evtGetValue(script, args[0]);
    s32 index = evtGetValue(script, args[1]);
    s32 available = 0;
    s32 i;
    for (i = 0; i < 10; i++)
    {
        if (!(*used & (1u << i)))
        {
            if (available == index)
                break;
            available++;
        }
    }
    *used |= 1u << i;
    evtSetValue(script, args[2], i);
    return EVT_RET_CONTINUE;
}

}
