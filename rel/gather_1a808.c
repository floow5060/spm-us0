// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/guide.h>
#include <spm/fairy.h>
#include <spm/system.h>
#include <rel/gather_pixls.h>

extern "C" {

// The vertical movement starts halfway through the interpolation.
extern const f32 lbl_1_rodata_25F40[];

s32 fn_1_1A808(EvtEntry * script, bool isFirstCall);

s32 fn_1_1A808(EvtEntry * script, bool isFirstCall)
{
    s32 i;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    GuideWork * guide = guideGetWork();
    s32 count = fairyGetNum() + fairyGetNumExtra();
    if (isFirstCall)
    {
        guide->moveStart = guide->pos;
        for (i = 0; i < count; i++)
        {
            FairyEntry * fairy = fairyIdToPtr(i);
            if (fairy != NULL)
                fairy->moveStart = fairy->position;
        }
        script->tempS[0] = 0;
    }

    f32 t = intplGetValue(INTPL_MODE_COS_IN_OUT, lbl_1_rodata_25F40[1], lbl_1_rodata_25F40[2],
                          script->tempS[0], 30);
    f32 halfway = lbl_1_rodata_25F40[33];
    f32 vertical = t < halfway ? lbl_1_rodata_25F40[1] : (t - halfway) / halfway;
    f32 scale = lbl_1_rodata_25F40[2] - t;
    moveToGatherPoint(guide->pos, guide->moveStart, x, y, z, t, vertical);
    guide->scale = (Vec3) {scale, scale, scale};

    for (i = 0; i < count; i++)
    {
        FairyEntry * fairy = fairyIdToPtr(i);
        if (fairy != NULL)
        {
            moveToGatherPoint(fairy->position, fairy->moveStart, x, y, z, t, vertical);
            fairy->unknown_0x80 = (Vec3) {scale, scale, scale};
        }
    }
    return ++script->tempS[0] > 30 ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

}
