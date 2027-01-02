// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>
#include <spm/spmario_snd.h>

extern "C" {

extern const char lbl_1_rodata_30F8[]; // "SFX_EVT_PUREHEART_GET_MOJI1" at offset 754
EffEntry * fn_800ACE50(s32 type);
BOOL fn_800ACED0(EffEntry * entry);

s32 fn_1_1B20(EvtEntry * script, bool isFirstCall);

s32 fn_1_1B20(EvtEntry * script, bool isFirstCall)
{
    const char * name = lbl_1_rodata_30F8 + 741; // "pureheartget"
    if (isFirstCall)
    {
        EffEntry * entry = fn_800ACE50(0);
        effSetName(entry, name);
        spsndSFXOn(lbl_1_rodata_30F8 + 754);
        script->tempS[0] = 0;
    }
    EffEntry * entry = effNameToPtr(name);
    switch (script->tempS[0])
    {
        case 0:
            if (fn_800ACED0(entry))
                script->tempS[0]++;
            break;
        case 1:
            if (entry == NULL)
                return EVT_RET_CONTINUE;
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
