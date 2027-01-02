// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>

extern "C" {

// Animation names "ereve3_03" and "ereve4_03", with endpoints 1.0 and 0.0.
extern const char lbl_1_rodata_70DC[];
extern const f32 lbl_1_rodata_7168[];

s32 fn_1_4144(EvtEntry * script, bool isFirstCall);

s32 fn_1_4144(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    s32 direction = evtGetValue(script, args[1]);
    s32 duration;
    f32 start;
    switch (mode)
    {
        case 0:
            duration = 4000;
            if (direction)
            {
                f32 length = mapGetPlayDuration(lbl_1_rodata_70DC + 45);
                if (length >= duration + 500)
                    start = (length - (duration + 500)) / length;
                else
                    start = lbl_1_rodata_7168[0];
            }
            else
            {
                start = lbl_1_rodata_7168[1];
            }
            break;
        default:
            duration = 2000;
            if (direction)
            {
                start = lbl_1_rodata_7168[1];
            }
            else
            {
                f32 length = mapGetPlayDuration(lbl_1_rodata_70DC + 55);
                if (length >= duration + 500)
                    start = (length - (duration + 500)) / length;
                else
                    start = lbl_1_rodata_7168[0];
            }
            break;
    }
    evtSetFloat(script, args[2], start);
    evtSetValue(script, args[3], duration);
    evtSetValue(script, args[4], 500);
    return EVT_RET_CONTINUE;
}

}
