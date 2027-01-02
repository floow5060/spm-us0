// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

EffEntry * fn_800BDB78(s32 type, f32 x, f32 y, f32 z);
EffEntry * fn_8009AFBC(s32 type, f32 x, f32 y, f32 z);
EffEntry * fn_8009C548(s32 type, f32 x, f32 y, f32 z);

s32 fn_1_3A884(EvtEntry * script, bool isFirstCall);
s32 fn_1_3A908(EvtEntry * script, bool isFirstCall);
s32 fn_1_3A9C4(EvtEntry * script, bool isFirstCall);

s32 fn_1_3A884(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    fn_800BDB78(0, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 fn_1_3A908(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    effSetName(fn_8009AFBC(type, x, y, z), name);
    return EVT_RET_CONTINUE;
}

s32 fn_1_3A9C4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    effSetName(fn_8009C548(type, x, y, z), name);
    return EVT_RET_CONTINUE;
}

}
