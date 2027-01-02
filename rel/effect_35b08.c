// US0 REL text fragment. The original source file boundary is unknown.
// These commands require the named effect to be active.
#include <common.h>
#include <evt_cmd.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

void fn_800954D8(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800954EC(EffEntry * entry, f32 * x, f32 * y, f32 * z);

s32 fn_1_35B08(EvtEntry * script, bool isFirstCall);
s32 fn_1_35BB4(EvtEntry * script, bool isFirstCall);

s32 fn_1_35B08(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    fn_800954D8(effNameToPtr(name), x, y, z);
    return EVT_RET_CONTINUE;
}

s32 fn_1_35BB4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x, y, z;
    fn_800954EC(effNameToPtr(name), &x, &y, &z);
    evtSetFloat(script, args[1], x);
    evtSetFloat(script, args[2], y);
    evtSetFloat(script, args[3], z);
    return EVT_RET_CONTINUE;
}

}
