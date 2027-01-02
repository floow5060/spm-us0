// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mobjdrv.h>

extern "C" {

extern const char lbl_1_rodata_30F8[];

s32 fn_1_37C(EvtEntry * script, bool isFirstCall);

s32 fn_1_37C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 enabled = evtGetValue(script, args[0]);
    MobjEntry * lock = mobjNameToPtrNoAssert(lbl_1_rodata_30F8 + 10); // mon_lock
    if (lock != NULL)
    {
        if (enabled)
            lock->flag0 &= ~0x4000;
        else
            lock->flag0 |= 0x4000;
    }
    return EVT_RET_CONTINUE;
}

}
