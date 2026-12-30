#include <common.h>
#include <spm/evt_fade.h>
#include <spm/fadedrv.h>
#include <wii/gx.h>

extern "C" {

void fn_80066440(f32 x, f32 y, f32 z);
bool fn_8006770C(s32 index);
void fn_80067724(s32 index);
s32 fn_800E7388(EvtEntry * script, bool isFirstCall);
s32 fn_800E73E4(EvtEntry * script, bool isFirstCall);

s32 evt_fade_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    s32 duration = evtGetValue(script, args[1]);
    u8 red = (u8) evtGetValue(script, args[2]);
    u8 green = (u8) evtGetValue(script, args[3]);
    u8 blue = (u8) evtGetValue(script, args[4]);
    u8 alpha = (u8) evtGetValue(script, args[5]);
    fadeEntry(type, duration, (GXColor) {red, green, blue, alpha});
    return EVT_RET_CONTINUE;
}

s32 evt_fade_end_wait(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 index = evtGetValue(script, script->pCurData[0]);
    if (index == -1)
    {
        if (fadeIsFinish())
            return EVT_RET_CONTINUE;
    }
    else if (fn_8006770C(index))
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

s32 evt_fade_set_center_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    fn_80066440(x, y, z);
    return EVT_RET_CONTINUE;
}

s32 evt_fade_callfade(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_80067724(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 fn_800E7388(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 in = evtGetValue(script, args[0]);
    s32 out = evtGetValue(script, args[1]);
    fadeSetMapChangeTransition(in, out);
    return EVT_RET_CONTINUE;
}

s32 fn_800E73E4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 out = evtGetValue(script, args[0]);
    s32 in = evtGetValue(script, args[1]);
    fadeSetTransitionLengths(out, in);
    return EVT_RET_CONTINUE;
}

}
