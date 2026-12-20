/*
    item_event_data defines what happens when certain items are used
*/

#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/framedrv.h>
#include <spm/effdrv.h>

CPP_WRAPPER(spm::item_event_data)

USING(spm::evtmgr::EvtScriptCode)
USING(spm::framedrv::FrameEntry)
USING(spm::effdrv::EffEntry)
USING(wii::mtx::Vec3)

#define ITEM_EVENT_DATA_COUNT 33

typedef struct
{
/* 0x0 */ s32 itemId;
/* 0x4 */ EvtScriptCode * useScript;
/* 0x8 */ const char * useMsgName;
} ItemEventData;
SIZE_ASSERT(ItemEventData, 0xc)

extern ItemEventData itemEventDataTable[ITEM_EVENT_DATA_COUNT];

typedef struct
{
/* 0x0 */ s32 npcId;
/* 0x4 */ FrameEntry * frame;
/* 0x8 */ u8 unknown_0x8[4];
} ItemEventNpcRef;
SIZE_ASSERT(ItemEventNpcRef, 0xc)

typedef struct
{
/* 0x0 */ ItemEventNpcRef * wp;
/* 0x4 */ s32 npcCount;
/* 0x8 */ FrameEntry * frame;
/* 0xc */ EffEntry * effect;
/* 0x10 */ Vec3 soundPos;
/* 0x1C */ bool unknown_0x1c;
/* 0x1D */ u8 unknown_0x1d[3];
} ItemEventWork;
SIZE_ASSERT(ItemEventWork, 0x20)

DECOMP_STATIC(ItemEventWork item_event_data_work)
DECOMP_STATIC(ItemEventWork * item_event_data_wp)

/*
    Returns the script for an item in the table by id, or a fallback if the item isn't in there
*/
EvtScriptCode * getItemUseEvt(s32 itemId);

/*
    Returns the name of the use message for an item in the table, or null if the item isn't in there
*/
const char * getItemUseMsg(s32 itemId);

UNKNOWN_FUNCTION(func_80025250)

/*
    Frees wp->wp and sets it to null
*/
// evt_item_event_free_work()
EVT_DECLARE_USER_FUNC(evt_item_event_free_work, 0)

/*
    Sets wp->wp to null
*/
void itemEventDataExit();

UNKNOWN_FUNCTION(func_8002574c)
UNKNOWN_FUNCTION(func_80025ac4)
UNKNOWN_FUNCTION(func_80025b20)
UNKNOWN_FUNCTION(func_80025b70)
UNKNOWN_FUNCTION(evt_item_event_apply_statuses)
UNKNOWN_FUNCTION(func_80025c50)
UNKNOWN_FUNCTION(func_80025c84)
UNKNOWN_FUNCTION(func_80025d9c)
UNKNOWN_FUNCTION(func_80025e80)
UNKNOWN_FUNCTION(func_80026364)
UNKNOWN_FUNCTION(func_800264d4)
UNKNOWN_FUNCTION(func_8002650c)
UNKNOWN_FUNCTION(func_80026550)
UNKNOWN_FUNCTION(func_80026584)
UNKNOWN_FUNCTION(func_800265f8)
UNKNOWN_FUNCTION(func_8002691c)
UNKNOWN_FUNCTION(func_80026a70)
UNKNOWN_FUNCTION(func_80026c1c)
UNKNOWN_FUNCTION(func_80027020)
UNKNOWN_FUNCTION(func_80027410)
UNKNOWN_FUNCTION(func_80027484)
UNKNOWN_FUNCTION(func_800274b4)
UNKNOWN_FUNCTION(func_800274e4)
UNKNOWN_FUNCTION(func_800276e8)
UNKNOWN_FUNCTION(func_800277fc)
UNKNOWN_FUNCTION(func_8002792c)
UNKNOWN_FUNCTION(func_80027b74)
UNKNOWN_FUNCTION(func_80027c14)
UNKNOWN_FUNCTION(func_80027cd4)
UNKNOWN_FUNCTION(func_80027d38)
UNKNOWN_FUNCTION(func_80027db4)
UNKNOWN_FUNCTION(func_80027ed8)
UNKNOWN_FUNCTION(func_80027f54)
UNKNOWN_FUNCTION(func_80028040)
UNKNOWN_FUNCTION(func_800283bc)
UNKNOWN_FUNCTION(func_80028418)
UNKNOWN_FUNCTION(func_80028460)
UNKNOWN_FUNCTION(func_800284d8)
UNKNOWN_FUNCTION(func_80028550)
UNKNOWN_FUNCTION(func_800285bc)
UNKNOWN_FUNCTION(func_80028604)
UNKNOWN_FUNCTION(func_800286a0)
UNKNOWN_FUNCTION(func_80028724)
UNKNOWN_FUNCTION(func_80028774)
UNKNOWN_FUNCTION(func_80028828)
UNKNOWN_FUNCTION(func_80028bc0)
UNKNOWN_FUNCTION(func_80028f8c)
UNKNOWN_FUNCTION(func_8002904c)
UNKNOWN_FUNCTION(func_8002912c)
EVT_DECLARE_USER_FUNC(evt_item_event_get_item_hp_gain, 2)
UNKNOWN_FUNCTION(func_800291f0)
UNKNOWN_FUNCTION(func_800292f8)
UNKNOWN_FUNCTION(func_80029374)
UNKNOWN_FUNCTION(func_800293a8)

