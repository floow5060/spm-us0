// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/msgdrv.h>
#include <spm/windowdrv.h>
#include <spm/spmario_snd.h>

extern "C" {

extern const char lbl_1_rodata_1C860[];

s32 fn_1_1329C(EvtEntry * script, bool isFirstCall);
s32 fn_1_13334(EvtEntry * script, bool isFirstCall);

s32 fn_1_1329C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    s32 selection = evtGetValue(script, args[1]);
    WindowEntry * window = windowGetPointer(id);
    MsgSpeaker * speaker = (MsgSpeaker *) window->speakerSp->data;
    if (speaker->selectionResult != selection)
    {
        spsndSFXOn(lbl_1_rodata_1C860 + 219); // SFX_EVT_3_ADV_SELECT1
        speaker->selectionResult = (s8) selection;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_1_13334(EvtEntry * script, bool isFirstCall)
{
    s32 id = evtGetValue(script, script->pCurData[0]);
    WindowEntry * window = windowGetPointer(id);
    if (isFirstCall)
        window->state = 7;
    if (windowCheckID(id))
        return EVT_RET_BLOCK_WEAK;
    windowDeleteID(id);
    return EVT_RET_CONTINUE;
}

}
