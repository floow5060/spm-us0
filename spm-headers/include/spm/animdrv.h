#pragma once

#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>
#include <spm/evtmgr.h>
#include <spm/filemgr.h>
#include <spm/memory.h>

CPP_WRAPPER(spm::animdrv)

USING(wii::os::OSTime)
USING(wii::mtx::Mtx34)
USING(wii::mtx::Vec3)
USING(wii::gx::GXColor)
USING(wii::gx::GXTexObj)
USING(spm::filemgr::FileEntry)
USING(spm::filemgr::FilemgrCallback)
USING(spm::memory::SmartAllocation)

typedef struct
{
    s32 textureIndex;
    s32 wrap;
} AnimSampler;
SIZE_ASSERT(AnimSampler, 8)

typedef struct
{
    u8 frameExt;
    u8 unknown_0x1[3];
    f32 offsetS;
    f32 offsetT;
    f32 scaleS;
    f32 scaleT;
    f32 rotation;
} TexTransform;
SIZE_ASSERT(TexTransform, 0x18)

typedef struct
{
    u32 unknown_0x0;
    u32 imageId;
    s32 type;
    u8 unknown_0xc[0x40 - 0xc];
} AnimTexture;
SIZE_ASSERT(AnimTexture, 0x40)

// dispProc skips renderProc for this group when the callback returns nonzero.
typedef s32 (AnimPoseDisplayCb)(void * param, s32 animGroupIdx, Mtx34 model);

// First loop record as read by the NPC animation wait commands.
typedef struct
{
/* 0x00 */ u8 unknown_0x0[8];
/* 0x08 */ f32 unknown_0x8;
} AnimLoopHeader;

typedef struct
{
/* 0x00 */ u32 dataSize;
/* 0x04 */ u32 loopCount;
/* 0x08 */ u32 keyframeCount;
/* 0x0c */ u32 vertexPositionDeltaCount;
/* 0x10 */ u32 vertexNormalDeltaCount;
/* 0x14 */ u32 textureCoordinateTransformDeltaCount;
/* 0x18 */ u32 visibilityGroupDeltaCount;
/* 0x1c */ u32 groupTransformDeltaCount;
/* 0x20 */ u32 animDataType8Count;
/* 0x24 */ AnimLoopHeader * loopData;
/* 0x28 */ void * keyframes;
/* 0x2c */ void * vertexPositionDeltas;
/* 0x30 */ void * vertexNormalDeltras;
/* 0x34 */ void * textureCoordinateTransformDeltas;
/* 0x38 */ void * visibilityGroupDeltas;
/* 0x3c */ void * groupTransformDataDeltas;
/* 0x40 */ void * animDataType8Data;
/* 0x44 */ u8 unknown_0x44[0x5c - 0x44];
} AnimPoseData_AnimData;
SIZE_ASSERT(AnimPoseData_AnimData, 0x5c)

typedef struct
{
/* 0x00 */ char name[60];
/* 0x3C */ AnimPoseData_AnimData * data;
} AnimPoseData_AnimTableEntry;
SIZE_ASSERT(AnimPoseData_AnimTableEntry, 0x40)

// Name starts at zero. Only the stride and string access are confirmed.
typedef struct
{
/* 0x00 */ char nameAndData[0xa8];
} AnimPoseShape;
SIZE_ASSERT(AnimPoseShape, 0xa8)

typedef struct
{
/* 0x00 */ char name[0x40];
/* 0x40 */ s32 nextSibling;
/* 0x44 */ s32 child;
/* 0x48 */ s32 shapeIndex;
/* 0x4C */ s32 visibilityIndex;
/* 0x50 */ s32 transformIndex;
/* 0x54 */ s32 isJoint;
} AnimPoseGroup;
SIZE_ASSERT(AnimPoseGroup, 0x58)

