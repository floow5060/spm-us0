// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_47400(EvtEntry * script, bool isFirstCall);
s32 fn_1_4750C(EvtEntry * script, bool isFirstCall);
s32 fn_1_47618(EvtEntry * script, bool isFirstCall);
s32 fn_1_47718(EvtEntry * script, bool isFirstCall);

s32 fn_1_47400(EvtEntry * script, bool isFirstCall)
{
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    if (isFirstCall)
    {
        entry->state = 3;
        return EVT_RET_BLOCK_WEAK;
    }
    if (entry->turnState)
        return EVT_RET_BLOCK_WEAK;
    entry->flags |= 0x8000;
    return EVT_RET_CONTINUE;
}

s32 fn_1_4750C(EvtEntry * script, bool isFirstCall)
{
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    if (isFirstCall)
    {
        entry->state = 3;
        entry->flags |= 2;
        return EVT_RET_BLOCK_WEAK;
    }
    if (entry->turnState)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 fn_1_47618(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    if (entry->flags & 4)
    {
        entry->flags &= ~4;
        lbl_1_bss_E6C->remaining--;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_1_47718(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 flags = args[0];
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    entry->flags |= flags;
    return EVT_RET_CONTINUE;
}

}
