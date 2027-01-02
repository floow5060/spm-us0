// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

extern const char lbl_1_rodata_30F8[];

// Offsets in the shared mac_02.c string table
enum
{
    MAC_DOOR_STG1 = 451, MAC_DOOR_STG1_01 = 465,
    MAC_DOOR_STG2 = 482, MAC_DOOR_STG2_01 = 496,
    MAC_DOOR_STG3 = 513, MAC_DOOR_STG3_01 = 527,
    MAC_DOOR_STG4 = 544, MAC_DOOR_STG4_01 = 558,
    MAC_DOOR_STG5 = 575, MAC_DOOR_STG5_01 = 589,
    MAC_DOOR_STG6 = 606, MAC_DOOR_STG6_01 = 620,
    MAC_DOOR_STG7 = 637, MAC_DOOR_STG7_01 = 651
};

s32 fn_1_122C(EvtEntry * script, bool isFirstCall);
s32 fn_1_1384(EvtEntry * script, bool isFirstCall);

s32 fn_1_122C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    s32 available = 0;
    switch (index)
    {
        case 0:
            if (evtGetValue(NULL, GSW(0)) >= 54)
                available = 1;
            break;
        case 1:
            if (evtGetValue(NULL, GSW(0)) >= 96)
                available = 1;
            break;
        case 2:
            if (evtGetValue(NULL, GSW(0)) >= 126)
                available = 1;
            break;
        case 3:
            if (evtGetValue(NULL, GSW(0)) >= 174)
                available = 1;
            break;
        case 4:
            if (evtGetValue(NULL, GSW(0)) >= 221)
                available = 1;
            break;
        case 5:
            if (evtGetValue(NULL, GSW(0)) >= 287)
                available = 1;
            break;
        case 6:
            if (evtGetValue(NULL, GSW(0)) >= 354)
                available = 1;
            break;
    }
    evtSetValue(script, args[1], available);
    return EVT_RET_CONTINUE;
}

s32 fn_1_1384(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    const char * name = NULL;
    const char * variant = NULL;
    switch (index)
    {
        case 0:
            name = lbl_1_rodata_30F8 + MAC_DOOR_STG1;
            variant = lbl_1_rodata_30F8 + MAC_DOOR_STG1_01;
            break;
        case 1:
            name = lbl_1_rodata_30F8 + MAC_DOOR_STG2;
            variant = lbl_1_rodata_30F8 + MAC_DOOR_STG2_01;
            break;
        case 2:
            name = lbl_1_rodata_30F8 + MAC_DOOR_STG3;
            variant = lbl_1_rodata_30F8 + MAC_DOOR_STG3_01;
            break;
        case 3:
            name = lbl_1_rodata_30F8 + MAC_DOOR_STG4;
            variant = lbl_1_rodata_30F8 + MAC_DOOR_STG4_01;
            break;
        case 4:
            name = lbl_1_rodata_30F8 + MAC_DOOR_STG5;
            variant = lbl_1_rodata_30F8 + MAC_DOOR_STG5_01;
            break;
        case 5:
            name = lbl_1_rodata_30F8 + MAC_DOOR_STG6;
            variant = lbl_1_rodata_30F8 + MAC_DOOR_STG6_01;
            break;
        case 6:
            name = lbl_1_rodata_30F8 + MAC_DOOR_STG7;
            variant = lbl_1_rodata_30F8 + MAC_DOOR_STG7_01;
            break;
    }
    evtSetValue(script, args[1], (s32) name);
    evtSetValue(script, args[2], (s32) variant);
    return EVT_RET_CONTINUE;
}

}
