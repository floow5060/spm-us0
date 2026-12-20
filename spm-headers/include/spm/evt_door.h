#pragma once

#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>

CPP_WRAPPER(spm::npcdrv)

struct _NPCEntry;

CPP_WRAPPER_END()

CPP_WRAPPER(spm::evt_door)

USING(spm::npcdrv::_NPCEntry)

USING(spm::evtmgr::EvtEntry)
USING(spm::evtmgr::EvtScriptCode)
USING(wii::mtx::Vec3)

enum DokanScriptNum
{
/* 0x0 */ IN_DOWN,
/* 0x1 */ IN_UP,
/* 0x2 */ IN_LEFT,
/* 0x3 */ IN_RIGHT
};

typedef struct
{
    u32 flags;
    s32 type;
    s32 field2_0x8;
    const char *name;
    const char *openCase1Name;
    const char *openCase2Name;
    const char *closeCase1Name;
    const char *closeCase2Name;
    const char *field8_0x20;
    const char *field9_0x24;
    const char *field10_0x28;
    const char *mapGrpName;
    const char *hitGrpName1;
    const char *hitGrpName2;
    const char *field14_0x38;
    const char *field15_0x3c;
    EvtScriptCode *interactScript;
    const char **npcNameList;
    const char **mobjNameList;
    const char **itemNameList;
    EvtScriptCode *initScript;
    EvtScriptCode *moveScript;
} DoorDesc;
SIZE_ASSERT(DoorDesc, 0x58)

typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ const char * name_l;
/* 0x08 */ const char * name_r;
/* 0x0C */ const char * hitName2d;
/* 0x10 */ const char * hitName3d;
/* 0x14 */ const char * destMapName;
/* 0x18 */ const char * destDoorName; // loading zone; door, pipe, etc.
/* 0x1C */ u32 doorSfxIdx;
} MapDoorDesc;
SIZE_ASSERT(MapDoorDesc, 0x20)

typedef struct
{
/* 0x00 */ s32 scriptNumber; // DokanScriptNum
/* 0x04 */ u16 flags;
/* 0x06 */ u16 _pad_6;
/* 0x08 */ const char * name;
/* 0x0C */ const char * mapName;
/* 0x10 */ const char * hitName2d;
/* 0x14 */ const char * hitName3d;
/* 0x18 */ const char * destMapName;
/* 0x1C */ const char * destDoorName;
} DokanDesc;
SIZE_ASSERT(DokanDesc, 0x20)

#define EVT_DOOR_FLAG_DOOR_OPEN 1

typedef struct
{
/* 0x000 */ u16 flags;
/* 0x002 */ u8 unknown_0x002[0x004 - 0x002];
/* 0x004 */ DoorDesc * doorDescs;
/* 0x008 */ s32 door_desc_num;
/* 0x00C */ s32 doorCaseIds[16][6];
/* 0x18C */ u32 savedMapFlags;
/* 0x190 */ u32 doorEnabledMask;
/* 0x194 */ struct _NPCEntry * savedNpcs[80];
/* 0x2D4 */ s32 unknown_0x2d4;
/* 0x2D8 */ DoorDesc * activeDoorDesc;
/* 0x2DC */ DokanDesc * dokanDescs;
/* 0x2E0 */ s32 dokan_desc_num;
/* 0x2E4 */ s32 dokan2dCaseIds[16];
/* 0x324 */ s32 dokan3dCaseIds[16];
/* 0x364 */ u32 dokanDescUnkBitmask; // some kind of bitmask, purpose unknown
/* 0x368 */ Unk unknown_0x368;
/* 0x36C */ MapDoorDesc * mapDoorDescs;
/* 0x370 */ s32 map_door_desc_num;
/* 0x374 */ EvtScriptCode * mapDoorEvents[32][2];
/* 0x474 */ u32 mapDoorEnabledMask;
/* 0x478 */ u32 mapDoorUnkMask;
/* 0x47C */ s32 mapDoor2dCaseIds[32];
/* 0x4FC */ s32 mapDoor3dCaseIds[32];
} EvtDoorWork;
SIZE_ASSERT(EvtDoorWork, 0x57c)

extern const char * dokanAnimFiles[4];

void evtDoorInit();
EVT_DECLARE_USER_FUNC(evt_door_flag_onoff, 2)
UNKNOWN_FUNCTION(func_800e1040)
UNKNOWN_FUNCTION(func_800e1058)
UNKNOWN_FUNCTION(func_800e1070)
bool evtDoorCheckMapDoorDescExists(const char * name);
bool evtDoorCheckMapDoorDescInUnkMask(const char * name);
DoorDesc * evtDoorGetActiveDoorDesc();
UNKNOWN_FUNCTION(func_800e11d0)
EVT_DECLARE_USER_FUNC(evt_door_wait_flag, 1)
UNKNOWN_FUNCTION(func_800e120c)
void fn_800E13D4(EvtEntry * script, DoorDesc * desc, Vec3 * closePos, Vec3 * openPos);
EVT_DECLARE_USER_FUNC(evt_door_cmd, -1)
UNKNOWN_FUNCTION(func_800e186c)
UNKNOWN_FUNCTION(func_800e18d0)
UNKNOWN_FUNCTION(func_800e1934)
UNKNOWN_FUNCTION(func_800e1c6c)
UNKNOWN_FUNCTION(func_800e1d34)
UNKNOWN_FUNCTION(func_800e1f34)
UNKNOWN_FUNCTION(func_800e200c)
EVT_DECLARE_USER_FUNC(evt_door_set_active_door_desc, 1)
UNKNOWN_FUNCTION(func_800e21d0)
UNKNOWN_FUNCTION(func_800e21d8)
UNKNOWN_FUNCTION(func_800e21e0)
UNKNOWN_FUNCTION(evt_door_get_desc)
UNKNOWN_FUNCTION(func_800e2500)
UNKNOWN_FUNCTION(roomBottomlesssCb)

