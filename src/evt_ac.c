#include <common.h>
#include <evt_cmd.h>
#include <spm/acdrv.h>
#include <spm/evt_ac.h>
#include <spm/system.h>

extern "C" {

s32 evt_ac_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    acEntry(type)->name = name;
    return EVT_RET_CONTINUE;
}

s32 evt_ac_return_results(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    AcEntry * ac = acNameToPtr(name);
    SPM_ASSERT_(43, ac, "ＡＣがみつかりません[ %s ]", name);
    s32 result = acReturnResults(ac);
    if (result < 2)
        return EVT_RET_BLOCK_WEAK;
    evtSetValue(script, args[1], result);
    return EVT_RET_CONTINUE;
}

s32 evt_ac_delete(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    acDelete(acNameToPtr(name));
    return EVT_RET_CONTINUE;
}

}
