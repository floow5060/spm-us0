// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <msl/math.h>

extern "C" {

extern const char lbl_1_rodata_431C4[]; // "me"
// Frame divisor 20, motion scale 0.5 / 3.
extern const f32 lbl_1_rodata_431D8[];

s32 fn_1_34CB0(EvtEntry * script, bool isFirstCall);

s32 fn_1_34CB0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, lbl_1_rodata_431C4);
    if (npc != NULL)
    {
        f32 phase = gp->frameCounter / lbl_1_rodata_431D8[0];
        f32 wave = sinf(phase);
        npc->position.y += wave * lbl_1_rodata_431D8[1] / lbl_1_rodata_431D8[2];
    }
    return EVT_RET_CONTINUE;
}

}