/*
    Header of an AnimPose file from the /a/ folder
*/
typedef struct
{
/* 0x000 */ u32 headerSize;
/* 0x004 */ char modelName[64];
/* 0x044 */ char textureName[64];
/* 0x084 */ char buildTime[64];
/* 0x0C4 */ u32 flags;
/* 0x0C8 */ u32 radius;
/* 0x0CC */ u32 height;
/* 0x0D0 */ float bboxMin[3];
/* 0x0DC */ float bboxMax[3];
/* 0x0E8 */ s32 shapeCount;
/* 0x0EC */ u32 polygonCount;
/* 0x0F0 */ u32 vertexPositionCount;
/* 0x0F4 */ u32 vertexPositionIndexCount;
/* 0x0F8 */ u32 vertexNormalCount;
/* 0x0FC */ u32 vertexNormalIndexCount;
/* 0x100 */ u32 vertexColorCount;
/* 0x104 */ u32 vertexColorIndexCount;
/* 0x108 */ u32 vertexTextureCoordinate0IndexCount;
/* 0x10C */ u32 vertexTextureCoordinate1IndexCount;
/* 0x110 */ u32 vertexTextureCoordinate2IndexCount;
/* 0x114 */ u32 vertexTextureCoordinate3IndexCount;
/* 0x118 */ u32 vertexTextureCoordinate4IndexCount;
/* 0x11C */ u32 vertexTextureCoordinate5IndexCount;
/* 0x120 */ u32 vertexTextureCoordinate6IndexCount;
/* 0x124 */ u32 vertexTextureCoordinate7IndexCount;
/* 0x128 */ u32 vertexTextureCoordinateCount;
/* 0x12C */ u32 textureCoordinateTransformCount;
/* 0x130 */ u32 samplerCount;
/* 0x134 */ u32 textureCount;
/* 0x138 */ u32 subshapeCount;
/* 0x13C */ u32 visibilityGroupCount;
/* 0x140 */ u32 groupTransformDataCount;
/* 0x144 */ s32 groupCount;
/* 0x148 */ s32 animCount;
/* 0x14C */ AnimPoseShape * shapes;
/* 0x150 */ void * polygons;
/* 0x154 */ void * vertexPositions;
/* 0x158 */ void * vertexPositionIndices;
/* 0x15C */ void * vertexNormals;
/* 0x160 */ void * vertexNormalIndices;
/* 0x164 */ void * vertexColors;
/* 0x168 */ void * vertexColorIndices;
/* 0x16C */ void * vertexTextureCoordinate0Indices;
/* 0x170 */ void * vertexTextureCoordinate1Indices;
/* 0x174 */ void * vertexTextureCoordinate2Indices;
/* 0x178 */ void * vertexTextureCoordinate3Indices;
/* 0x17C */ void * vertexTextureCoordinate4Indices;
/* 0x180 */ void * vertexTextureCoordinate5Indices;
/* 0x184 */ void * vertexTextureCoordinate6Indices;
/* 0x188 */ void * vertexTextureCoordinate7Indices;
/* 0x18C */ void * vertexTextureCoordinates;
/* 0x190 */ void * textureCoordinateTransforms;
/* 0x194 */ AnimSampler * samplers;
/* 0x198 */ AnimTexture * textures;
/* 0x19C */ void * subshapes;
/* 0x1A0 */ void * visibilityGroups;
/* 0x1A4 */ void * groupTransformData;
/* 0x1A8 */ AnimPoseGroup * groups;
/* 0x1AC */ AnimPoseData_AnimTableEntry * anims;
} AnimPoseData;
SIZE_ASSERT(AnimPoseData, 0x1b0)

typedef struct
{
/* 0x00 */ s32 inUse;
/* 0x04 */ s32 refCnt;
/* 0x08 */ FileEntry * file;
} TextureGroup;
SIZE_ASSERT(TextureGroup, 0xc)

typedef struct
{
/* 0x00 */ s32 inUse;
/* 0x04 */ s32 refCnt;
/* 0x08 */ FileEntry * file;
/* 0x0C */ s32 textureGroupId;
} AnimGroup;
SIZE_ASSERT(AnimGroup, 0x10)

