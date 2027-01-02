// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/boo_game.h>
#include <spm/effdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_47A38[];
enum { ZERO = 0, START_Y = 26 };

EffEntry * fn_8024BDE0(s32 type, f32 x, f32 y, f32 z);
void fn_8024BEB8(EffEntry * entry, f32 x, f32 y, f32 z);

s32 fn_1_45DE8(EvtEntry * script, bool isFirstCall);

s32 fn_1_45DE8(EvtEntry * script, bool isFirstCall)
{
    if (lbl_1_bss_E6C == NULL)
        return EVT_RET_CONTINUE;
    if (isFirstCall)
        script->tempS[0] = (s32) fn_8024BDE0(0, lbl_1_rodata_47A38[ZERO], lbl_1_rodata_47A38[START_Y], lbl_1_rodata_47A38[ZERO]);

    BooGamePlayer * player = &lbl_1_bss_E6C->players[0];
    if (player->unknown_0x8 > lbl_1_rodata_47A38[ZERO])
    {
        fn_8024BEB8((EffEntry *) script->tempS[0], player->position.x, player->position.y, player->position.z);
        return EVT_RET_BLOCK_WEAK;
    }
    effSoftDelete((EffEntry *) script->tempS[0]);
    return EVT_RET_CONTINUE;
}

}
