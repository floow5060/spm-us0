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
void fn_800955A0(EffEntry * entry, bool enable);
void fn_800955AC(EffEntry * entry, bool rotate);
void fn_80095648(EffEntry * entry, bool enable);

s32 fn_1_38910(EvtEntry * script, bool isFirstCall);
s32 fn_1_389BC(EvtEntry * script, bool isFirstCall);
s32 fn_1_38A40(EvtEntry * script, bool isFirstCall);

s32 fn_1_38910(EvtEntry * script, bool isFirstCall)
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

s32 fn_1_389BC(EvtEntry * script, bool isFirstCall)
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

s32 fn_1_38A40(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EffEntry * entry = effNameToPtr(name);
    fn_800955A0(entry, true);
    fn_800955AC(entry, true);
    fn_80095648(entry, true);
    return EVT_RET_CONTINUE;
}

}
