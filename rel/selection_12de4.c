// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <rel/adventure.h>

extern "C" {

extern const char lbl_1_rodata_1C860[];

enum
{
    KMR_ADV = 63, PEACH_ADV = 92
};

static inline void setBrightness(const char * name, s32 value)
{
    NPCEntry * npc = npcNameToPtr(name);
    npc->m_Anim.color.r = (u8) value;
    npc->m_Anim.color.g = (u8) value;
    npc->m_Anim.color.b = (u8) value;
}

static inline s32 fadedInLevel()
{
    s32 value = lbl_1_bss_218->brightness;
    return value > 255 ? 255 : value;
}

static inline s32 fadedOutLevel()
{
    s32 value = lbl_1_bss_218->brightness;
    return value < 100 ? 100 : value;
}

s32 fn_1_12DE4(EvtEntry * script, bool isFirstCall);
s32 fn_1_12FB4(EvtEntry * script, bool isFirstCall);

s32 fn_1_12DE4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 target = evtGetValue(script, args[0]);
    s32 brighten = evtGetValue(script, args[1]);
    if (brighten)
    {
        lbl_1_bss_218->brightness += 16;
        if (target == 0 || target == 1)
            setBrightness(lbl_1_rodata_1C860 + PEACH_ADV, fadedInLevel());
        if (target == 0 || target == 2)
            setBrightness(lbl_1_rodata_1C860 + KMR_ADV, fadedInLevel());
        if (lbl_1_bss_218->brightness > 255)
        {
            lbl_1_bss_218->brightness = 255;
            return EVT_RET_CONTINUE;
        }
    }
    else
    {
        lbl_1_bss_218->brightness -= 16;
        if (target == 0 || target == 1)
            setBrightness(lbl_1_rodata_1C860 + PEACH_ADV, fadedOutLevel());
        if (target == 0 || target == 2)
            setBrightness(lbl_1_rodata_1C860 + KMR_ADV, fadedOutLevel());
        if (lbl_1_bss_218->brightness < 100)
        {
            lbl_1_bss_218->brightness = 100;
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_1_12FB4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    lbl_1_bss_218->textureX = evtGetFloat(script, args[0]);
    return EVT_RET_CONTINUE;
}

}
