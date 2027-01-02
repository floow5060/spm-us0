// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>

extern "C" {

s32 fn_1_46A4(EvtEntry * script, bool isFirstCall);

s32 fn_1_46A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    if (mapSearchAnmObj(name)->flags & 0x10)
        mapReStartAnimation(name);
    return EVT_RET_CONTINUE;
}

}
