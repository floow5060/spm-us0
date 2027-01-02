// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/cart.h>
#include <spm/mario.h>
#include <msl/math.h>

extern "C" {

extern const f32 lbl_1_rodata_25F40[];
enum { ZERO = 1, RADIANS = 6, HALF_TURN = 18 };

static inline void rotateAxes(f32 angle)
{
    lbl_1_bss_2C8->axisY.x = lbl_1_rodata_25F40[ZERO];
    lbl_1_bss_2C8->axisY.y = (f32) cos(angle);
    lbl_1_bss_2C8->axisY.z = (f32) sin(angle);
    lbl_1_bss_2C8->axisZ.x = lbl_1_rodata_25F40[ZERO];
    lbl_1_bss_2C8->axisZ.y = -(f32) sin(angle);
    lbl_1_bss_2C8->axisZ.z = (f32) cos(angle);
}

s32 fn_1_195A8();

s32 fn_1_195A8()
{
    // US0 calls the getter here without using its return value.
    marioGetPtr();
    BOOL straight = true;
    BOOL onLoop = false;
    f32 start, end, center;
    if (lbl_1_rodata_25F40[9] <= lbl_1_bss_2C8->position.x && lbl_1_bss_2C8->position.x <= lbl_1_rodata_25F40[10])
    {
        start = lbl_1_rodata_25F40[9];
        end = lbl_1_rodata_25F40[10];
        center = lbl_1_rodata_25F40[11];
        onLoop = true;
    }
    else if (lbl_1_rodata_25F40[12] <= lbl_1_bss_2C8->position.x && lbl_1_bss_2C8->position.x <= lbl_1_rodata_25F40[13])
    {
        start = lbl_1_rodata_25F40[12];
        end = lbl_1_rodata_25F40[13];
        center = lbl_1_rodata_25F40[14];
        onLoop = true;
    }
    else if (lbl_1_rodata_25F40[15] <= lbl_1_bss_2C8->position.x && lbl_1_bss_2C8->position.x <= lbl_1_rodata_25F40[16])
    {
        start = lbl_1_rodata_25F40[15];
        end = lbl_1_rodata_25F40[16];
        center = lbl_1_rodata_25F40[17];
        onLoop = true;
    }

    if (onLoop)
    {
        straight = false;
        if (lbl_1_bss_2C8->position.x <= center)
        {
            f32 t = (lbl_1_bss_2C8->position.x - start) / (center - start);
            rotateAxes(lbl_1_rodata_25F40[RADIANS] * (lbl_1_rodata_25F40[HALF_TURN] * t));
        }
        else
        {
            f32 t = (lbl_1_bss_2C8->position.x - center) / (end - center);
            rotateAxes(lbl_1_rodata_25F40[RADIANS] * (lbl_1_rodata_25F40[HALF_TURN] * t + lbl_1_rodata_25F40[HALF_TURN]));
        }
    }
    else if (lbl_1_bss_2C8->position.x > lbl_1_rodata_25F40[19])
    {
        lbl_1_bss_2C8->axisY = (Vec3){0.0f, 1.0f, 0.0f};
        lbl_1_bss_2C8->axisZ = (Vec3){0.0f, 0.0f, 1.0f};
    }
    return straight;
}

}
