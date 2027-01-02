#pragma once

#include <common.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>

CPP_WRAPPER(spm::search)

USING(spm::npcdrv::NPCEntry)
USING(spm::memory::SmartAllocation)
USING(wii::mtx::Vec3)

typedef struct
{
/* 0x00 */ s32 poseId;
/* 0x04 */ s32 state;
/* 0x08 */ f32 x;
/* 0x0C */ f32 y;
/* 0x10 */ f32 angle;
/* 0x14 */ f32 velocityX;
/* 0x18 */ f32 velocityY;
/* 0x1C */ s32 elapsed;
/* 0x20 */ s32 delay;
} SearchParticle;
SIZE_ASSERT(SearchParticle, 0x24)

typedef struct _SearchRecord
{
/* 0x00 */ u16 flags;
/* 0x02 */ u8 unknown_0x02[2];
/* 0x04 */ const char * groupName;
/* 0x08 */ u8 unknown_0x08[0x14 - 8];
/* 0x14 */ void (*bounds)(struct _SearchRecord * record, Vec3 * min, Vec3 * max);
/* 0x18 */ s32 poseId;
/* 0x1C */ struct _SearchRecord * self;
} SearchRecord;
SIZE_ASSERT(SearchRecord, 0x20)

typedef struct
{
/* 0x000 */ u16 flags;
/* 0x002 */ u8 unknown_0x002[2];
/* 0x004 */ s32 state;
/* 0x008 */ s32 unknown_0x008;
/* 0x00C */ u8 unknown_0x00c[0xc];
/* 0x018 */ s32 rumbleTimer;
/* 0x01C */ SmartAllocation * screenTexture;
/* 0x020 */ SmartAllocation * smallTexture;
/* 0x024 */ SearchParticle * particles;
/* 0x028 */ s32 poseId;
/* 0x02C */ u8 unknown_0x02c[4];
/* 0x030 */ u8 unknown_0x030;
/* 0x031 */ u8 unknown_0x031[3];
/* 0x034 */ const char * message;
/* 0x038 */ char msgBuf[32];
/* 0x058 */ u8 unknown_0x058[0x438 - 0x058];
/* 0x438 */ SearchRecord * records;
/* 0x43C */ s32 capacity;
/* 0x440 */ void * selectedObject;
/* 0x444 */ s32 selectedType;
/* 0x448 */ Vec3 selectedMin;
/* 0x454 */ Vec3 selectedMax;
/* 0x460 */ u32 savedGroupFlags;
/* 0x464 */ u8 unknown_0x464[0x494 - 0x464];
/* 0x494 */ f32 cursorX;
/* 0x498 */ f32 cursorY;
/* 0x49C */ u8 unknown_0x49c[0xc];
} SearchWork;
SIZE_ASSERT(SearchWork, 0x4a8)

DECOMP_STATIC(SearchWork * search_wp)

const char *searchGetNpcMsg(NPCEntry *npc);

CPP_WRAPPER_END()
