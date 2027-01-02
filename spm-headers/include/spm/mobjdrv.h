/*
    mobjdrv handles 'map objects' such as question blocks and save blocks
*/

#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <spm/hitdrv.h>
#include <spm/itemdrv.h>
#include <spm/mapdrv.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mobjdrv)

USING(spm::effdrv::EffEntry)
USING(spm::evtmgr::EvtEntry)
USING(spm::evtmgr::EvtScriptCode)
USING(spm::hitdrv::_HitObj)
USING(spm::hitdrv::HitObj)
USING(spm::hitdrv::HitCheckQuery)
USING(spm::itemdrv::ItemEntry)
USING(spm::mapdrv::MapFileJoint)
USING(wii::mtx::Vec3)

struct _MobjEntry;
typedef s32 (MobjUpdateFunc)(struct _MobjEntry * entry);

typedef struct
{
/* 0x0 */ s32 itemId;
/* 0x4 */ s32 chance;
} MobjDropItem;
SIZE_ASSERT(MobjDropItem, 0x8)

typedef struct
{
/* 0x00 */ struct _HitObj * hitObj; 
/* 0x04 */ char name[16];
/* 0x14 */ u8 unknown_0x14[0x1c - 0x14];
    /*
        MapFileJoint ends in a VLA, so it can't be used directly here
    */
/* 0x1C */ u8 joint[sizeof(MapFileJoint)];
/* 0x84 */ u8 unknown_0x84[0x88 - 0x84];
} MobjJoint;
SIZE_ASSERT(MobjJoint, 0x88)

typedef struct _MobjEntry
{
    /*
        0x10000000 is grabbable with Thoreau
        0x1 is active
        Others unknown
    */
/* 0x000 */ u32 flag0;
/* 0x004 */ u32 flag4;
/* 0x008 */ char instanceName[16];
/* 0x018 */ Vec3 pos;
/* 0x024 */ Vec3 scale;
/* 0x030 */ Vec3 rotation;
/* 0x03C */ Vec3 velocity;
/* 0x048 */ s32 animPoseId;
/* 0x04C */ u8 objAlpha;
/* 0x04D */ u8 cullObjAlpha;
/* 0x04E */ u8 cullColMaskAlpha;
/* 0x04F */ u8 cullOutlineAlpha;
/* 0x050 */ u8 unknown_0x50[4];
/* 0x054 */ s32 unknown_0x54;
/* 0x058 */ f32 unknown_0x58; // initial vertical speed when thrown by Thoreau
    /*
        0 is 3D joint
        1 is 2D joint
        2 is unknown
    */
/* 0x05C */ MobjJoint joints[3];
/* 0x1F4 */ Vec3 objSize;
/* 0x200 */ Vec3 translation;
/* 0x20C */ s32 offscreenId;
/* 0x210 */ union
            {
                MobjDropItem * items;
                s32 item;
            };
/* 0x214 */ u8 unknown_0x214[0x218 - 0x214];
/* 0x218 */ ItemEntry * itemEntry;
/* 0x21C */ union
            {
                s32 unknown_0x21c;
                EvtScriptCode * pickupScript;
            };
/* 0x220 */ HitObj * wallHit;
/* 0x224 */ u8 unknown_0x224[4];
/* 0x228 */ union
            {
                f32 unknown_0x228;
                EffEntry * clearEffect;
            };
/* 0x22C */ f32 unknown_0x22c;
/* 0x230 */ union
            {
                void * userWork;
                s32 workCounter; // bounce count, then flash timer for locks
                s32 chestItem;
                const char ** switchNames;
                s32 animIndex;
                u32 savedFlags;
            };
/* 0x234 */ union
            {
                s32 windowId;
                s32 coinsDispensed;
                s32 clearEventId;
            };
/* 0x238 */ s32 coinId;
/* 0x23C */ s32 evtId; // id of the EvtEntry from mobjRunEvent
/* 0x240 */ MobjUpdateFunc * updateFunction; // runs every frame in mobjMain
/* 0x244 */ EvtScriptCode * interactScript; // ran when the player interacts with the object
/* 0x248 */ EvtScriptCode * afterInteractScript; // usage varies by MOBJ
/* 0x24C */ s32 state; // values vary by MOBJ
/* 0x250 */ s32 unknown_0x250;
/* 0x254 */ s32 collectedVar;
/* 0x258 */ u16 columnId; // blocks with equal X and Y share this value
/* 0x25A */ u16 faceFlags; // low six bits correspond to faceCenters
/* 0x25C */ Vec3 faceCenters[6];
/* 0x2A4 */ u16 groupIndex;
            u8 unknown_0x2a6[2];
} MobjEntry;
SIZE_ASSERT(MobjEntry, 0x2a8)

typedef struct // bounds for entries sharing a group index
{
/* 0x00 */ Vec3 bboxMin;
/* 0x0C */ Vec3 bboxMax;
} MobjOtherEntry;
SIZE_ASSERT(MobjOtherEntry, 0x18)

