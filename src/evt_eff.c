#include <common.h>
#include <evt_cmd.h>
#include <spm/effdrv.h>
#include <spm/evt_eff.h>

extern "C" {

s32 fn_800E62F8(EvtEntry * script, bool isFirstCall);
s32 fn_800E632C(EvtEntry * script, bool isFirstCall);
s32 fn_800E635C(EvtEntry * script, bool isFirstCall);
s32 fn_800E638C(EvtEntry * script, bool isFirstCall);

// NOT_DECOMPILED evt_eff

s32 evt_eff_softdelete(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    effSoftDelete(effNameToPtr(name));
    return EVT_RET_CONTINUE;
}

s32 fn_800E62F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    effDelete(effNameToPtr(name));
    return EVT_RET_CONTINUE;
}

s32 fn_800E632C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    effSoftDelete((EffEntry *) evtGetValue(script, args[0]));
    return EVT_RET_CONTINUE;
}

s32 fn_800E635C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    effDelete((EffEntry *) evtGetValue(script, args[0]));
    return EVT_RET_CONTINUE;
}

s32 fn_800E638C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    if (effNameToPtr((const char *) evtGetValue(script, args[0])) != NULL)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_eff_fukidashi

}
