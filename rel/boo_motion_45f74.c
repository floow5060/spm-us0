// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

extern const f32 lbl_1_rodata_47A38[];

// Indices in the minigame's shared constants.
enum
{
    BOO_ZERO = 0,
    BOO_REVERSE = 6, // -1
    BOO_ONE = 12,
    BOO_DURATION = 16, // 10
    BOO_STEP = 19, // 0.1
    BOO_EXIT_RIGHT = 22, // 200
    BOO_LIMIT = 24, // 150
    BOO_LEFT = 47, // -150
    BOO_EXIT_LEFT = 48, // -200
    BOO_INNER_LEFT = 49, // -120
    BOO_INNER_LIMIT = 50 // 120
};

static inline void advanceBoo(BooGameEntry * entry)
{
    entry->position.x += entry->velocity.x * lbl_1_bss_E6C->timeStep;
    entry->position.y += entry->velocity.y * lbl_1_bss_E6C->timeStep;
}

static inline void updateBooDirection(BooGameEntry * entry)
{
    if (entry->velocity.x < lbl_1_rodata_47A38[BOO_ZERO] && entry->direction > 0)
        entry->direction *= lbl_1_rodata_47A38[BOO_REVERSE];
    if (entry->velocity.x > lbl_1_rodata_47A38[BOO_ZERO] && entry->direction < 0)
        entry->direction *= lbl_1_rodata_47A38[BOO_REVERSE];
}

static inline s32 moveBooWithinBounds(BooGameEntry * entry, s32 left, s32 limit)
{
    advanceBoo(entry);
    if (entry->position.x < lbl_1_rodata_47A38[left] && entry->velocity.x < lbl_1_rodata_47A38[BOO_ZERO])
        entry->velocity.x *= lbl_1_rodata_47A38[BOO_REVERSE];
    if (entry->position.x > lbl_1_rodata_47A38[limit] && entry->velocity.x > lbl_1_rodata_47A38[BOO_ZERO])
        entry->velocity.x *= lbl_1_rodata_47A38[BOO_REVERSE];
    if (entry->position.y < lbl_1_rodata_47A38[BOO_ZERO] && entry->velocity.y < lbl_1_rodata_47A38[BOO_ZERO])
        entry->velocity.y *= lbl_1_rodata_47A38[BOO_REVERSE];
    if (entry->position.y > lbl_1_rodata_47A38[limit] && entry->velocity.y > lbl_1_rodata_47A38[BOO_ZERO])
        entry->velocity.y *= lbl_1_rodata_47A38[BOO_REVERSE];
    updateBooDirection(entry);

    entry->elapsed += lbl_1_bss_E6C->timeStep;
    if (entry->elapsed >= entry->duration)
        entry->elapsed = entry->duration;
    if (entry->unknown_0xb4 <= lbl_1_rodata_47A38[BOO_ZERO])
    {
        entry->unknown_0xa8 = entry->unknown_0xac = entry->unknown_0xb0 =
            lbl_1_rodata_47A38[BOO_ONE] + entry->elapsed / entry->duration;
    }
    else
    {
        entry->unknown_0xb4 = entry->unknown_0xb8;
        entry->unknown_0xac = entry->unknown_0xa8;
        entry->unknown_0xb0 = lbl_1_rodata_47A38[BOO_ONE] + entry->elapsed / entry->duration;
    }
    if (entry->elapsed >= entry->duration)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_1_45F74(EvtEntry * script, bool isFirstCall);
s32 fn_1_462F8(EvtEntry * script, bool isFirstCall);
s32 fn_1_46518(EvtEntry * script, bool isFirstCall);
s32 fn_1_4689C(EvtEntry * script, bool isFirstCall);

s32 fn_1_45F74(EvtEntry * script, bool isFirstCall)
{
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    if (isFirstCall)
    {
        f32 progress = entry->unknown_0xa8 - lbl_1_rodata_47A38[BOO_ONE];
        entry->elapsed = progress * entry->duration;
        if (entry->elapsed >= entry->duration)
            return EVT_RET_CONTINUE;
    }
    return moveBooWithinBounds(entry, BOO_LEFT, BOO_LIMIT);
}

s32 fn_1_462F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    advanceBoo(entry);
    if (entry->position.x < lbl_1_rodata_47A38[BOO_EXIT_LEFT] && entry->velocity.x < lbl_1_rodata_47A38[BOO_ZERO])
        return EVT_RET_CONTINUE;
    if (entry->position.x > lbl_1_rodata_47A38[BOO_EXIT_RIGHT] && entry->velocity.x > lbl_1_rodata_47A38[BOO_ZERO])
        return EVT_RET_CONTINUE;
    updateBooDirection(entry);
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_1_46518(EvtEntry * script, bool isFirstCall)
{
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    if (isFirstCall)
    {
        entry->duration = lbl_1_rodata_47A38[BOO_DURATION];
        f32 progress = entry->unknown_0xa8 - lbl_1_rodata_47A38[BOO_ONE];
        entry->elapsed = progress * entry->duration;
        if (entry->elapsed >= entry->duration)
            return EVT_RET_CONTINUE;
    }
    return moveBooWithinBounds(entry, BOO_INNER_LEFT, BOO_INNER_LIMIT);
}

s32 fn_1_4689C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    entry->unknown_0xb4 = entry->unknown_0xb8;
    entry->unknown_0xac = entry->unknown_0xa8;
    entry->unknown_0xb0 = entry->unknown_0xa8 - lbl_1_rodata_47A38[BOO_STEP];
    if (entry->unknown_0xb0 < lbl_1_rodata_47A38[BOO_ONE])
        entry->unknown_0xb0 = lbl_1_rodata_47A38[BOO_ONE];
    return EVT_RET_CONTINUE;
}

}
