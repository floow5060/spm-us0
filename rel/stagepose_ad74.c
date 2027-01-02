// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <wii/os/OSTime.h>

extern "C" {

extern const char lbl_1_rodata_11E90[];
extern const f32 lbl_1_rodata_11EB8[];

enum { HOUR_HAND = 26, MINUTE_HAND = 30 };
enum { ZERO = 0, TURN = 1, BASE = 2, HOURS = 3 };

s32 fn_1_AD74(EvtEntry * script, bool isFirstCall);

s32 fn_1_AD74(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    OSCalendarTime time;
    OSTicksToCalendarTime(OSGetTime(), &time);
    f32 seconds = time.sec + time.min * 60 + time.hour * 3600;
    mapObjRotate(lbl_1_rodata_11E90 + HOUR_HAND, lbl_1_rodata_11EB8[ZERO], lbl_1_rodata_11EB8[ZERO],
                 lbl_1_rodata_11EB8[TURN] * (-seconds / lbl_1_rodata_11EB8[BASE] / lbl_1_rodata_11EB8[BASE]) / lbl_1_rodata_11EB8[HOURS]);
    mapObjRotate(lbl_1_rodata_11E90 + MINUTE_HAND, lbl_1_rodata_11EB8[ZERO], lbl_1_rodata_11EB8[ZERO],
                 lbl_1_rodata_11EB8[TURN] * (-seconds / lbl_1_rodata_11EB8[BASE]) / lbl_1_rodata_11EB8[BASE]);
    return EVT_RET_BLOCK_WEAK;
}

}
