// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_4AD24[];
void fn_1_5D330(s32 cameraId, void * param);
void fn_1_5D974(ArcadeLives * lives, ArcadeLifeIcon * icon, f32 delta);

void fn_1_5DDB4(ArcadeLives * lives, f32 delta);

void fn_1_5DDB4(ArcadeLives * lives, f32 delta)
{
    ArcadeLifeIcon * icon = lives->icons;
    for (s32 i = 0; i < 10; i++, icon++)
        fn_1_5D974(lives, icon, delta);

    dispEntry(CAM_ID_2D, 4, lbl_1_rodata_4AD24[12], fn_1_5D330, lives);
}

}
