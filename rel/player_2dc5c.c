// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/icondrv.h>

extern "C" {

s32 fn_1_2DC5C(EvtEntry * script, bool isFirstCall);

s32 fn_1_2DC5C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 iconId = evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    iconEntry(name, (u16) iconId);
    iconSetPos(name, x, y, z);
    return EVT_RET_CONTINUE;
}

}
