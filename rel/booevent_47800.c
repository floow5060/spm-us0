// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_47A38[];
enum { HALF = 9, ONE = 12, DURATION = 16 };

EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
EffEntry * fn_8024BDE0(s32 type, f32 x, f32 y, f32 z);

s32 fn_1_47800(EvtEntry * script, bool isFirstCall);
s32 fn_1_47A08(EvtEntry * script, bool isFirstCall);

s32 fn_1_47800(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    BooGameEntry * other = lbl_1_bss_E6C->entries;
    for (s32 i = 0; i < 500; i++, other++)
    {
        if (other->id <= 0 || other->state == 0 || other->state == 5)
            continue;
        if (other->type == 5 || other->type == 6 || other == entry || (other->flags & 0x22))
            continue;

        BooGameType * type = &lbl_1_data_160678[other->type];
        other->state = 5;
        other->playerIndex = entry->playerIndex;
        EvtEntry * child = evtEntry(type->script5, 0, 0x20);
        child->tempS[0] = other->id;
        if (other->scriptId)
            evtDeleteID(other->scriptId);
        other->scriptId = child->id;

        Vec3 pos = other->position;
        pos.y += lbl_1_rodata_47A38[HALF] * type->height;
        fn_800C7B40(4, pos.x, pos.y, pos.z, lbl_1_rodata_47A38[ONE]);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_1_47A08(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    BooGamePlayer * player = &lbl_1_bss_E6C->players[entry->playerIndex];
    player->unknown_0x8 = lbl_1_rodata_47A38[DURATION];
    fn_8024BDE0(0, player->position.x, player->position.y, player->position.z);
    return EVT_RET_CONTINUE;
}

}
