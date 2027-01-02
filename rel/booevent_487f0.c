// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

extern const f32 lbl_1_rodata_47A38[];
extern const f64 lbl_1_rodata_47B48[];

enum
{
    ZERO = 0, LEFT = 6, HALF = 9, RIGHT = 12, TIME_SCALE = 41,
    EXIT_SPEED = 50, HEIGHT_SCALE = 58
};

s32 fn_1_487F0(EvtEntry * script, bool isFirstCall);
s32 fn_1_48A4C(EvtEntry * script, bool isFirstCall);
s32 fn_1_48C1C(EvtEntry * script, bool isFirstCall);

s32 fn_1_487F0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    if (entry->unknown_0x04 > 0)
    {
        BooGameEntry * linked = findBooGameEntry(entry->unknown_0x04);
        if (linked && linked->state != 5)
        {
            BooGameType * type = &lbl_1_data_160678[linked->type];
            linked->state = 2;
            linked->flags |= 2;
            EvtEntry * child = evtEntry(type->defaultScript, 0, 0x20);
            child->tempS[0] = linked->id;
            if (linked->scriptId)
                evtDeleteID(linked->scriptId);
            linked->scriptId = child->id;
            linked->turnState = 0;
            linked->turnAngle = lbl_1_rodata_47A38[ZERO];
        }
        entry->unknown_0x04 = 0;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_1_48A4C(EvtEntry * script, bool isFirstCall)
{
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    f32 & elapsed = script->tempF[4];
    f32 & duration = script->tempF[5];
    f32 & startY = script->tempF[6];
    if (isFirstCall)
    {
        entry->unknown_0xc4 = 0;
        if (entry->position.y <= lbl_1_rodata_47A38[ZERO])
        {
            entry->position.y = lbl_1_rodata_47A38[ZERO];
            return EVT_RET_CONTINUE;
        }
        startY = entry->position.y;
        elapsed = lbl_1_rodata_47A38[ZERO];
        duration = lbl_1_rodata_47A38[HALF] * (lbl_1_rodata_47A38[HEIGHT_SCALE] * entry->position.y);
    }

    elapsed += lbl_1_bss_E6C->timeStep;
    entry->position.y = intplGetValue(INTPL_MODE_CUBIC_IN, startY, lbl_1_rodata_47A38[ZERO],
                                     (s32) (lbl_1_rodata_47A38[TIME_SCALE] * elapsed),
                                     (s32) (lbl_1_rodata_47A38[TIME_SCALE] * duration));
    if (entry->position.y <= lbl_1_rodata_47A38[ZERO])
    {
        entry->position.y = lbl_1_rodata_47A38[ZERO];
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_1_48C1C(EvtEntry * script, bool isFirstCall)
{
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    f32 & direction = script->tempF[4];
    if (isFirstCall)
    {
        if (entry->position.x <= lbl_1_rodata_47A38[ZERO])
        {
            direction = lbl_1_rodata_47A38[LEFT];
            entry->direction = -1;
        }
        else
        {
            direction = lbl_1_rodata_47A38[RIGHT];
            entry->direction = 1;
        }
    }

    f32 step = lbl_1_rodata_47A38[EXIT_SPEED] * lbl_1_bss_E6C->timeStep;
    entry->position.x += step * direction;
    if (fabs(entry->position.x) >= lbl_1_rodata_47B48[7]) // 400 units from the centre
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

}
