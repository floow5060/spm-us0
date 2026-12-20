#include <common.h>
#include <spm/evt_offscreen.h>
#include <spm/offscreendrv.h>

extern "C" {

s32 evt_offscreen_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    offscreenEntry((const char *) evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_offscreen_delete(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    offscreenDelete((const char *) evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_offscreen_get_boundingbox2(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtScriptCode xOut = args[1];
    EvtScriptCode yOut = args[2];
    EvtScriptCode widthOut = args[3];
    EvtScriptCode heightOut = args[4];
    s32 id = offscreenNameToId(name);
    u16 left = 0, top = 0, right = 0, bottom = 0;
    if (isFirstCall)
        script->tempS[0] = 5;
    BOOL ready = offscreenGetBoundingBox2(id, &left, &top, &right, &bottom);
    script->tempS[0]--;
    if (!ready && script->tempS[0] != 0)
        return EVT_RET_BLOCK_WEAK;

    evtSetValue(script, xOut, left);
    evtSetValue(script, yOut, top);
    evtSetValue(script, widthOut, right - left);
    evtSetValue(script, heightOut, bottom - top);
    return EVT_RET_CONTINUE;
}

}
