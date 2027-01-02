// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <spm/mobjdrv.h>

extern "C" {

extern const char lbl_1_rodata_C4BC[];
extern const f32 lbl_1_rodata_C4D4[];

s32 fn_1_804C(EvtEntry * script, bool isFirstCall);

s32 fn_1_804C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MobjEntry * block = mobjNameToPtrNoAssert(lbl_1_rodata_C4BC + 16); // b_00
    MobjEntry * other = mobjNameToPtrNoAssert(lbl_1_rodata_C4BC + 11); // b_01
    if (block && other)
    {
        if (camCheck3d(CAM_ID_3D))
        {
            if (fabsf(block->pos.x - other->pos.x) < lbl_1_rodata_C4D4[7] &&
                fabsf(block->pos.y - other->pos.y) < lbl_1_rodata_C4D4[7] &&
                fabsf(block->pos.z - other->pos.z) < lbl_1_rodata_C4D4[8])
                block->flag0 |= 8;
        }
        else
        {
            if (fabsf(block->pos.x - other->pos.x) < lbl_1_rodata_C4D4[7] &&
                fabsf(block->pos.y - other->pos.y) < lbl_1_rodata_C4D4[7])
                block->flag0 |= 8;
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

}
