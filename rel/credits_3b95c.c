// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/credits.h>
#include <spm/spmario.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/gxsub.h>
#include <spm/memory.h>

extern "C" {

void fn_1_3B95C(s32 cameraId, void * param);

void fn_1_3B95C(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    GXColor colour = {255, 255, 255, 0};
    colour.a = (u8) lbl_1_bss_B40->alpha;
    Mtx34 mtx;
    PSMTXIdentity(mtx);
    gxsubInit_Tpl((TPLHeader *) lbl_1_bss_B40->imageFile->sp->data);
    gxsubDrawTextureMtx(lbl_1_bss_B40->imageIndex, mtx, colour);
}

}
