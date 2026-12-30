#include <common.h>
#include <evt_cmd.h>
#include <wii/gx.h>

extern "C" {

void fn_8004E5F8(GXColor color);
void fn_8004E664(u32 mask);
void fn_8004E678(u32 mask);
void fn_8004E68C(s32 index);
void fn_8004E6A8(s32 index);
s32 fn_800DFCB0(EvtEntry * script, bool isFirstCall);
s32 fn_800DFD50(EvtEntry * script, bool isFirstCall);
s32 fn_800DFDB4(EvtEntry * script, bool isFirstCall);

s32 fn_800DFCB0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 r = evtGetValue(script, args[0]);
    s32 g = evtGetValue(script, args[1]);
    s32 b = evtGetValue(script, args[2]);
    s32 a = evtGetValue(script, args[3]);
    fn_8004E5F8((GXColor) {(u8) r, (u8) g, (u8) b, (u8) a});
    return EVT_RET_CONTINUE;
}

s32 fn_800DFD50(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 enable = evtGetValue(script, args[0]);
    u32 mask = (u32) evtGetValue(script, args[1]);
    if (enable)
        fn_8004E664(mask);
    else
        fn_8004E678(mask);
    return EVT_RET_CONTINUE;
}

s32 fn_800DFDB4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 enable = evtGetValue(script, args[0]);
    s32 index = evtGetValue(script, args[1]);
    if (index != -1)
    {
        if (enable)
            fn_8004E6A8(index);
        else
            fn_8004E68C(index);
    }
    else
    {
        for (s32 i = 0; i < 18; i++)
        {
            if (enable)
                fn_8004E6A8(i);
            else
                fn_8004E68C(i);
        }
    }
    return EVT_RET_CONTINUE;
}

}
