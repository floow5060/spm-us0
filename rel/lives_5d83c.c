// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>

extern "C" {

extern const f32 lbl_1_rodata_4AD24[];
extern const f64 lbl_1_rodata_4AE20[];
void fn_1_5D5A0(ArcadeLives * lives, s32 count, s32 mode, s32 limit, s32 columns, Vec3 position);

void fn_1_5D83C(ArcadeLives * lives, s32 count, s32 mode, s32 limit, s32 columns);

void fn_1_5D83C(ArcadeLives * lives, s32 count, s32 mode, s32 limit, s32 columns)
{
    Vec3 position;
    if (lives->mode == 0)
    {
        Vec3 origin = {0.0f, 175.0f, 0.0f};
        origin.x = lbl_1_rodata_4AD24[4] - lbl_1_rodata_4AD24[3] * columns;
        position = origin;
    }
    else
    {
        Vec3 origin = {0.0f, 175.0f, 0.0f};
        f32 width = lbl_1_rodata_4AD24[3] * columns;
        origin.x = (f32) (lbl_1_rodata_4AE20[0] - width * lbl_1_rodata_4AD24[5]);
        position = origin;
    }
    fn_1_5D5A0(lives, count, mode, limit, columns, position);
}

}
