// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>

extern "C" {

EffEntry * fn_800A51B0(s32 type, s32 duration, f32 x, f32 y, f32 z, f32 scale);

// Upper and lower bounds followed by the two step sizes.
static const f32 lbl_1_rodata_19590[] = {1.0f, 0.0f, 0.05f, 0.01f};

s32 fn_1_10088(EvtEntry * script, bool isFirstCall);

s32 fn_1_10088(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = (f32) evtGetValue(script, args[0]);
    f32 y = (f32) evtGetValue(script, args[1]);
    f32 z = (f32) evtGetValue(script, args[2]);
    if (isFirstCall)
    {
        EffEntry * fire = fn_800A51B0(0, 0, x, y, z, lbl_1_rodata_19590[0]);
        script->tempS[0] = (s32) fire;
        script->tempS[1] = 0;
        script->tempS[2] = 240;
        script->tempF[3] = lbl_1_rodata_19590[1];
    }

    switch (script->tempS[1])
    {
        case 0:
            script->tempF[3] += lbl_1_rodata_19590[2];
            if (script->tempF[3] > lbl_1_rodata_19590[0])
            {
                script->tempF[3] = lbl_1_rodata_19590[0];
                script->tempS[1]++;
            }
            break;
        case 1:
            if (--script->tempS[2] < 0)
                script->tempS[1]++;
            break;
        case 2:
            script->tempF[3] -= lbl_1_rodata_19590[3];
            if (script->tempF[3] < lbl_1_rodata_19590[1])
            {
                effSoftDelete((EffEntry *) script->tempS[0]);
                return EVT_RET_CONTINUE;
            }
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
