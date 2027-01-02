// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/panel.h>
#include <spm/system.h>
#include <spm/icondrv.h>

extern "C" {

void fn_1_566A8(s32, void * param);

void fn_1_566A8(s32, void * param)
{
    PanelBonus * bonus = (PanelBonus *) param;
    Mtx34 transform, position, offset, rotation, flip;
    f32 correction = lbl_1_rodata_48BB8[PANEL_ZERO];
    s32 iconId = ICON_MEGA_STAR;
    if (bonus->type == 0)
        iconId = ICON_MUSHROOM;
    f32 angle = reviseAngle(bonus->angle);
    if (angle >= lbl_1_rodata_48BB8[36] && angle <= lbl_1_rodata_48BB8[49])
        correction = lbl_1_rodata_48BB8[PANEL_HALF_TURN];

    PSMTXTrans(offset, bonus->offset.x, bonus->offset.y, bonus->offset.z);
    PSMTXTrans(position, bonus->position.x, bonus->position.y, bonus->position.z);
    PSMTXRotRad(lbl_1_rodata_48BB8[PANEL_RADIANS] * angle, rotation, 'y');
    PSMTXRotRad(lbl_1_rodata_48BB8[PANEL_RADIANS] * correction, flip, 'y');
    PSMTXIdentity(transform);
    PSMTXConcat(flip, transform, transform);
    PSMTXConcat(offset, transform, transform);
    PSMTXConcat(rotation, transform, transform);
    PSMTXConcat(position, transform, transform);
    iconDispGxCol(transform, 0, iconId, (GXColor){255, 255, 255, 255});
}

}
