// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_door.h>
#include <msl/string.h>

extern "C" {

extern const char lbl_1_rodata_30F8[];
extern DoorDesc lbl_1_data_40A0[4];

s32 fn_1_2E0(EvtEntry * script, bool isFirstCall);

s32 fn_1_2E0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char ** names = (const char **) evtGetValue(script, args[0]);
    DoorDesc * door = lbl_1_data_40A0;
    for (u32 i = 0; i < sizeof(lbl_1_data_40A0) / sizeof(lbl_1_data_40A0[0]); i++, door++)
    {
        if (strcmp(door->name, lbl_1_rodata_30F8) == 0) // ie_02_doa
        {
            door->npcNameList = names;
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_CONTINUE;
}

}
