// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mobjdrv.h>

extern "C" {

extern const char * lbl_1_data_44A0[16];

s32 fn_1_440(EvtEntry * script, bool isFirstCall);

s32 fn_1_440(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 enabled = evtGetValue(script, args[0]);
    const char ** name = lbl_1_data_44A0;
    for (u32 i = 0; i < sizeof(lbl_1_data_44A0) / sizeof(lbl_1_data_44A0[0]); i++, name++)
    {
        MobjEntry * obj = mobjNameToPtrNoAssert(*name);
        if (obj != NULL)
        {
            if (enabled)
                obj->flag0 &= ~0x4000;
            else
                obj->flag0 |= 0x4000;
        }
    }
    return EVT_RET_CONTINUE;
}

}
