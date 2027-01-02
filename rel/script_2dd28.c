// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/icondrv.h>

extern "C" {

s32 fn_1_2DD28(EvtEntry * script, bool isFirstCall);
s32 fn_1_2DDC4(EvtEntry * script, bool isFirstCall);
s32 fn_1_2DE44(EvtEntry * script, bool isFirstCall);
s32 fn_1_2DEA0(EvtEntry * script, bool isFirstCall);

s32 fn_1_2DD28(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    iconSetPos(name, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2DDC4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    IconEntry * icon = iconNameToPtr(name);
    evtSetFloat(script, args[1], icon->position.x);
    evtSetFloat(script, args[2], icon->position.y);
    evtSetFloat(script, args[3], icon->position.z);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2DE44(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    u32 flags = (u32) evtGetValue(script, args[1]);
    iconFlagOn(name, flags);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2DEA0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    iconDelete(name);
    return EVT_RET_CONTINUE;
}

}
