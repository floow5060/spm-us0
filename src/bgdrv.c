#include <common.h>
#include <msl/string.h>
#include <spm/memory.h>
#include <spm/offscreendrv.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/tpl.h>
#include <spm/filemgr.h>
#include <wii/os.h>
#include <spm/bgdrv.h>

extern "C" {

void fn_8004EB4C(s32 cameraId, void * param);
void fn_8004DF84();
void fn_8004DFBC();
s32 fn_8004DFF4(const char * name, s32 index);
s32 fn_8004E398(TPLHeader * tpl, s32 index);
void fn_8004E4F0(s32 index);
void fn_8004E5F8(GXColor colour);
void fn_8004E620(s32 index, GXColor colour);
void fn_8004E664(u32 flags);
void fn_8004E678(u32 flags);
void fn_8004E68C(s32 index);
void fn_8004E6A8(s32 index);
void fn_8004F424(s32 cameraId, void * param);

typedef struct
{
/* 0x00 */ TPLHeader * tpl;
/* 0x04 */ f32 u; // where the texture starts on the screen
/* 0x08 */ f32 v;
/* 0x0C */ GXColor colour;
/* 0x10 */ f32 scroll;
/* 0x14 */ f32 scrollSpeed; // per frame
} BgLayer;
SIZE_ASSERT(BgLayer, 0x18)

typedef struct
{
/* 0x000 */ u16 flags;
/* 0x004 */ u32 activeMask;
/* 0x008 */ u32 visibleMask;
/* 0x00C */ GXColor colour;
/* 0x010 */ GXColor clearColour;
/* 0x014 */ GXColorS10 addColour;
/* 0x01C */ s32 offscreenId;
/* 0x020 */ u8 unknown_0x20[0x50 - 0x20];
/* 0x050 */ BgLayer layers[18];
} BgWork;
SIZE_ASSERT(BgWork, 0x200)

extern BgWork * lbl_8056CF80;

void fn_8004DF84()
{
    memset(lbl_8056CF80, 0, sizeof(BgWork));
    lbl_8056CF80->offscreenId = -1;
}

void fn_8004DFBC()
{
    memset(lbl_8056CF80, 0, sizeof(BgWork));
    lbl_8056CF80->offscreenId = -1;
}

s32 fn_8004DFF4(const char * name, s32 index)
{
    BgLayer * layer = &lbl_8056CF80->layers[index];
    u32 bit = 1u << index;
    if (lbl_8056CF80->activeMask & bit)
        return 1;

    FileEntry * file = fileAsyncf(FILETYPE_GENERIC, NULL, "%s/bg/%s.tpl", getSpmarioDVDRoot(), name);
    if (file == NULL)
        return 0;
    if ((s32) file == -1)
    {
        lbl_8056CF80->flags |= 1;
        lbl_8056CF80->activeMask &= ~bit;
        lbl_8056CF80->clearColour = (GXColor) {0, 255, 0, 255};
        lbl_8056CF80->colour = (GXColor) {255, 255, 255, 255};
        lbl_8056CF80->addColour = (GXColorS10) {0, 0, 0, 0};
        return 1;
    }
    file = fileAllocf(FILETYPE_GENERIC, "%s/bg/%s.tpl", getSpmarioDVDRoot(), name);
    if (file == NULL || (s32) file == -1)
    {
        lbl_8056CF80->flags |= 1;
        lbl_8056CF80->activeMask &= ~bit;
        lbl_8056CF80->clearColour = (GXColor) {0, 255, 0, 255};
        lbl_8056CF80->colour = (GXColor) {255, 255, 255, 255};
        lbl_8056CF80->addColour = (GXColorS10) {0, 0, 0, 0};
        return 1;
    }

    layer->tpl = (TPLHeader *) __memAlloc(HEAP_MAP, (file->sp->size + 31) & ~31);
    memcpy(layer->tpl, file->sp->data, file->sp->size);
    DCFlushRange(layer->tpl, file->sp->size);
    fileFree(file);
    TPLBind(layer->tpl);

    lbl_8056CF80->flags |= 1;
    lbl_8056CF80->flags |= 2;
    lbl_8056CF80->flags |= 8;
    lbl_8056CF80->flags |= 0x100;
    lbl_8056CF80->activeMask |= bit;
    lbl_8056CF80->visibleMask |= bit;
    lbl_8056CF80->colour = (GXColor) {255, 255, 255, 255};
    lbl_8056CF80->addColour = (GXColorS10) {0, 0, 0, 0};
    layer->u = 0.0f;
    layer->v = 0.0f;
    layer->colour = (GXColor) {255, 255, 255, 255};
    return 1;
}

s32 fn_8004E398(TPLHeader * tpl, s32 index)
{
    BgLayer * layer = &lbl_8056CF80->layers[index];
    layer->tpl = tpl;
    TPLBind(tpl);
    lbl_8056CF80->flags |= 1;
    lbl_8056CF80->flags |= 2;
    lbl_8056CF80->flags |= 8;
    lbl_8056CF80->flags &= ~0x100;
    lbl_8056CF80->activeMask |= 1u << index;
    lbl_8056CF80->visibleMask |= 1u << index;
    lbl_8056CF80->colour = (GXColor) {255, 255, 255, 255};
    lbl_8056CF80->addColour = (GXColorS10) {0, 0, 0, 0};
    layer->u = 0.0f;
    layer->v = 0.0f;
    layer->colour = (GXColor) {255, 255, 255, 255};
    layer->scroll = 0.0f;
    layer->scrollSpeed = 0.0f;
    return 1;
}

void fn_8004E4F0(s32 index)
{
    if (index != -1)
    {
        BgLayer * layer = &lbl_8056CF80->layers[index];
        if ((lbl_8056CF80->activeMask & (1u << index)) && (lbl_8056CF80->flags & 0x100))
            __memFree(HEAP_MAP, layer->tpl);
        lbl_8056CF80->activeMask &= ~(1u << index);
        layer->tpl = NULL;
    }
    else
    {
        for (s32 i = 0; i < 18; i++)
            fn_8004E4F0(i);
    }
}

void fn_8004E5F8(GXColor colour)
{
    lbl_8056CF80->clearColour = colour;
}

void fn_8004E620(s32 index, GXColor colour)
{
    BgLayer * layer = &lbl_8056CF80->layers[index];
    if (lbl_8056CF80->activeMask & (1u << index))
        layer->colour = colour;
}

void fn_8004E664(u32 flags)
{
    lbl_8056CF80->flags = (u16) (lbl_8056CF80->flags | flags);
}

void fn_8004E678(u32 flags)
{
    lbl_8056CF80->flags = (u16) (lbl_8056CF80->flags & ~flags);
}

void fn_8004E68C(s32 index)
{
    lbl_8056CF80->visibleMask &= ~(1u << index);
}

void fn_8004E6A8(s32 index)
{
    lbl_8056CF80->visibleMask |= 1u << index;
}

// NOT_DECOMPILED fn_8004E6C4
// NOT_DECOMPILED fn_8004EB4C

void fn_8004F424(s32 cameraId, void * param)
{
    if (lbl_8056CF80->offscreenId == -1)
        return;

    u16 left, top, right, bottom;
    sysWaitDrawSync();
    GXClearBoundingBox();
    fn_8004EB4C(cameraId, param);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(lbl_8056CF80->offscreenId, left, top, right, bottom);
}

void func_8004f5c8(const char * name)
{
    lbl_8056CF80->offscreenId = offscreenNameToId(name);
}

// NOT_DECOMPILED func_8004f5f0

}
