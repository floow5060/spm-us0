// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>
#include <spm/icondrv.h>
#include <spm/spmario.h>

extern "C" {

extern const f32 lbl_1_rodata_4AD24[];
s32 fn_8007493C(Mtx34 mtx, s32 value, s32 digits, u32 flags, GXColor color, u32 iconFlags);

void fn_1_5E198(s32, void * param);

void fn_1_5E198(s32, void * param)
{
    ArcadeScore * counter = (ArcadeScore *) param;
    Mtx34 translate, rotate, transform;
    GXColor white = {255, 255, 255, 255};
    GXColor translucent = {255, 255, 255, 128};
    PSMTXTrans(translate, counter->position.x, counter->position.y, counter->position.z);
    iconDispGxCol(translate, 0x10, ICON_UNK_BLACK_ROUNDED_BOX, white);
    iconDispGxCol(translate, 0x10, ICON_UNK_WHITE_ROUNDED_SQUARE2, translucent);

    u16 labels[] = {
        ICON_POINTS_JP, ICON_POINTS_US, ICON_POINTS_US, ICON_POINTS_US,
        ICON_POINTS_US, ICON_POINTS_US, ICON_POINTS_US, ICON_POINTS_US
    };
    PSMTXTrans(translate, counter->position.x - lbl_1_rodata_4AD24[13], lbl_1_rodata_4AD24[14] + counter->position.y,
        lbl_1_rodata_4AD24[15] + counter->position.z);
    PSMTXRotRad(lbl_1_rodata_4AD24[16], rotate, 'z');
    PSMTXConcat(translate, rotate, transform);
    iconDispGxCol(transform, 0x10, labels[gp->language], white);

    PSMTXTrans(translate, lbl_1_rodata_4AD24[17] + counter->position.x, lbl_1_rodata_4AD24[18] + counter->position.y,
        counter->position.z);
    fn_8007493C(translate, counter->displayedScore, 7, 3, white, 0x40000);
}

}
