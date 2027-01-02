// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/panel.h>
#include <spm/icondrv.h>

extern "C" {

void fn_1_56828(s32, void *);

void fn_1_56828(s32, void *)
{
    Mtx34 transform;
    PSMTXTrans(transform, lbl_1_bss_E8C->cursor.x, lbl_1_bss_E8C->cursor.y - lbl_1_rodata_48BB8[8], lbl_1_bss_E8C->cursor.z);
    iconDispGxCol(transform, 0x10, ICON_MANSION_PATROL_CROSSHAIR, (GXColor){255, 255, 255, 255});
}

}
