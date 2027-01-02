// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/string.h>

extern "C" {

extern const char lbl_1_rodata_7630[];

enum { A2_YUKA_02 = 11, A3_YUKA_01 = 22, A3_YUKA_02 = 33, A3_YUKA_03 = 44 };

s32 fn_1_4AA4(EvtEntry * script, bool isFirstCall);

s32 fn_1_4AA4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 hit = 0;
    if (name != NULL)
    {
        if (strcmp(name, lbl_1_rodata_7630) == 0)
            hit = 1;
        if (strcmp(name, lbl_1_rodata_7630 + A2_YUKA_02) == 0)
            hit = 1;
        if (strcmp(name, lbl_1_rodata_7630 + A3_YUKA_01) == 0)
            hit = 1;
        if (strcmp(name, lbl_1_rodata_7630 + A3_YUKA_02) == 0)
            hit = 1;
        if (strcmp(name, lbl_1_rodata_7630 + A3_YUKA_03) == 0)
            hit = 1;
    }
    evtSetValue(script, args[1], hit);
    return EVT_RET_CONTINUE;
}

}
