// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <spm/fontmgr.h>
#include <spm/windowdrv.h>
#include <spm/icondrv.h>
#include <msl/stdio.h>

extern "C" {

extern const char lbl_1_rodata_476C8[];
extern const f32 lbl_1_rodata_47A38[];

void fn_1_49154(s32 cameraId, void * param);

void fn_1_49154(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    // Five fixed strings in the US0 pool, each under 42 bytes with no format directives.
    char lines[5][256];
    sprintf(lines[0], lbl_1_rodata_476C8 + 474);
    sprintf(lines[1], lbl_1_rodata_476C8 + 506);
    sprintf(lines[2], lbl_1_rodata_476C8 + 531);
    sprintf(lines[3], lbl_1_rodata_476C8 + 572);
    sprintf(lines[4], lbl_1_rodata_476C8 + 579);

    windowDispGX_System(3, 255, lbl_1_rodata_47A38[63], lbl_1_rodata_47A38[24], lbl_1_rodata_47A38[64], lbl_1_rodata_47A38[23]);
    FontDrawStart();
    FontDrawColor((GXColor){255, 255, 255, 255});
    for (s32 i = 0; i < 5; i++)
    {
        u16 outlines;
        u16 width = FontGetMessageWidthLine(lines[i], &outlines);
        s32 y = 95 - i * 27;
        if (i >= 3)
            y -= 27;
        FontDrawString((f32) (-width / 2), (f32) y, lines[i]);
    }

    Mtx34 cursor;
    if (lbl_1_bss_E6C->selection == 0)
        PSMTXTrans(cursor, lbl_1_rodata_47A38[65], lbl_1_rodata_47A38[66], lbl_1_rodata_47A38[0]);
    else
        PSMTXTrans(cursor, lbl_1_rodata_47A38[65], lbl_1_rodata_47A38[67], lbl_1_rodata_47A38[0]);
    iconDispGxCol(cursor, 4, 179, (GXColor){255, 255, 255, 255});
}

}
