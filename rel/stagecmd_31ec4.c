// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/framedrv.h>

extern "C" {

// Shared with the opening animation. Entries 2, 3 and 5 are 0, 1 and 15.
extern const f32 lbl_1_rodata_3B200[6];

s32 fn_1_31EC4(EvtEntry * script, bool isFirstCall);

s32 fn_1_31EC4(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    FrameEntry * frame = frameNameToPtr(name);
    if (isFirstCall)
    {
        script->tempS[0] = 0;
        script->tempS[1] = 0;
        script->tempS[2] = (s32) frame->size.x;
        script->tempS[3] = (s32) frame->size.y;
    }

    switch (script->tempS[0])
    {
        case 0:
            if (++script->tempS[1] < 15)
            {
                f32 scale = lbl_1_rodata_3B200[3] - script->tempS[1] / lbl_1_rodata_3B200[5];
                frame->size.x = script->tempS[2] * scale;
                frame->size.y = script->tempS[3] * scale;
            }
            else
            {
                frame->size.x = lbl_1_rodata_3B200[2];
                frame->size.y = lbl_1_rodata_3B200[2];
                script->tempS[0]++;
            }
            break;
        case 1:
            return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