typedef struct
{
/* 0x000 */ u32 flag;
/* 0x004 */ s32 paperPoseFlag; // typeFlags
/* 0x008 */ s32 paperPoseSharedCnt; // refCount
/* 0x00C */ s32 releaseType;
/* 0x010 */ s32 animGroupId;
/* 0x014 */ s32 curAnimIndex;
/* 0x018 */ OSTime startTime;
/* 0x020 */ f32 frmCounter;
/* 0x024 */ u8 unknown_0x24[0x028 - 0x024];
/* 0x028 */ OSTime pauseTime;
/* 0x030 */ s32 unknown_0x30;
/* 0x034 */ s32 unknown_0x34;
/* 0x038 */ f32 unknown_0x38;
/* 0x03C */ u8 unknown_0x3c[0x044 - 0x03c];
/* 0x044 */ s32 lastAnimFrame0; // upstream name, reset to -1 during refresh
/* 0x048 */ f32 unknown_0x48;
/* 0x04C */ f32 localTimeRate;
/* 0x050 */ Unk * vtxPositions;
/* 0x054 */ Unk * vtxPositionIndices;
/* 0x058 */ Unk * vtxNormals;
/* 0x05C */ Unk * vtxNormalIndices;
/* 0x060 */ s8 * visibilityGrps;
/* 0x064 */ s8 * visibilityGrps2;
/* 0x068 */ Unk * grpTransformData;
/* 0x06C */ f32 * bufferNode;
/* 0x070 */ TexTransform * texCoordTransforms;
/* 0x074 */ TexTransform * texAnimEntries;
/* 0x078 */ f32 unknown_0x78;
/* 0x07C */ f32 unknown_0x7c;
/* 0x080 */ u8 unknown_0x80[4];
/* 0x084 */ f32 unknown_0x84;
/* 0x088 */ s32 unknown_0x88;
/* 0x08C */ f32 loopTimes;
/* 0x090 */ OSTime paperStartTime;
/* 0x098 */ s32 paperPoseId; // -1 suppresses paper pose display
/* 0x09C */ s32 paperAnimIndex;
/* 0x0A0 */ u8 unknown_0xa0[0x0e8 - 0x0a0];
/* 0x0E8 */ void * gxFunc;
/* 0x0EC */ void * gxParam;
/* 0x0F0 */ u32 materialFlag;
/* 0x0F4 */ u32 flag_f4;
/* 0x0F8 */ u32 materialLightFlag;
/* 0x0FC */ GXColor materialEvtColor;
/* 0x100 */ GXColor materialEvtColor2;
/* 0x104 */ GXColor materialAnmColor;
/* 0x108 */ void * dispCallback2;
/* 0x10C */ void * dispParam2;
/* 0x110 */ f32 unknown_0x110;
/* 0x114 */ f32 unknown_0x114;
/* 0x118 */ f32 unknown_0x118;
/* 0x11C */ u8 unknown_0x11c[0x134 - 0x11c];
/* 0x134 */ s32 unknown_0x134;
/* 0x138 */ s32 * unknown_0x138;
/* 0x13C */ Mtx34 unknown_0x13c;
/* 0x16C */ AnimPoseDisplayCb * dispCallback;
/* 0x170 */ void * dispParam;
/* 0x174 */ SmartAllocation * worldPositions;
/* 0x178 */ s32 worldPositionCount;
/* 0x17C */ SmartAllocation * worldMatrices;
/* 0x180 */ s32 worldMatrixCount;
/* 0x184 */ u8 unknown_0x184[4];
} AnimPose;
SIZE_ASSERT(AnimPose, 0x188)

