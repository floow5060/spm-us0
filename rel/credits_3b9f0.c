// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/credits.h>
#include <spm/spmario.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/system.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <spm/memory.h>
#include <wii/tpl.h>

extern "C" {

// Shared credits constants for transparent and opaque alpha (2, 19) and draw order (20).
extern const f32 lbl_1_rodata_45800[];
void fn_1_3B95C(s32 cameraId, void * param);

static inline s32 imageElapsed(s32 duration)
{
    s32 elapsed = (s32) OSTicksToMilliseconds(gp->time - lbl_1_bss_B40->imageStart);
    if (elapsed > duration)
        elapsed = duration;
    return elapsed;
}

s32 fn_1_3B9F0(EvtEntry * script, bool isFirstCall);

s32 fn_1_3B9F0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    if (isFirstCall)
    {
        lbl_1_bss_B40->imageIndex = 0;
        lbl_1_bss_B40->imageStart = gp->time;
        lbl_1_bss_B40->imageState = 0;
        lbl_1_bss_B40->alpha = 0;
    }

    s32 elapsed;
    switch (lbl_1_bss_B40->imageState)
    {
        case 0:
            if (OSTicksToMilliseconds(gp->time - lbl_1_bss_B40->imageStart) > 5000)
            {
                lbl_1_bss_B40->imageIndex = 0;
                lbl_1_bss_B40->imageStart = gp->time;
                lbl_1_bss_B40->imageState++;
            }
            break;
        case 1:
            elapsed = imageElapsed(1500);
            lbl_1_bss_B40->alpha = (s32) intplGetValue(INTPL_MODE_COS_IN_OUT, lbl_1_rodata_45800[2],
                                                       lbl_1_rodata_45800[19], elapsed, 1500);
            if (elapsed >= 1500)
            {
                lbl_1_bss_B40->imageStart = gp->time;
                lbl_1_bss_B40->imageState++;
            }
            break;
        case 2:
            if (imageElapsed(3000) >= 3000)
            {
                lbl_1_bss_B40->imageStart = gp->time;
                lbl_1_bss_B40->imageState++;
            }
            break;
        case 3:
            elapsed = imageElapsed(1500);
            lbl_1_bss_B40->alpha = (s32) intplGetValue(INTPL_MODE_COS_IN_OUT, lbl_1_rodata_45800[19],
                                                       lbl_1_rodata_45800[2], elapsed, 1500);
            if (elapsed >= 1500)
            {
                lbl_1_bss_B40->imageStart = gp->time;
                lbl_1_bss_B40->imageState++;
            }
            break;
        case 4:
            if (imageElapsed(1000) >= 1000)
            {
                lbl_1_bss_B40->imageIndex++;
                FileEntry * file = lbl_1_bss_B40->imageFile;
                TPLHeader * tpl = (TPLHeader *) file->sp->data;
                if (lbl_1_bss_B40->imageIndex < tpl->imageCount)
                {
                    lbl_1_bss_B40->imageStart = gp->time;
                    lbl_1_bss_B40->imageState = 1;
                }
                else
                {
                    fileFree(file);
                    return EVT_RET_CONTINUE;
                }
            }
            break;
    }
    dispEntry(CAM_ID_2D, 4, lbl_1_rodata_45800[20], fn_1_3B95C, NULL);
    return EVT_RET_BLOCK_WEAK;
}

}
