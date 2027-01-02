/*
    Hitdrv handles collision with MOBJs or the map
*/

#pragma once

#include <common.h>
#include <spm/mapdrv.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mobjdrv)

struct _MobjEntry;

CPP_WRAPPER_END()

CPP_WRAPPER(spm::hitdrv)

USING(spm::mapdrv::MapObj)
USING(spm::mapdrv::MapFileJoint)
USING(spm::mobjdrv::_MobjEntry)
USING(wii::mtx::Vec3)
USING(wii::mtx::Mtx34)

#define HITOBJ_FLAG_DELETED 0x80

// Matrix recalculated
#define HITOBJ_FLAG_MTX_RECALC 0x40

#define HITOBJ_FLAG_BOUND_MAPOBJ 0x20

#define HITOBJ_FLAG_DISABLE 0x1

// US0 hitCalcVtxPosition writes three vertices, three differences and their cross product.
typedef struct
{
/* 0x00 */ Vec3 v0;
/* 0x0C */ Vec3 v1;
/* 0x18 */ Vec3 v2;
/* 0x24 */ Vec3 edge0; // v2 - v0
/* 0x30 */ Vec3 edge1; // v0 - v1
/* 0x3C */ Vec3 edge2; // v1 - v2
/* 0x48 */ Vec3 normal;
} HitTriangle;
SIZE_ASSERT(HitTriangle, 0x54)

typedef struct _HitObj
{
/* 0x000 */ u16 flags;
/* 0x002 */ u8 unknown_0x2[0x4 - 0x2];
/* 0x004 */ u32 attr; // unknown bitflags
/* 0x008 */ MapFileJoint * joint;
/* 0x00C */ Mtx34 jointMtxWithParent;
/* 0x03C */ Mtx34 jointMtx;
/* 0x06C */ Mtx34 animMtx;
/* 0x09C */ Mtx34 unkIdentityMtx;
/* 0x0CC */ Vec3 position; 
/* 0x0D8 */ s16 totalTri;
/* 0x0DA */ s16 mapEntryIdx;
/* 0x0DC */ HitTriangle * tris; // array of totalTri length
/* 0x0E0 */ s16 shotCount; // hits counted by the space shooting triggers
/* 0x0E2 */ u16 unknown_0xe2; // event command at US0 800EAFF0
/* 0x0E4 */ u8 unknown_0xe4[0xf0 - 0xe4];
/* 0x0F0 */ Vec3 processedPosition;
/* 0x0FC */ f32 unkDistance;
/* 0x100 */ union
            {
                _MobjEntry * mobj;
                MapObj * mapObj;
            } owner;
/* 0x104 */ struct _HitObj * parent;
/* 0x108 */ struct _HitObj * child;
/* 0x10C */ struct _HitObj * nextSibling;
/* 0x110 */ struct _HitObj * nextActive;
} HitObj;
SIZE_ASSERT(HitObj, 0x114)
OFFSET_ASSERT(HitObj, shotCount, 0xE0)

typedef struct
{
/* 0x00 */ u32 singleSided;
/* 0x04 */ u32 user0; // from ttyd, unknown purpose
/* 0x08 */ u32 user1; // ^
/* 0x0C */ Vec3 targetPos;
/* 0x18 */ Vec3 targetDir;
/* 0x24 */ Vec3 hitPos;
/* 0x30 */ Vec3 hitNormal;
/* 0x3C */ f32 targetDistance;
/* 0x40 */ void * userWork;
} HitCheckQuery;
SIZE_ASSERT(HitCheckQuery, 0x44)

// Multi-ray checks keep the hit object alongside each query.
typedef struct
{
/* 0x00 */ HitCheckQuery query;
/* 0x44 */ HitObj * hit;
} HitCheckRay;
SIZE_ASSERT(HitCheckRay, 0x48)

/*
    Stub
*/
void hitInit();

/*
    Deletes all map HitObjs & their tris
*/
void hitReinit();

/*
    Creates a HitObj for a joint
*/
HitObj * _hitEnt(MapFileJoint * joint, HitObj * parent, Mtx34 parentMtx, s32 mapEntryIdx);

/*
    Recursively creates HitObjs for a joint and its children
*/
HitObj * hitEntrySub(MapFileJoint * joint, HitObj * parent, Mtx34 parentMtx, BOOL ignoreSiblings,
                     s32 mapEntryIdx);

/*
    Create HitObjs for a joint and its children
*/
HitObj * hitEntry(MapFileJoint * joint, Mtx34 mtx, s32 mapEntryIdx);
HitObj * hitEntryMOBJ(MapFileJoint * joint, Mtx34 mtx);

/*
    Deletes a HitObj by name
*/
void hitDelete(const char * name);

/*
    Updates matrices for HitObjs
*/
void hitMain();

void hitRecalcMatrices();

/*
    Turns on/off flags for a HitObj by name
    allowSubName matches HitObjs with the string anywhere in their name (strstr instead of strcmp)
*/
void hitObjFlagOn(bool allowSubName, const char * name, u16 mask);
void hitObjFlagOff(bool allowSubName, const char * name, u16 mask);

