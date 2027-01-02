// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

void fn_1_4D200(FallingObject * object);

void fn_1_4D200(FallingObject * object)
{
    if (object->velocityX >= lbl_1_rodata_484C8[ZERO])
        object->angle = reviseAngle(object->angle - lbl_1_rodata_484C8[SPIN_FACTOR] * (lbl_1_rodata_484C8[ROTATION_SPEED] * lbl_1_bss_E7C->delta));
    else
        object->angle = reviseAngle(object->angle + lbl_1_rodata_484C8[SPIN_FACTOR] * (lbl_1_rodata_484C8[ROTATION_SPEED] * lbl_1_bss_E7C->delta));

    object->position.x += object->velocityX * lbl_1_bss_E7C->delta;
    if (lbl_1_bss_E7C->delta > lbl_1_rodata_484C8[ZERO])
    {
        f32 previous = object->elapsed;
        object->elapsed += lbl_1_bss_E7C->delta;
        object->position.y += lbl_1_rodata_484C8[INITIAL_SPEED] * lbl_1_bss_E7C->delta + lbl_1_rodata_484C8[HALF_GRAVITY] *
                              (object->elapsed * object->elapsed - previous * previous);
    }
    if (fabsf(object->position.x) > lbl_1_rodata_484C8[X_LIMIT] ||
        object->position.y < lbl_1_rodata_484C8[BOTTOM] || object->position.y > lbl_1_rodata_484C8[TOP])
        object->flags |= 0x80000000;
}

}
