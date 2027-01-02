// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>
#include <spm/npcdrv.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

extern "C" {

extern const char lbl_1_rodata_2B34C[];
extern const f32 lbl_1_rodata_2B428[];
enum { TONO = 116, HEART_SOUND = 121 };
enum { ZERO = 0, OFFSET_Z = 14, OFFSET_Y = 29, OPAQUE = 30 };

EffEntry * fn_800950D8(s32 type, f32 x, f32 y, f32 z);
void fn_8009551C(EffEntry * entry, u32 alpha);

s32 fn_1_24A7C(EvtEntry * script, bool isFirstCall);

s32 fn_1_24A7C(EvtEntry * script, bool isFirstCall)
{
    EffEntry * heart;
    NPCEntry * npc = npcNameToPtr(lbl_1_rodata_2B34C + TONO);
    if (isFirstCall)
    {
        heart = fn_800950D8(5, npc->position.x, lbl_1_rodata_2B428[OFFSET_Y] + npc->position.y,
                            lbl_1_rodata_2B428[OFFSET_Z] + npc->position.z);
        fn_8009551C(heart, 0);
        script->tempS[0] = (s32) heart;
        script->tempS[1] = 0;
        script->tempS[2] = 0;
        script->tempS[3] = spsndSFXOn_3D(lbl_1_rodata_2B34C + HEART_SOUND, &npc->position);
    }

    heart = (EffEntry *) script->tempS[0];
    s32 & state = script->tempS[1];
    s32 & frames = script->tempS[2];
    switch (state)
    {
        case 0:
            fn_8009551C(heart, (u8) intplGetValue(INTPL_MODE_COS_IN_OUT,
                                                  lbl_1_rodata_2B428[ZERO], lbl_1_rodata_2B428[OPAQUE], frames, 30));
            if (++frames > 30)
            {
                frames = 0;
                state++;
            }
            break;
        case 1:
            if (++frames > 120)
            {
                state++;
                frames = 0;
            }
            break;
        case 2:
            fn_8009551C(heart, (u8) intplGetValue(INTPL_MODE_COS_IN_OUT,
                                                  lbl_1_rodata_2B428[OPAQUE], lbl_1_rodata_2B428[ZERO], frames, 30));
            if (++frames > 30)
            {
                effDelete(heart);
                func_8023b38c((u32) script->tempS[3], 1000);
                return EVT_RET_CONTINUE;
            }
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
