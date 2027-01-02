// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <msl/math.h>

extern "C" {

extern const char lbl_1_rodata_43EB8[];
// The stage supplies a frame divisor of 20 and a motion scale of 0.5 / 3.
extern const f32 lbl_1_rodata_43F78[];
enum { BOOK_NAME = 7 }; // "book" in the ls4_12.c string pool

s32 fn_1_36808(EvtEntry * script, bool isFirstCall);

s32 fn_1_36808(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCEntry * book = npcNameToPtr_NoAssert(lbl_1_rodata_43EB8 + BOOK_NAME);
    if (book != NULL)
    {
        f32 phase = gp->frameCounter / lbl_1_rodata_43F78[14];
        f32 wave = sinf(phase);
        book->position.y += wave * lbl_1_rodata_43F78[15] / lbl_1_rodata_43F78[16];
    }
    return EVT_RET_BLOCK_WEAK;
}

}
