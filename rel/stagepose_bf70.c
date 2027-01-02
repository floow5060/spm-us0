// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <wii/os/OSTime.h>

extern "C" {

extern const char lbl_1_rodata_13AB8[];
extern const f32 lbl_1_rodata_13AD8[];

enum { HOUR_HAND = 21, MINUTE_HAND = 25 };
enum { ZERO = 8, TURN = 2, BASE = 11, HOURS = 12 };

s32 fn_1_BF70(EvtEntry * script, bool isFirstCall);

s32 fn_1_BF70(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    OSCalendarTime time;
    OSTicksToCalendarTime(OSGetTime(), &time);
    f32 seconds = time.sec + time.min * 60 + time.hour * 3600;
    mapObjRotate(lbl_1_rodata_13AB8 + HOUR_HAND, lbl_1_rodata_13AD8[ZERO], lbl_1_rodata_13AD8[ZERO],
                 lbl_1_rodata_13AD8[TURN] * (-seconds / lbl_1_rodata_13AD8[BASE] / lbl_1_rodata_13AD8[BASE]) / lbl_1_rodata_13AD8[HOURS]);
    mapObjRotate(lbl_1_rodata_13AB8 + MINUTE_HAND, lbl_1_rodata_13AD8[ZERO], lbl_1_rodata_13AD8[ZERO],
                 lbl_1_rodata_13AD8[TURN] * (-seconds / lbl_1_rodata_13AD8[BASE]) / lbl_1_rodata_13AD8[BASE]);
    return EVT_RET_BLOCK_WEAK;
}

}