typedef struct
{
/* 0x000 */ AnimGroup * animGroups;
/* 0x004 */ s32 animGroupNum;
/* 0x008 */ TextureGroup * textureGroups;
/* 0x00C */ s32 textureGroupNum;
/* 0x010 */ AnimPose * animPose;
/* 0x014 */ s32 animPoseNum;
/* 0x018 */ AnimPose * currentPose;
/* 0x01C */ AnimPoseData_AnimData * currentAnim;
/* 0x020 */ AnimPoseData * currentData;
/* 0x024 */ SmartAllocation * paperImages[3];
/* 0x030 */ GXTexObj * paperTextures[3];
/* 0x03C */ Mtx34 paperMatrices[3];
/* 0x0CC */ Mtx34 * paperMtx[3];
/* 0x0D8 */ s32 unknown_0xd8;
/* 0x0DC */ s32 unknown_0xdc;
/* 0x0E0 */ s32 unknown_0xe0;
/* 0x0E4 */ u8 unknown_0xe4[4];
/* 0x0E8 */ s32 useSharedBuffer;
/* 0x0EC */ Vec3 * sharedBuffer;
/* 0x0F0 */ s32 bufferCapacity;
/* 0x0F4 */ s32 bufferCursor;
/* 0x0F8 */ Vec3 * sharedPositions;
/* 0x0FC */ Vec3 * sharedNormals;
/* 0x100 */ SmartAllocation * ag2tg;
/* 0x104 */ void * testHeap;
/* 0x108 */ void * testHeapNextFree;
/* 0x10C */ BOOL inBattle; // upstream interpretation of the release filter
} AnimWork; // Uncertain size
SIZE_ASSERT(AnimWork, 0x110)

DECOMP_STATIC(AnimWork * animdrv_wp)

AnimWork * animGetPtr();
OSTime animTimeGetTime(s32 releaseType);
DECOMP_STATIC(void * animdrv_testAlloc(u32 size))
void animInit();
void animMain();
s32 textureGroupEntry(const char * name);
s32 animGroupEntry(const char * filename);
void animPoseRefresh();
s32 animPoseEntry(const char * filename, s32 releaseType);
s32 animPaperPoseEntry(const char * filename, s32 releaseType);
s32 func_80042ec8(s32 groupId, const char * animName);
void animPosePeraOff(s32 id);
void animPoseSetLocalTimeRate(s32 id, f32 rate);
void animPoseSetLocalTime(s32 id, f32 frame);
void animPoseSetStartTime(s32 id, OSTime startTime);
BOOL animPoseSetAnim(s32 id, const char * animName, bool forceReset);
s32 animPaperPoseGetId(const char * filename, s32 releaseType);
void animPoseSetPaperAnimGroup(s32 id, const char * filename, BOOL enable);
void animPoseSetPaperAnim(s32 id, const char * name);
void func_80043b90(s32 id); // pause
void func_80043ca4(s32 id); // resume
UNKNOWN_FUNCTION(animPoseSetEffect)
UNKNOWN_FUNCTION(animPoseSetEffectAnim)
void animPoseSetGXFunc(s32 id, void * func, void * param);
f32 animPoseGetLoopTimes(s32 animPoseId);
UNKNOWN_FUNCTION(animPoseSetFlagF0On)
UNKNOWN_FUNCTION(animPoseSetFlagF0Off)
void animPoseSetFlagF4On(s32 poseId, u32 flag);
void animPoseSetFlagF4Off(s32 poseId, u32 flag);
void animPoseSetMaterialLightFlagOn(s32 animPoseId, u32 flag);
void animPoseSetMaterialLightFlagOff(s32 animPoseId, u32 flag);

void animPoseSetMaterialFlagOn(s32 animPoseId, u32 flag);

void animPoseSetMaterialFlagOff(s32 animPoseId, u32 flag);

GXColor animPoseGetMaterialEvtColor(s32 animPoseId);

u32 animPoseGetMaterialFlag(s32 animPoseId);

u32 animPoseGetFlagF4(s32 id);

void animPoseSetMaterialEvtColor(s32 animPoseId, GXColor color);

void animPoseSetMaterialAnmColor(s32 animPoseId, u8 r, u8 g, u8 b, u8 a);

void animPoseSetDispCallback2(s32 id, void * func, void * evt);

