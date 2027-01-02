// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/mario.h>
#include <spm/effdrv.h>
#include <spm/spmario_snd.h>
#include <wii/os/OSTime.h>

extern "C" {

extern const char lbl_1_rodata_1C860[];
extern const f32 lbl_1_rodata_1C958[];

enum
{
    GUIDE = 4, GUIDE_EFFECT = 10, MARI = 20, HEART = 25, HEART_SOUND = 31,
    ZERO = 0, ONE = 1, CURVATURE = 2, DURATION = 3
};

EffEntry * fn_80097620(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_80097784(EffEntry * entry, s32 evtId, const char * name);
EffEntry * fn_800986AC(s32 type, f32 x, f32 y, f32 z);

s32 fn_1_118EC(EvtEntry * script, bool isFirstCall);
s32 fn_1_11948(EvtEntry * script, bool isFirstCall);

s32 fn_1_118EC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EffEntry * sweat = fn_80097620(1, lbl_1_rodata_1C958[ZERO], lbl_1_rodata_1C958[ZERO],
                                    lbl_1_rodata_1C958[ZERO], lbl_1_rodata_1C958[ONE]);
    fn_80097784(sweat, script->id, lbl_1_rodata_1C860); // kmr
    return EVT_RET_CONTINUE;
}

s32 fn_1_11948(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCEntry * guide = npcNameToPtr(lbl_1_rodata_1C860 + GUIDE);
    EffEntry * effect = fn_800986AC(0, guide->position.x, guide->position.y, guide->position.z);
    effSetName(effect, lbl_1_rodata_1C860 + GUIDE_EFFECT);
    return EVT_RET_CONTINUE;
}

}
