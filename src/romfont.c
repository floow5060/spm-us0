/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/romfont.h>
#include <spm/spmario.h>
#include <wii/os/OSFont.h>

extern "C" {

extern const char ** lbl_803EAB30[8];
void fn_801A6978();

static RomfontWork work;
static RomfontWork * wp = &work;

const char * fn_801A68B8(s32 id);

const char * fn_801A68B8(s32 id)
{
    if (wp->useSJIS && gp->language == 0)
        return lbl_803EAB30[1][id];
    return lbl_803EAB30[gp->language][id];
}

void romFontInit()
{
    wp->entries = NULL;
    wp->entryCount = 0;
    // The SDK returns u16. The project OSFont header currently declares s32.
    u16 encoding = (u16) OSGetFontEncode();
    if (encoding == 1)
        wp->useSJIS = 0;
    else
        wp->useSJIS = 1;
    fn_801A6978();
}

// NOT_DECOMPILED fn_801A6978

// NOT_DECOMPILED romFontPrintGX

// NOT_DECOMPILED romFontGetWidth

}
