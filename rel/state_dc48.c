// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/spmario.h>
#include <wii/os/OSTime.h>

extern "C" {

s32 fn_1_DC48(EvtEntry * script, bool isFirstCall);

s32 fn_1_DC48(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    u64 now = (u64) gp->unknown_0x118[1];
    evtSetValue(script, GSW(210), (u8) (now >> 56));
    evtSetValue(script, GSW(211), (u8) (now >> 48));
    evtSetValue(script, GSW(212), (u8) (now >> 40));
    evtSetValue(script, GSW(213), (u8) (now >> 32));
    evtSetValue(script, GSW(214), (u8) (now >> 24));
    evtSetValue(script, GSW(215), (u8) (now >> 16));
    evtSetValue(script, GSW(216), (u8) (now >> 8));
    evtSetValue(script, GSW(217), (u8) now);
    return EVT_RET_CONTINUE;
}

}
