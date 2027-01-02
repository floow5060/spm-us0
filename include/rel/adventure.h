#pragma once

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/filemgr.h>

typedef struct
{
    s32 poseId;
    FileEntry * texture;
    s32 state;
    EvtEntry * event;
    s32 eventId;
    s32 brightness;
    f32 textureX;
} AdventureWork;
SIZE_ASSERT(AdventureWork, 0x1C)

extern "C" AdventureWork * lbl_1_bss_218;