typedef struct
{
/* 0x00 */ s32 entryCountMax; // 0x100
/* 0x04 */ MobjEntry * entries; // array of entryCountMax length
/* 0x08 */ u8 unknown_0x8[4];
/* 0x0C */ u16 columnCount;
/* 0x0E */ u8 unknown_0xe[2];
/* 0x10 */ union
           {
               MobjOtherEntry * otherEntries; // array of entryCountMax length
               Vec3 * groupBounds; // consecutive minimum and maximum vectors per group
           };
/* 0x14 */ bool unkFlag;
/* 0x15 */ u8 unknown_0x15[0x18 - 0x15];
} MobjWork;
SIZE_ASSERT(MobjWork, 0x18)

DECOMP_STATIC(MobjWork * mobjdrv_wp)

UNKNOWN_FUNCTION(func_800297c0)
UNKNOWN_FUNCTION(func_80029c34)
void func_80029e50(s32 camId, MobjEntry * entry);
UNKNOWN_FUNCTION(func_8002a03c)
UNKNOWN_FUNCTION(func_8002a0bc)
UNKNOWN_FUNCTION(func_8002a150)
UNKNOWN_FUNCTION(func_8002a1d4)
UNKNOWN_FUNCTION(func_8002a258)
UNKNOWN_FUNCTION(func_8002a31c)

/*
    Allocates entries and otherEntries, sets entryCountMax and initialises other unknown data
*/
void mobjInit();

/*
    Clears entries and re-initialises other unknown data
*/
void mobjReset();

/*
    Initialises collision data for a MOBJ
*/
void mobjHitEntry(MobjEntry * entry, s32 type);

/*
    Creates a MOBJ, returns its id
*/
s32 mobjEntry(const char * instanceName, const char * animPoseName);

/*
    Deletes a MOBJ
*/
void mobjDelete(const char * instanceName);

/*
    Sets a MOBJ's position
*/
void mobjSetPosition(const char * instanceName, f32 x, f32 y, f32 z);

/*
    Updates all MOBJs
*/
void mobjMain();

/*
    Gets a MobjEntry by instance name
    NoAssert will return a null pointer if not found, regular will kill the game
*/
MobjEntry * mobjNameToPtr(const char * instanceName);
MobjEntry * mobjNameToPtrNoAssert(const char * instanceName);

/*
    Runs a script as a MOBJ
*/
EvtEntry * mobjRunEvent(MobjEntry * entry, EvtScriptCode * script);

/*
    Calculate a collision-related matrix for a MOBJ
*/
void mobjCalcMtx(MobjEntry * entry);
void mobjCalcMtx2(MobjEntry * entry);

UNKNOWN_FUNCTION(func_8002cf0c)
UNKNOWN_FUNCTION(func_8002cfcc)
UNKNOWN_FUNCTION(func_8002d2c0)
void mobjHitOn(const char * name);
void mobjHitOff(const char * name);
UNKNOWN_FUNCTION(func_8002d720)
UNKNOWN_FUNCTION(func_8002d7d8)
UNKNOWN_FUNCTION(func_8002d890)
UNKNOWN_FUNCTION(func_8002d89c)
UNKNOWN_FUNCTION(func_8002d8a8)
UNKNOWN_FUNCTION(func_8002d914)
UNKNOWN_FUNCTION(func_8002d9bc)
UNKNOWN_FUNCTION(func_8002de94)
UNKNOWN_FUNCTION(func_8002dfc4)
UNKNOWN_FUNCTION(func_8002e278)
UNKNOWN_FUNCTION(func_8002e4c8)
UNKNOWN_FUNCTION(func_8002e940)
void mobjDropFromCatch(MobjEntry * entry);
UNKNOWN_FUNCTION(func_8002e968)
UNKNOWN_FUNCTION(func_8002e980)
UNKNOWN_FUNCTION(func_8002e9bc)
UNKNOWN_FUNCTION(func_8002ea0c)
UNKNOWN_FUNCTION(func_8002ea54)
UNKNOWN_FUNCTION(func_8002eb0c)
const char * mobjGetModelName(MobjEntry * mobj);
UNKNOWN_FUNCTION(func_8002eb60)
void func_8002ed80();
void func_8002ed90();
 
BOOL fn_8002CDF0(HitCheckQuery * query, HitObj * hit);
MobjEntry * fn_8002D774();
s32 fn_8002D780();
void fn_8002D78C(const char * name);
void fn_8002D7F8(const char * name);
void fn_8002E824(MobjEntry * entry);
void fn_8002E84C(MobjEntry * entry);
MobjEntry * fn_8002E864();
void fn_8002E9F0(MobjEntry * entry, s32 value);
void fn_8002EC64();
void fn_8002EC74();
f32 fn_8002E8A0(MobjEntry * entry);
f32 fn_8002E8F0(MobjEntry * entry);
void fn_8002D604(const char * name, u32 mask);
void fn_8002D6BC(const char * name, u32 mask);
void fn_80029B18(s32 cameraId, void * param);
void fn_80029D34(s32 cameraId, void * param);
void fn_80029F20(s32 cameraId, void * param);
void fn_80029FA0(s32 cameraId, void * param);
void fn_8002A034(s32 cameraId, void * param);
void fn_8002A0B8(s32 cameraId, void * param);
void fn_8002A13C(s32 cameraId, void * param);
void fn_8002A200(s32 cameraId, void * param);

CPP_WRAPPER_END()
