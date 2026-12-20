#include <common.h>
#include <spm/casedrv.h>
#include <spm/evt_case.h>
#include <msl/string.h>

extern "C" {

s32 evt_run_case_evt(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 caseType = evtGetValue(script, args[0]);
    s32 setFlag = evtGetValue(script, args[1]);
    const char * name = (const char *) evtGetValue(script, args[2]);
    const char * name2 = (const char *) evtGetValue(script, args[3]);
    EvtScriptCode * event = (EvtScriptCode *) evtGetValue(script, args[4]);

    CaseEntDef data;
    CaseEntDef * def = &data;
    if (setFlag)
        caseType |= 0x8000;
    def->flags = (u16) caseType;
    def->name = name;
    def->name2 = name2;
    def->unknown_0xc = 0;
    def->script = event;
    def->scriptPriority = 0;
    memcpy(def->lw, script->lw, sizeof(def->lw));
    s32 id = caseEntry(def);
    if (args[5] != 0)
        evtSetValue(script, args[5], id);
    return EVT_RET_CONTINUE;
}

s32 evtRunCaseEntry(s32 caseType, s32 setFlag, const char * name, const char * name2,
                    const EvtScriptCode * event, s32 * lw)
{
    CaseEntDef data;
    CaseEntDef * def = &data;
    if (setFlag)
        caseType |= 0x8000;
    def->flags = (u16) caseType;
    def->name = name;
    def->name2 = name2;
    def->unknown_0xc = 0;
    def->script = (EvtScriptCode *) event;
    def->scriptPriority = 0;
    if (lw != NULL)
        memcpy(def->lw, lw, sizeof(def->lw));
    else
        memset(def->lw, 0, sizeof(def->lw));
    return caseEntry(def);
}

s32 evt_exit_case_evt(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    caseDelete(script->casedrvId);
    return EVT_RET_CONTINUE;
}

s32 evt_del_case_evt(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 keepEvent = evtGetValue(script, args[0]);
    s32 id = evtGetValue(script, args[1]);
    if (!keepEvent)
    {
        CaseEntry * entry = caseIdToPtr(id);
        if (evtCheckID(entry->evtId))
            evtDeleteID(entry->evtId);
    }
    caseDelete(id);
    return EVT_RET_CONTINUE;
}

s32 evt_set_case_wrk(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    s32 index = evtGetValue(script, args[1]);
    s32 value = evtGetValue(script, args[2]);
    caseIdToPtr(id)->lw[index] = value;
    return EVT_RET_CONTINUE;
}

s32 fn_800E10F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    if (index == -1)
        fn_8005AD0C();
    else
        fn_8005ACD4(index);
    return EVT_RET_CONTINUE;
}

s32 fn_800E1138(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    if (index == -1)
        fn_8005AD4C();
    else
        fn_8005ACF0(index);
    return EVT_RET_CONTINUE;
}

}
