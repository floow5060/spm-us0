// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mobjdrv.h>

extern "C" {

extern const char * lbl_1_data_857E8[60];

s32 fn_1_10480(EvtEntry * script, bool isFirstCall);

s32 fn_1_10480(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char ** name = lbl_1_data_857E8;
    EvtScriptCode * args = script->pCurData;
    u32 count = sizeof(lbl_1_data_857E8) / sizeof(lbl_1_data_857E8[0]);
    u32 i;
    for (i = 0; i < count; i++, name++)
    {
        if (mobjNameToPtrNoAssert(*name) == NULL)
            break;
    }
    if (i >= count)
    {
        evtSetValue(script, args[0], 0);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(script, args[0], (s32) lbl_1_data_857E8[i]);
    return EVT_RET_CONTINUE;
}

}