/*
    Recursively turn on/off flags for a HitObj and its children by pointer/name
    allowSubName matches HitObjs with the string anywhere in their name (strstr instead of strcmp)
*/
void hitFlgOn(HitObj * hitObj, u16 mask, bool allowSiblings);
void hitFlgOff(HitObj * hitObj, u16 mask, bool allowSiblings);
void hitGrpFlagOn(bool allowSubName, const char * name, u16 mask);
void hitGrpFlagOff(bool allowSubName, const char * name, u16 mask);

/*
    Turns on/off attr bitflags for a HitObj by name
    allowSubName matches HitObjs with the string anywhere in their name (strstr instead of strcmp)
*/
void hitObjAttrOn(bool allowSubName, const char * name, u32 mask);
void hitObjAttrOff(bool allowSubName, const char * name, u32 mask);

/*
    Recursively turn on/off attr bitflags for a HitObj and its children by pointer/name
    allowSubName matches HitObjs with the string anywhere in their name (strstr instead of strcmp)
*/
void hitAtrOn(HitObj * hitObj, u32 mask, bool allowSiblings);
void hitAtrOff(HitObj * hitObj, u32 mask, bool allowSiblings);
void hitGrpAttrOn(bool allowSubName, const char * name, u32 mask);
void hitGrpAttrOff(bool allowSubName, const char * name, u32 mask);

void hitReCalcMatrix(HitObj * hitObj, Mtx34 parentMtx);
void hitReCalcMatrix2(HitObj * hitObj, Mtx34 parentMtx, bool force);
s32 hitCalcVtxPosition(HitObj * hitObj);

BOOL func_8006da4c(HitCheckQuery * query, HitTriangle * tri);
BOOL func_8006debc(HitCheckQuery * query, HitTriangle * tri);
BOOL func_8006e160(HitCheckQuery * query, HitTriangle * tri);
BOOL func_8006e400(HitCheckQuery * query, HitTriangle * tri);

typedef BOOL (HitFilterCallback)(HitCheckQuery * query, HitObj * hitObj);

HitObj * hitCheckVecFilter(HitCheckQuery * query, HitFilterCallback * filter);
HitObj * hitCheckFilter(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, HitFilterCallback * filter,
                        f32 * hitX, f32 * hitY, f32 * hitZ, f32 * distance,
                        f32 * normalX, f32 * normalY, f32 * normalZ);

UNKNOWN_FUNCTION(func_8006ef1c)
BOOL fn_8006F010(HitObj * hit, Vec3 * pos, Vec3 * direction, f32 radius);
HitObj * fn_8006F364(HitFilterCallback * filter, Vec3 * direction, s32 mode,
                     f32 x, f32 y, f32 z, f32 radius);
s32 fn_80071E2C(HitFilterCallback * filter, s32 mode, HitObj ** hits, s32 capacity,
                f32 x, f32 y, f32 z, f32 radius);
BOOL fn_8006EE04(HitCheckQuery * query, HitObj * hit);
// Processes 1 to 50 queries and returns the last non-null result.
HitObj * fn_80070F9C(HitCheckRay * rays, s32 count, HitFilterCallback * filter, f32 size);
HitObj * fn_800716C0(HitCheckQuery * query, HitFilterCallback * filter, HitTriangle * out);

BOOL chkFilterAttr(HitCheckQuery * query, HitObj * hitObj);
HitObj * hitCheckAttr(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, u32 mask,
                      f32 * hitX, f32 * hitY, f32 * hitZ, f32 * distance,
                      f32 * normalX, f32 * normalY, f32 * normalZ);

UNKNOWN_FUNCTION(func_8006f128)
UNKNOWN_FUNCTION(func_8006f47c)
void func_8006f710(); // rebuild active hit object list
void func_8006f7cc(const char * name, f32 x, f32 y, f32 z);
void func_8006f884(const char * name, f32 x, f32 y, f32 z);

/*
    Gets a HitObj by name / a string anwyhere in its name
*/
HitObj * hitNameToPtr(const char * name);
HitObj * hitSubNameToPtr(const char * subname);

/*
    Gets the position vector of a HitObj
*/
void hitObjGetPosSub(HitObj *, Vec3 *, s32 *, bool);
void hitObjGetPos(const char * name, Vec3 * posOut);

/*
    Gets the normal vector of a HitObj
*/
void hitObjGetNormal(const char * name, Vec3 * normalOut);

/*
    Returns the bounding box of the specified map entry
*/
void hitGetMapEntryBbox(s32 mapEntryIdx, Vec3 * minOut, Vec3 * maxOut);

/*
    Returns the bounding box of a specified HitObj and all of its children
*/
void hitGetBboxFromHitObj(HitObj * hitObj, Vec3 * minOut, Vec3 * maxOut, bool chkSiblings);

void func_80070790(const char * name, Vec3 * minOut, Vec3 * maxOut);

/*
    Gets the name of a HitObj's joint
*/
const char * hitGetName(HitObj * hitObj);

/*
    Returns the attr of a HitObj
*/
u32 hitGetAttr(HitObj * hitObj);

/*
    Sets the owner of a HitObj
*/
void hitBindMapObj(const char * hitName, const char * mapObjName);

void hitBindUpdate(const char * name);
HitObj * hitCheckVecFilter2(HitCheckRay * rays, s32 num, HitFilterCallback * filter,
                            Vec3 * axis, f32 size);

UNKNOWN_FUNCTION(func_800710b4)
UNKNOWN_FUNCTION(func_800717d8)
UNKNOWN_FUNCTION(func_80071f44)

CPP_WRAPPER_END()
