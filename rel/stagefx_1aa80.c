// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/guide.h>
#include <spm/fairy.h>
#include <spm/system.h>

extern "C" {

// The scale curve uses the 0.0f and 1.0f entries in the shared stage constants.
extern const f32 lbl_1_rodata_25F40[];

s32 fn_1_1AA80(EvtEntry * script, bool isFirstCall);

s32 fn_1_1AA80(EvtEntry * script, bool isFirstCall)
{
    s32 i;
    GuideWork * guide = guideGetWork();
    s32 count = fairyGetNum() + fairyGetNumExtra();
    if (isFirstCall)
        script->tempS[0] = 0;
    f32 scale = intplGetValue(INTPL_MODE_COS_IN_OUT, lbl_1_rodata_25F40[1], lbl_1_rodata_25F40[2],
                              script->tempS[0], 15);
    guide->scale = (Vec3) {scale, scale, scale};
    for (i = 0; i < count; i++)
    {
        FairyEntry * fairy = fairyIdToPtr(i);
        if (fairy != NULL)
            fairy->unknown_0x80 = (Vec3) {scale, scale, scale};
    }
    return ++script->tempS[0] > 15 ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

}
