// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/spmario_snd.h>

extern "C" {

extern const char lbl_1_rodata_476C8[];
enum { FLAME_TURN = 435 }; // SFX_MINI_FLAME_TURN1

s32 fn_1_47148(EvtEntry * script, bool isFirstCall);

s32 fn_1_47148(EvtEntry * script, bool isFirstCall)
{
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    if (isFirstCall)
    {
        entry->state = 1;
        entry->flags &= ~2;
        spsndSFXOn_3D(lbl_1_rodata_476C8 + FLAME_TURN, &entry->position);
        return EVT_RET_BLOCK_WEAK;
    }
    return entry->turnState ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

}
