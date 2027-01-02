// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/guide.h>
#include <spm/fairy.h>
#include <spm/mario.h>

extern "C" {

// Entries 4 and 14 hold zero and unit scale.
extern const f32 lbl_1_rodata_1D548[];

s32 fn_1_149D4(EvtEntry * script, bool isFirstCall);

s32 fn_1_149D4(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    mario->scale.x = lbl_1_rodata_1D548[14];
    mario->scale.y = lbl_1_rodata_1D548[14];
    mario->scale.z = lbl_1_rodata_1D548[14];
    mario->pivotPoint.y = lbl_1_rodata_1D548[4];
    mario->axisRotation.z = lbl_1_rodata_1D548[4];
    GuideWork * guide = guideGetWork();
    if (guide != NULL)
    {
        guide->scale.x = lbl_1_rodata_1D548[14];
        guide->scale.y = lbl_1_rodata_1D548[14];
        guide->scale.z = lbl_1_rodata_1D548[14];
    }

    FairyEntry * fairy = fairyGetEntries();
    s32 count = fairyGetNum() + fairyGetNumExtra();
    for (s32 i = 0; i < count; i++, fairy++)
    {
        fairy->unknown_0x80.x = lbl_1_rodata_1D548[14];
        fairy->unknown_0x80.y = lbl_1_rodata_1D548[14];
        fairy->unknown_0x80.z = lbl_1_rodata_1D548[14];
        fairy->unknown_0x98.y = lbl_1_rodata_1D548[4];
        fairy->unknown_0x8c.z = lbl_1_rodata_1D548[4];
    }
    return EVT_RET_CONTINUE;
}

}