UNKNOWN_FUNCTION(func_800451c4)
void animPoseMain(s32 id);
// These views describe the accessed fields. Indices into bufferNode count floats.
typedef struct
{
    Vec3 translation;
    Vec3 scale;
    Vec3 rotation;
    Vec3 jointRotation;
} AnimJointTransform;
SIZE_ASSERT(AnimJointTransform, 0x30)

typedef struct
{
    Vec3 translation;
    Vec3 scale;
    Vec3 rotation;
    u8 unknown_0x24[0xc];
    Vec3 rotationPivot;
    Vec3 scalePivot;
    Vec3 rotationOffset;
    Vec3 scaleOffset;
} AnimNodeTransform;
SIZE_ASSERT(AnimNodeTransform, 0x60)

void pushGXModelMtx_TransformNode__(AnimNodeTransform * node);
void pushGXModelMtx_JointNode__(AnimJointTransform * node, f32 parentX, f32 parentY, f32 parentZ);
UNKNOWN_FUNCTION(func_80047170)
void animSetMaterial_Texture(s32 count, s32 * ids, AnimSampler * samplers, TexTransform * entries,
                             s32 textureCount, AnimTexture * textures, TextureGroup * group);
s32 animSetMaterial_ChangeTexture(s32 count, s32 * ids, AnimSampler * samplers, TexTransform * entries,
                                  s32 textureCount, AnimTexture * textures, s32 type,
                                  GXTexObj * obj, SmartAllocation * image, Mtx34 mtx);
void materialProc(s32 shape, s32 param2);
void renderProc(s32 shape, s32 param2);
void dispProc(s32 previous, s32 index, s32 param3, s32 param4, f32 param5);
void animPoseDraw(s32 id, s32 xluStage, f32 x, f32 y, f32 z, f32 rotY, f32 scale);
UNKNOWN_FUNCTION(_animPoseDrawMtx)
void animPoseDrawMtx(s32 id, Mtx34 mtx, s32 xluStage, f32 rotY, f32 scale);
void animSetPaperTexObj(GXTexObj * tex0, GXTexObj * tex1, GXTexObj * tex2,
                        SmartAllocation * image0, SmartAllocation * image1,
                        SmartAllocation * image2, s32 param7);
void animPoseRelease(s32 id);
void animPaperPoseRelease(s32 id);
void animPoseAutoRelease(s32 releaseType);
void animPaperPoseDisp(s32 cameraId, void * param);
void animPaperPoseDispSub(s32 param, AnimPose * pose);
UNKNOWN_FUNCTION(animPoseDisp_MakeExtTexture)
void animSetPaperTexMtx(Mtx34 mtx0, Mtx34 mtx1, Mtx34 mtx2);
u32 animGroupBaseAsync(const char * animPoseName, s32 param_2, FilemgrCallback * readDoneCb);
AnimPose * animPoseGetAnimPosePtr(s32 animPoseId);
AnimPoseData_AnimData * animPoseGetAnimDataPtr(s32 id);
AnimPoseData * animPoseGetAnimBaseDataPtr(s32 id);
AnimPoseData_AnimTableEntry * animPoseGetCurrentAnim(s32 id);
s32 func_8004ca08(s32 id, const char * name);
UNKNOWN_FUNCTION(func_8004caec)
UNKNOWN_FUNCTION(func_8004cd30)
UNKNOWN_FUNCTION(func_8004cfa8)
void fn_8004CE90(AnimPose * pose, Mtx34 mtx, f32 rotY, f32 scale);
void evalProc(s32 previous, s32 index);
void animPoseWorldPositionEvalOn(s32 id);
void animPoseWorldMatrixEvalOn(s32 id);
void animPoseSetDispCallback(s32 animPoseId, AnimPoseDisplayCb * cb, void * param);
UNKNOWN_FUNCTION(animPoseDrawShape)
UNKNOWN_FUNCTION(func_8004d96c)
s32 animPoseGetShapeIdx(s32 id, const char * name);
s32 animPoseGetGroupIdx(s32 id, const char * name);
s32 animPoseGetGroupIdxSubname(s32 id, const char * name);

CPP_WRAPPER_END()
