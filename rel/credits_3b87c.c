// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/credits.h>
#include <spm/spmario.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/system.h>

extern "C" {

void fn_801A2284();
void fn_801A2168(u16 language);
extern const char lbl_1_rodata_45780[];

s32 fn_1_3B87C(EvtEntry * script, bool isFirstCall);
s32 fn_1_3B8DC(EvtEntry * script, bool isFirstCall);

s32 fn_1_3B87C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (lbl_1_bss_B40->changedLanguage)
    {
        gp->language = 0;
        fn_801A2284();
        fn_801A2168((u16) gp->language);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_1_3B8DC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    // The path format is "%s/ending.tpl" in the credits string table.
    if (!fileAsyncf(FILETYPE_TPL, NULL, lbl_1_rodata_45780 + 114, getSpmarioDVDRoot()))
        return EVT_RET_BLOCK_WEAK;
    lbl_1_bss_B40->imageFile = fileAllocf(FILETYPE_TPL, lbl_1_rodata_45780 + 114, getSpmarioDVDRoot());
    return EVT_RET_CONTINUE;
}

}
