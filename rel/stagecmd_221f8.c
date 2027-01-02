// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>

extern "C" {

void fn_800954EC(EffEntry * entry, f32 * x, f32 * y, f32 * z);

s32 fn_1_221F8(EvtEntry * script, bool isFirstCall);

s32 fn_1_221F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EffEntry * heart = effNameToPtr(name);
    f32 x, y, z;
    if (heart != NULL)
        fn_800954EC(heart, &x, &y, &z);
    else
        x = y = z = 0.0f;
    evtSetFloat(script, args[1], x);
    evtSetFloat(script, args[2], y);
    evtSetFloat(script, args[3], z);
    return EVT_RET_CONTINUE;
}

}
