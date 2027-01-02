// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/gxsub.h>
#include <spm/memory.h>
#include <wii/tpl.h>
#include <rel/adventure.h>

extern "C" {

extern const f32 lbl_1_rodata_1C958[];

void fn_1_11CDC(s32 cameraId, void * param);

void fn_1_11CDC(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (lbl_1_bss_218->texture != NULL)
    {
        gxsubInit_Tpl((TPLHeader *) lbl_1_bss_218->texture->sp->data);
        Mtx34 mtx;
        PSMTXTrans(mtx, lbl_1_bss_218->textureX, lbl_1_rodata_1C958[7], lbl_1_rodata_1C958[0]);
        gxsubDrawTextureMtx(4, mtx, (GXColor) {255, 255, 255, 255});
    }
}

}