/*
    Gives the map & door name that the return pipe should go to
*/
// evt_itemdata_get_return_pipe_info(char * &mapNameOut, char * &doorNameOut)
EVT_DECLARE_USER_FUNC(evt_itemdata_get_return_pipe_info, 2)

EVT_DECLARE(default_item_use_evt)
EVT_DECLARE(item_data_map_darken_evt)
EVT_DECLARE(item_data_map_lighten_evt)

// US0 item-use event interfaces, ordered by entry point.
EVT_DECLARE_USER_FUNC(fn_80025A80, 2)
EVT_DECLARE_USER_FUNC(fn_80025B04, 2)
EVT_DECLARE_USER_FUNC(fn_80025B60, 1)
EVT_DECLARE_USER_FUNC(fn_80025B94, 2)
EVT_DECLARE_USER_FUNC(fn_80025CAC, 7)
EVT_DECLARE_USER_FUNC(fn_800263E4, 1)
EVT_DECLARE_USER_FUNC(fn_8002641C, 1)
EVT_DECLARE_USER_FUNC(fn_80026460, 0)
EVT_DECLARE_USER_FUNC(fn_80026494, 1)
EVT_DECLARE_USER_FUNC(fn_80026980, 1)
EVT_DECLARE_USER_FUNC(fn_80026B2C, 0)
EVT_DECLARE_USER_FUNC(fn_80026F30, 0)
EVT_DECLARE_USER_FUNC(fn_80027320, 0)
EVT_DECLARE_USER_FUNC(fn_80027394, 0)
EVT_DECLARE_USER_FUNC(fn_800273C4, 0)
EVT_DECLARE_USER_FUNC(fn_800273F4, 4)
EVT_DECLARE_USER_FUNC(fn_800275F8, 4)
EVT_DECLARE_USER_FUNC(fn_8002770C, 5)
EVT_DECLARE_USER_FUNC(fn_80027A84, 3)
EVT_DECLARE_USER_FUNC(fn_80027B24, 5)
EVT_DECLARE_USER_FUNC(fn_80027BE4, 2)
EVT_DECLARE_USER_FUNC(fn_80027E64, 6)
EVT_DECLARE_USER_FUNC(fn_800282A0, 1)
EVT_DECLARE_USER_FUNC(fn_800282FC, 1)
EVT_DECLARE_USER_FUNC(fn_80028344, 0)
EVT_DECLARE_USER_FUNC(fn_800283BC, 0)
EVT_DECLARE_USER_FUNC(fn_80028434, 0)
EVT_DECLARE_USER_FUNC(fn_800284A0, 1)
EVT_DECLARE_USER_FUNC(fn_80028584, 3)
EVT_DECLARE_USER_FUNC(fn_80028608, 0)
EVT_DECLARE_USER_FUNC(fn_80028F30, 2)
EVT_DECLARE_USER_FUNC(fn_80029010, 1)
EVT_DECLARE_USER_FUNC(fn_800290D4, 2)
EVT_DECLARE_USER_FUNC(fn_800291DC, 2)
EVT_DECLARE_USER_FUNC(fn_80029258, 1)
EVT_DECLARE_USER_FUNC(fn_8002928C, 0)

CPP_WRAPPER_END()
