// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling_contact.h>
#include <spm/spmario_snd.h>

extern "C" {

void fn_1_4D544(FallingObject * object);

void fn_1_4D544(FallingObject * object)
{
    if (lbl_1_bss_E7C->itemCount < lbl_1_bss_E7C->itemLimit)
    {
        lbl_1_bss_E7C->itemTypes[lbl_1_bss_E7C->itemCount] = object->type;
        lbl_1_bss_E7C->itemTimers[lbl_1_bss_E7C->itemCount] = lbl_1_rodata_484C8[2];
        lbl_1_bss_E7C->itemCount++;
    }

    addPoints(object);
    spsndSFXOn(lbl_1_rodata_480B4 + 331);
    fn_1_612BC(50);
    object->flags |= 0x80000000;
}

}
