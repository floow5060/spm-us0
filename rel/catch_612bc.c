// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>

extern "C" {

extern EvtScriptCode lbl_1_data_1687E0[];

void fn_1_612BC(s32 value);

void fn_1_612BC(s32 value)
{
    EvtEntry * entry = evtEntry(lbl_1_data_1687E0, 0, 0x20);
    entry->lw[0] = value;
}

}
