// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>

extern "C" {

extern const char lbl_1_rodata_30F8[]; // "yogensyo" at offset 885

s32 fn_1_2DC0(EvtEntry * script, bool isFirstCall);
s32 fn_1_2DFC(EvtEntry * script, bool isFirstCall);

s32 fn_1_2DC0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCEntry * npc = npcNameToPtr(lbl_1_rodata_30F8 + 885);
    npc->flag8 &= ~0x40000000;
    return EVT_RET_CONTINUE;
}

s32 fn_1_2DFC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCEntry * npc = npcNameToPtr(lbl_1_rodata_30F8 + 885);
    npc->flag8 |= 0x40000000;
    return EVT_RET_CONTINUE;
}

}
