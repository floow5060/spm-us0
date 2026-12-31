#pragma once

#include <common.h>
#include <wii/mtx.h>
#include <wii/gx.h>

CPP_WRAPPER(spm::fadedrv)

USING(wii::mtx::Vec3)
USING(wii::gx::GXColor)

typedef struct {
/* 0x00 */ u16 flags;
/* 0x02 */ u8 unknown_0x2[0x4 - 0x2];
/* 0x04 */ s32 transitionType;
/* 0x08 */ u8 unknown_0x8[0x10 - 0x8];
/* 0x10 */ s32 entryP2Sign;
/* 0x14 */ s32 entryP2;
/* 0x18 */ u8 unknown_0x18[0x20 - 0x18];
/* 0x20 */ Vec3 fadeCenterPosition;
/* 0x2C */ u8 unknown_0x2c[0x68 - 0x2c];
/* 0x68 */ const char * animPoseName;
/* 0x6C */ u8 unknown_0x6c[0x70 - 0x6c];
/* 0x70 */ s32 animPoseAnimName;
/* 0x74 */ s32 unkAnimposeId;
/* 0x78 */ s32 unkAnimPaperPoseId;
/* 0x7c */ u8 unknown_0x7c[0x80 - 0x7c];
/* 0x80 */ void * ip;
/* 0x84 */ u8 unknown_0x84[0x88 - 0x84];
/* 0x88 */ s32 unknown_0x88;
/* 0x8C */ u8 unknown_0x8c[0x90 - 0x8c];
} FadeEntry;
SIZE_ASSERT(FadeEntry, 0x90)

typedef struct {
/* 0x000 */ u16 flags; // 0x8000: fn_80067470 draws black instead of white
/* 0x002 */ u8 unknown_0x2[0x8 - 0x2];
/* 0x008 */ FadeEntry entries[4];
/* 0x248 */ s32 unknown_0x248; // index of the entry tested by fadeIsFinish, -1 for none
/* 0x24C */ s32 mapChangeInTransition;
/* 0x250 */ s32 mapChangeOutTransition;
/* 0x254 */ s32 fadeOutTime;
/* 0x258 */ s32 fadeInTime;
/* 0x25c */ u8 unknown_025c[0x260 - 0x25c];
} FadeWork;
SIZE_ASSERT(FadeWork, 0x260)

DECOMP_STATIC(FadeWork * fadedrv_wp)

void fadeInit();
void fadeEntry(s32 transitionType, s32 lengthMsec, GXColor colour);
UNKNOWN_FUNCTION(func_80066558)
void fadeMain();
UNKNOWN_FUNCTION(func_80066e4c)
UNKNOWN_FUNCTION(func_80067588)
bool fadeIsFinish();
UNKNOWN_FUNCTION(func_80067824)
UNKNOWN_FUNCTION(func_8006783c)
s32 fadeGetMapChangeInTransition();
s32 fadeGetMapChangeOutTransition();

/*
    Stores the next map transition for callers of fadeEntry in map changes and minigames.
    Callers retrieve it through a getter. The fade driver does not apply the transition
    when this function runs.
*/
void fadeSetMapChangeTransition(s32 in, s32 out);

s32 fadeGetFadeOutLength();
s32 fadeGetFadeInLength();
void fadeSetTransitionLengths(s32 out, s32 in);
UNKNOWN_FUNCTION(func_80067928)
UNKNOWN_FUNCTION(func_800679d0)
UNKNOWN_FUNCTION(func_800679d8)

CPP_WRAPPER_END()