// evt_door_set_door_descs(DoorDesc * descs, s32 count)
#if defined(SPM_US0)
EVT_DECLARE_USER_FUNC(evt_door_set_door_descs, 2)
#else
EVT_DECLARE_USER_FUNC(evt_door_set_door_descs, 1)
#endif

// evt_door_enable_disable_door_desc(bool enableDisable, const char * doorName)
EVT_DECLARE_USER_FUNC(evt_door_enable_disable_door_desc, 2)

UNKNOWN_FUNCTION(func_800e2b78)
UNKNOWN_FUNCTION(func_800e3050)
UNKNOWN_FUNCTION(func_800e32a0)
EVT_DECLARE_USER_FUNC(evt_door_set_dokan_exit_anim, 1)
UNKNOWN_FUNCTION(func_800e34f0)

// evt_door_set_dokan_descs(DokanDesc * descs, s32 count)
EVT_DECLARE_USER_FUNC(evt_door_set_dokan_descs, 2)

// evt_door_enable_disable_dokan_desc(bool enabled, const char * name)
EVT_DECLARE_USER_FUNC(evt_door_enable_disable_dokan_desc, 2)

UNKNOWN_FUNCTION(func_800e3ad4)
UNKNOWN_FUNCTION(func_800e3b08)
UNKNOWN_FUNCTION(func_800e3b60)
UNKNOWN_FUNCTION(func_800e3ef4)
UNKNOWN_FUNCTION(func_800e3f74)
UNKNOWN_FUNCTION(func_800e4014)
UNKNOWN_FUNCTION(func_800e40e0)

// evt_door_set_map_door_descs(MapDoorDesc * descs, s32 count)
EVT_DECLARE_USER_FUNC(evt_door_set_map_door_descs, 2)

// evt_door_enable_disable_map_door_desc(bool enabled, const char * name)
EVT_DECLARE_USER_FUNC(evt_door_enable_disable_map_door_desc, 2)

EVT_DECLARE_USER_FUNC(evt_door_add_map_door_desc_to_unk_mask, 2)

// evt_door_set_event(char *door, int unknown, EvtScriptCode * script)
EVT_DECLARE_USER_FUNC(evt_door_set_event, 3)

EVT_DECLARE_USER_FUNC(evt_door_openable_onoff, 1)
UNKNOWN_FUNCTION(evt_door_get_map_door_desc)
EVT_DECLARE_USER_FUNC(evt_door_handle_spawn, 6)
UNKNOWN_FUNCTION(func_800e56b4)
DokanDesc * evt_door_get_dokan_descs();
s32 evt_door_get_dokan_desc_num();
MapDoorDesc * evt_door_get_map_door_descs();
s32 evt_door_get_map_door_desc_num();

EVT_DECLARE(evt_door_dan_dokan)
EVT_DECLARE(lock_pre_open_evt)
EVT_DECLARE(door_init_evt)
EVT_DECLARE(lock_pre_open_evt)
EVT_DECLARE(evt_door_enter_dokan_down_same_map_evt)
EVT_DECLARE(evt_door_enter_dokan_left_same_map_evt)
EVT_DECLARE(evt_door_enter_dokan_right_same_map_evt)
EVT_DECLARE(evt_door_enter_dokan_down_evt)
EVT_DECLARE(evt_door_enter_dokan_up_evt)
EVT_DECLARE(evt_door_enter_dokan_left_evt)
EVT_DECLARE(evt_door_enter_dokan_right_evt)

/* Labels within evt_door_enter_dokan_left_same_map_evt and evt_door_enter_dokan_right_same_map_evt. The call pattern is unclear. */
EVT_DECLARE(lbl_80414a80)
EVT_DECLARE(lbl_80414ad0)
EVT_DECLARE(lbl_80414b88)
EVT_DECLARE(lbl_80415154)
EVT_DECLARE(lbl_804151a4)
EVT_DECLARE(lbl_8041525c)
        
DECOMP_STATIC(EvtDoorWork * evt_door_wp)

s32 fn_800E1208();
s32 fn_800E1220();
EVT_DECLARE_USER_FUNC(fn_800E5830, 2)
bool fn_800E1238();
bool fn_800E1398();
EVT_DECLARE_USER_FUNC(fn_800E3CD0, 1)
EVT_DECLARE_USER_FUNC(fn_800E3D28, -1)
EVT_DECLARE_USER_FUNC(fn_800E40BC, 1)
EVT_DECLARE_USER_FUNC(fn_800E413C, 1)
EVT_DECLARE_USER_FUNC(fn_800E41DC, 1)
EVT_DECLARE_USER_FUNC(fn_800E42A8, 0)
EVT_DECLARE_USER_FUNC(fn_800E4854, 1)
EVT_DECLARE_USER_FUNC(fn_800E1A34, 1)
EVT_DECLARE_USER_FUNC(fn_800E1A98, 1)
EVT_DECLARE_USER_FUNC(fn_800E1AFC, 2)
EVT_DECLARE_USER_FUNC(fn_800E1E34, 2)
EVT_DECLARE_USER_FUNC(fn_800E20FC, 2)
EVT_DECLARE_USER_FUNC(fn_800E21D4, 2)
EVT_DECLARE_USER_FUNC(fn_800E1EFC, 1)
EVT_DECLARE_USER_FUNC(fn_800E2000, 0)

CPP_WRAPPER_END()
