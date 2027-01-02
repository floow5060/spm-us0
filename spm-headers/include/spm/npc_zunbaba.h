/*
    Handles Fracktail/Wracktail bossfight work
*/

#pragma once

#include <common.h>
#include <evt_cmd.h>
#include <spm/npcdrv.h>
#include <spm/evtmgr.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::npc_zunbaba)

USING(spm::npcdrv::NPCEntry)
USING(wii::mtx::Vec3)
USING(wii::mtx::Mtx34)

typedef struct
{
/* 0x0 */ const char * animPoseName;
/* 0x4 */ const char * animDefs[8];
} ZunbabaSegmentAnimNames;
SIZE_ASSERT(ZunbabaSegmentAnimNames, 0x24)

typedef struct
{
/* 0x000 */ u32 unused_0x0; // Might've been flags at one point
/* 0x004 */ s32 segmentId;
/* 0x008 */ s32 segmentType;
/* 0x00C */ s32 animPoseId;
/* 0x010 */ Unk unused_0x10;
/* 0x014 */ s32 antennaLightGroupIdx;
/* 0x018 */ Vec3 position;
/* 0x024 */ u8 unknown_0x24[0x40 - 0x24];
/* 0x040 */ f32 unknown_0x40;
/* 0x044 */ u8 unknown_0x44[0x74 - 0x44];
/* 0x074 */ Mtx34 mtx;
/* 0x0A4 */ u8 unknown_0xa4[0x130 - 0xa4];
} ZunbabaSegmentDef;
SIZE_ASSERT(ZunbabaSegmentDef, 0x130)
OFFSET_ASSERT(ZunbabaSegmentDef, position, 0x18)
OFFSET_ASSERT(ZunbabaSegmentDef, unknown_0x40, 0x40)
OFFSET_ASSERT(ZunbabaSegmentDef, mtx, 0x74)

typedef struct
{
/* 0x00 */ u32 unused_0x0; // Might've been flags at one point
/* 0x04 */ s32 segmentCount;
/* 0x08 */ ZunbabaSegmentDef * segments;
/* 0x0C */ s32 unknown_0xc;
/* 0x10 */ u8 unknown_0x10[0x48 - 0x10];
/* 0x48 */ s32 unknown_0x48;
/* 0x4C */ u8 unknown_0x4c[0x70 - 0x4c];
/* 0x70 */ s32 unknown_0x70;
/* 0x74 */ u8 unknown_0x74;
/* 0x75 */ u8 unknown_0x75[0x7c - 0x75];
/* 0x7C */ NPCEntry * npcEntry;
/* 0x80 */ s32 evtId;
} ZunbabaWork;
SIZE_ASSERT(ZunbabaWork, 0x84)
OFFSET_ASSERT(ZunbabaWork, unknown_0x48, 0x48)
OFFSET_ASSERT(ZunbabaWork, unknown_0x70, 0x70)
OFFSET_ASSERT(ZunbabaWork, unknown_0x74, 0x74)
OFFSET_ASSERT(ZunbabaWork, evtId, 0x80)

DECOMP_STATIC(ZunbabaWork * zunbaba_wp)
DECOMP_STATIC(ZunbabaSegmentAnimNames npcZunbabaSegmentAnimNames[8]) // Fracktail
DECOMP_STATIC(ZunbabaSegmentAnimNames npcZanbabaSegmentAnimNames[8]) // Wracktail

s32 npcZunbabaSegmentDispCb(ZunbabaSegmentDef * segment, s32 grpIdx, Mtx34 mtx);
s32 npcZunbabaHeadDispCb(ZunbabaSegmentDef * segment, s32 grpIdx, Mtx34 mtx);
void func_801da938(s32 p1, NPCEntry * npcEntry);
void func_801e0678(s32 type);

EVT_DECLARE_USER_FUNC(npc_zunbaba_init_work, 0)

CPP_WRAPPER_END()
