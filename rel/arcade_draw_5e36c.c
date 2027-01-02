// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>
#include <spm/icondrv.h>
#include <spm/spmario.h>

extern "C" {

extern const f32 lbl_1_rodata_4AD24[];
s32 fn_8007493C(Mtx34 mtx, s32 value, s32 digits, u32 flags, GXColor color, u32 iconFlags);

void fn_1_5E36C(Vec3 * position, s32 round);

void fn_1_5E36C(Vec3 * position, s32 round)
{
    Mtx34 translate, scale, rotate, transform;
    GXColor white = {255, 255, 255, 255};
    GXColor translucent = {255, 255, 255, 128};
    PSMTXTrans(translate, position->x, position->y, position->z);
    iconDispGxCol(translate, 0x10, ICON_UNK_SMALL_BLACK_ROUNDED_BOX, white);
    iconDispGxCol(translate, 0x10, ICON_UNK_SMALL_WHITE_ROUNDED_SQUARE, translucent);

    u16 labels[] = {
        ICON_ROUND_JP, ICON_ROUND_US, ICON_ROUND_US, ICON_ROUND_US,
        ICON_ROUND_US, ICON_ROUND_US, ICON_ROUND_US, ICON_ROUND_US
    };
    PSMTXTrans(translate, position->x - lbl_1_rodata_4AD24[19], lbl_1_rodata_4AD24[14] + position->y,
        lbl_1_rodata_4AD24[15] + position->z);
    PSMTXRotRad(lbl_1_rodata_4AD24[16], rotate, 'z');
    PSMTXConcat(translate, rotate, transform);
    iconDispGxCol(transform, 0x10, labels[gp->language], white);

    if (round < 10)
    {
        PSMTXTrans(translate, position->x, lbl_1_rodata_4AD24[18] + position->y, position->z);
        fn_8007493C(translate, round, 1, 0, white, 0x30000);
    }
    else if (round < 100)
    {
        PSMTXTrans(translate, lbl_1_rodata_4AD24[18] + position->x, lbl_1_rodata_4AD24[18] + position->y, position->z);
        fn_8007493C(translate, round, 2, 0, white, 0x30000);
    }
    else
    {
        PSMTXTrans(translate, lbl_1_rodata_4AD24[20] + position->x, lbl_1_rodata_4AD24[21] + position->y, position->z);
        PSMTXScale(scale, lbl_1_rodata_4AD24[22], lbl_1_rodata_4AD24[22], lbl_1_rodata_4AD24[9]);
        PSMTXConcat(translate, scale, translate);
        fn_8007493C(translate, round, 3, 0, white, 0x30000);
    }
}

}
