// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/animdrv.h>
#include <msl/stdio.h>
#include <spm/mapdrv.h>

extern "C" {

// The shared float pool supplies the pose frame (8.0f).
extern const f32 lbl_1_rodata_13AD8[];
s32 fn_1_D2F8();

s32 fn_1_BBA4(EvtEntry * script, bool isFirstCall);
s32 fn_1_BC04(EvtEntry * script, bool isFirstCall);

s32 fn_1_BBA4(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCEntry * npc = npcNameToPtr("manera");
    func_80043b90(npc->m_Anim.m_nPoseId);
    animPoseSetLocalTime(npc->m_Anim.m_nPoseId, lbl_1_rodata_13AD8[10]);
    npc->m_Anim.flags |= 0x20000000;
    return EVT_RET_CONTINUE;
}

static inline void showDigit(char * name, s32 place, s32 digit)
{
    sprintf(name, "money_%d_%02d", place, digit);
    mapGrpFlagOff(false, name, 1);
}

static inline void updateCounter(EvtEntry * script)
{
    s32 previous = script->tempS[0];
    s32 current = fn_1_D2F8();
    s32 step = current - previous;
    if (step != 0)
    {
        step /= 10;
        if (step == 0)
            step = current > previous ? 1 : -1;
    }
    script->tempS[0] += step;
}

s32 fn_1_BC04(EvtEntry * script, bool isFirstCall)
{
    char name[256];

    if (isFirstCall)
    {
        script->tempS[0] = fn_1_D2F8();
        script->tempS[1] = -1;
    }

    updateCounter(script);

    for (s32 place = 0; place < 7; place++)
    {
        for (s32 digit = 0; digit < 10; digit++)
        {
            sprintf(name, "money_%d_%02d", place + 1, digit);
            mapGrpFlagOn(false, name, 1);
        }
    }

    s32 value = script->tempS[0];
    s32 digits[7];
    digits[6] = value / 1000000;
    value %= 1000000;
    digits[5] = value / 100000;
    value %= 100000;
    digits[4] = value / 10000;
    value %= 10000;
    digits[3] = value / 1000;
    value %= 1000;
    digits[2] = value / 100;
    value %= 100;
    digits[1] = value / 10;
    value %= 10;
    digits[0] = value;
    if (evtGetValue(NULL, GF(11)))
    {
        showDigit(name, 7, digits[6]);
        showDigit(name, 6, digits[5]);
        showDigit(name, 5, digits[4]);
        showDigit(name, 4, digits[3]);
        showDigit(name, 3, digits[2]);
        showDigit(name, 2, digits[1]);
        showDigit(name, 1, digits[0]);
    }

    if (script->tempS[0] == fn_1_D2F8())
        evtSetValue(NULL, GF(10), 0);
    else
        evtSetValue(NULL, GF(10), 1);
    return EVT_RET_BLOCK_WEAK;
}

}
