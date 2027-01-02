// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/system.h>

extern "C" {

// "buka1", "buka2", "gn3_01.c" and "0" in the shared string table.
extern const char lbl_1_rodata_24D14[];
enum { BUKA_1 = 0, BUKA_2 = 6, FILE_NAME = 12, ASSERTION = 21 };

s32 fn_1_18724(EvtEntry * script, bool isFirstCall);
s32 fn_1_187D4(EvtEntry * script, bool isFirstCall);

s32 fn_1_18724(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = NULL;
    switch (evtGetValue(NULL, GSW(354)))
    {
        case 1:
            name = lbl_1_rodata_24D14 + BUKA_1;
            break;
        case 2:
            name = lbl_1_rodata_24D14 + BUKA_2;
            break;
        default:
            __assert(lbl_1_rodata_24D14 + FILE_NAME, 441, lbl_1_rodata_24D14 + ASSERTION);
    }
    evtSetValue(script, args[0], (s32) name);
    return EVT_RET_CONTINUE;
}

s32 fn_1_187D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = NULL;
    switch (evtGetValue(NULL, GSW(354)))
    {
        case 1:
            name = lbl_1_rodata_24D14 + BUKA_2;
            break;
        case 2:
            name = lbl_1_rodata_24D14 + BUKA_1;
            break;
        default:
            __assert(lbl_1_rodata_24D14 + FILE_NAME, 464, lbl_1_rodata_24D14 + ASSERTION);
    }
    evtSetValue(script, args[0], (s32) name);
    return EVT_RET_CONTINUE;
}

}
