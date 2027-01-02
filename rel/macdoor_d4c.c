// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_door.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {

extern const char lbl_1_rodata_30F8[];
extern MapDoorDesc lbl_1_data_99B8[7];
extern const char * lbl_1_data_9CC4[7];
extern const char * lbl_1_data_9CE0[7];
extern const char * lbl_1_data_9CFC[7];
extern const char * lbl_1_data_9D18[7];

// Offsets in the shared mac_02.c string table
enum
{
    DOA6_L = 52, HE1_01 = 59, DOA1_L = 66, HE2_01 = 73, HE3_01 = 80, HE4_01 = 87,
    DOA8_L = 94, MI1_01 = 101, DOA2_L = 108, MI2_01 = 115, MI3_01 = 122, MI4_01 = 129,
    DOA9_L = 136, TA1_01 = 143, DOA3_L = 150, TA2_01 = 157, TA3_01 = 164, TA4_01 = 171,
    DOA10_L = 178, SP1_01 = 186, DOA4_L = 193, SP2_01 = 200, SP3_01 = 207, SP4_01 = 214,
    DOA11_L = 221, GN1_01 = 229, DOA5_L = 236, GN2_01 = 243, GN3_01 = 250, GN4_01 = 257,
    DOA12_L = 264, WA1_27 = 272, WA1_01 = 279,
    DOA13_L = 286, AN1_01 = 294, DOA7_L = 301, AN2_01 = 308, AN3_01 = 315, AN4_01 = 322,
    MAC_FILE = 329, MAP_CHECK = 338, MAP_ERROR = 346, INDEX_CHECK = 382
};

static inline void selectSection(s32 index, const char * & map, const char * & door,
                                 s32 first, s32 entrance, s32 second, s32 third, s32 fourth)
{
    switch (index)
    {
        case 0:
            map = lbl_1_rodata_30F8 + first;
            door = lbl_1_rodata_30F8 + entrance;
            break;
        case 1:
            map = lbl_1_rodata_30F8 + second;
            break;
        case 2:
            map = lbl_1_rodata_30F8 + third;
            break;
        case 3:
            map = lbl_1_rodata_30F8 + fourth;
            break;
    }
}

s32 fn_1_D4C(EvtEntry * script, bool isFirstCall);
s32 fn_1_1074(EvtEntry * script, bool isFirstCall);
s32 fn_1_1174(EvtEntry * script, bool isFirstCall);

s32 fn_1_D4C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * door = (const char *) evtGetValue(script, args[0]);
    s32 section = evtGetValue(script, args[1]);
    const char * mapName = NULL;
    const char * doorName = NULL;

    if (strcmp(door, lbl_1_rodata_30F8 + DOA6_L) == 0)
        selectSection(section, mapName, doorName, HE1_01, DOA1_L, HE2_01, HE3_01, HE4_01);
    else if (strcmp(door, lbl_1_rodata_30F8 + DOA8_L) == 0)
        selectSection(section, mapName, doorName, MI1_01, DOA2_L, MI2_01, MI3_01, MI4_01);
    else if (strcmp(door, lbl_1_rodata_30F8 + DOA9_L) == 0)
        selectSection(section, mapName, doorName, TA1_01, DOA3_L, TA2_01, TA3_01, TA4_01);
    else if (strcmp(door, lbl_1_rodata_30F8 + DOA10_L) == 0)
        selectSection(section, mapName, doorName, SP1_01, DOA4_L, SP2_01, SP3_01, SP4_01);
    else if (strcmp(door, lbl_1_rodata_30F8 + DOA11_L) == 0)
        selectSection(section, mapName, doorName, GN1_01, DOA5_L, GN2_01, GN3_01, GN4_01);
    else if (strcmp(door, lbl_1_rodata_30F8 + DOA12_L) == 0)
    {
        if (evtGetValue(NULL, GSW(0)) < 421)
        {
            mapName = lbl_1_rodata_30F8 + WA1_27;
            doorName = lbl_1_rodata_30F8 + DOA5_L;
        }
        else
        {
            mapName = lbl_1_rodata_30F8 + WA1_01;
            doorName = lbl_1_rodata_30F8 + DOA5_L;
        }
    }
    else if (strcmp(door, lbl_1_rodata_30F8 + DOA13_L) == 0)
        selectSection(section, mapName, doorName, AN1_01, DOA7_L, AN2_01, AN3_01, AN4_01);

    if (mapName == NULL)
        __assert2(lbl_1_rodata_30F8 + MAC_FILE, 3734, lbl_1_rodata_30F8 + MAP_CHECK,
                  lbl_1_rodata_30F8 + MAP_ERROR, door);
    evtSetValue(script, args[2], (s32) mapName);
    evtSetValue(script, args[3], (s32) doorName);
    return EVT_RET_CONTINUE;
}

s32 fn_1_1074(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    if ((index >= 0 &&
         index < sizeof(lbl_1_data_99B8) / sizeof(lbl_1_data_99B8[0])) == false)
        __assert(lbl_1_rodata_30F8 + MAC_FILE, 3854, lbl_1_rodata_30F8 + INDEX_CHECK);
    MapDoorDesc * door = &lbl_1_data_99B8[index];
    evtSetValue(script, args[1], (s32) door->name_l);
    evtSetValue(script, args[2], (s32) door->hitName2d);
    evtSetValue(script, args[3], (s32) door->hitName3d);
    evtSetValue(script, args[4], (s32) lbl_1_data_9CC4[index]);
    evtSetValue(script, args[5], (s32) lbl_1_data_9CE0[index]);
    return EVT_RET_CONTINUE;
}

s32 fn_1_1174(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    if ((index >= 0 &&
         index < sizeof(lbl_1_data_99B8) / sizeof(lbl_1_data_99B8[0])) == false)
        __assert(lbl_1_rodata_30F8 + MAC_FILE, 3880, lbl_1_rodata_30F8 + INDEX_CHECK);
    evtSetValue(script, args[1], (s32) lbl_1_data_9CFC[index]);
    evtSetValue(script, args[2], (s32) lbl_1_data_9D18[index]);
    return EVT_RET_CONTINUE;
}

}
