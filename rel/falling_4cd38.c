// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling.h>
#include <spm/system.h>

extern "C" {

static inline void updateSpinningObject(FallingObject * object)
{
    object->angle = reviseAngle(object->angle + lbl_1_rodata_484C8[ROTATION_SPEED] * lbl_1_bss_E7C->delta);
    object->position.y -= object->fallSpeed * lbl_1_bss_E7C->delta;
    if (object->position.y < lbl_1_rodata_484C8[BOTTOM])
        object->flags |= 0x80000000;
}

void fn_1_4CD38(FallingObject * object);
void fn_1_4CDC8(FallingObject * object);
void fn_1_4CE58(FallingObject * object);
void fn_1_4CEE8(FallingObject * object);

void fn_1_4CD38(FallingObject * object)
{
    updateSpinningObject(object);
}

void fn_1_4CDC8(FallingObject * object)
{
    updateSpinningObject(object);
}

void fn_1_4CE58(FallingObject * object)
{
    updateSpinningObject(object);
}

void fn_1_4CEE8(FallingObject * object)
{
    updateSpinningObject(object);
}

}
