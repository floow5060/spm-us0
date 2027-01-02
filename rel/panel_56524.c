// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/panel.h>
#include <spm/system.h>
#include <spm/icondrv.h>

extern "C" {

extern s32 lbl_1_data_162050[];

void fn_1_56524(s32, void * param);

void fn_1_56524(s32, void * param)
{
    PanelCard * card = (PanelCard *) param;
    Mtx34 transform, position, offset, rotation;
    u16 flags = 0;
    s32 iconId = lbl_1_data_162050[card->face];
    if (lbl_1_bss_E8C->selected == card->id)
        flags |= 0x800;
    if (card->flags & 2)
        flags |= 0x800;
    f32 angle = reviseAngle(card->angle);
    if (angle >= lbl_1_rodata_48BB8[36] && angle <= lbl_1_rodata_48BB8[49])
    {
        iconId = ICON_FORGET_ME_NOT_CARD_BACK;
        angle -= lbl_1_rodata_48BB8[PANEL_HALF_TURN];
    }
    PSMTXTrans(offset, card->offset.x, card->offset.y, card->offset.z);
    PSMTXTrans(position, card->position.x, card->position.y, card->position.z);
    PSMTXRotRad(lbl_1_rodata_48BB8[PANEL_RADIANS] * angle, rotation, 'y');
    PSMTXIdentity(transform);
    PSMTXConcat(rotation, transform, transform);
    PSMTXConcat(offset, transform, transform);
    PSMTXConcat(position, transform, transform);
    iconDispGxCol(transform, flags, (u16) iconId, (GXColor){255, 255, 255, 255});
}

}
