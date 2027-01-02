// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

void fn_8009551C(EffEntry * entry, u32 alpha);
void fn_8009556C(EffEntry * entry, s32 cameraId);
void fn_800955A0(EffEntry * entry, bool enable);
void fn_800955AC(EffEntry * entry, bool rotate);
void fn_8009563C(EffEntry * entry, bool enable);
void fn_80095674(EffEntry * entry, bool stop, bool hide, bool hideTimers, bool clearColour);

s32 fn_1_5F6C(EvtEntry * script, bool isFirstCall);
s32 fn_1_5FF0(EvtEntry * script, bool isFirstCall);
s32 fn_1_605C(EvtEntry * script, bool isFirstCall);
s32 fn_1_60D8(EvtEntry * script, bool isFirstCall);
s32 fn_1_6154(EvtEntry * script, bool isFirstCall);
s32 fn_1_61D0(EvtEntry * script, bool isFirstCall);

s32 fn_1_5F6C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 alpha = evtGetValue(script, args[1]);
    if (alpha < 0)
        alpha = 0;
    if (alpha > 255)
        alpha = 255;
    EffEntry * entry = effNameToPtr(name);
    if (entry)
        fn_8009551C(entry, (u8) alpha);
    return EVT_RET_CONTINUE;
}

s32 fn_1_5FF0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 cameraId = evtGetValue(script, args[1]);
    EffEntry * entry = effNameToPtr(name);
    if (entry)
        fn_8009556C(entry, cameraId);
    return EVT_RET_CONTINUE;
}

s32 fn_1_605C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 fadeIn = evtGetValue(script, args[1]);
    EffEntry * entry = effNameToPtr(name);
    if (entry)
        fn_800955A0(entry, fadeIn != 0);
    return EVT_RET_CONTINUE;
}

s32 fn_1_60D8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 rotate = evtGetValue(script, args[1]);
    EffEntry * entry = effNameToPtr(name);
    if (entry)
        fn_800955AC(entry, rotate != 0);
    return EVT_RET_CONTINUE;
}

s32 fn_1_6154(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 fadeInTimers = evtGetValue(script, args[1]);
    EffEntry * entry = effNameToPtr(name);
    if (entry)
        fn_8009563C(entry, fadeInTimers != 0);
    return EVT_RET_CONTINUE;
}

s32 fn_1_61D0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 stop = evtGetValue(script, args[1]);
    s32 hide = evtGetValue(script, args[2]);
    s32 hideTimers = evtGetValue(script, args[3]);
    EffEntry * entry = effNameToPtr(name);
    if (entry)
        fn_80095674(entry, stop != 0, hide != 0, hideTimers != 0, false);
    return EVT_RET_CONTINUE;
}

}
