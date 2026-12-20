/*
    Entry management and bounds adapted from doldecomp/ttyd src/driver/offscreendrv.c
    (NWPlayer123, MIT). See LICENSE-ttyd.txt. US0 uses one shared list.
*/

#include <common.h>
#include <spm/dispdrv.h>
#include <spm/mario.h>
#include <spm/offscreendrv.h>
#include <spm/system.h>
#include <wii/gx/GXFrameBuf.h>
#include <wii/gx/GXMisc.h>
#include <wii/gx/GXPixel.h>
#include <wii/os/OSCache.h>
#include <msl/string.h>

extern "C" {

GXRenderModeObj * fn_801A8898();

typedef struct
{
    s32 count;
    OffscreenEntry * entries;
} OffscreenWork;
SIZE_ASSERT(OffscreenWork, 8)

static OffscreenWork work;
static OffscreenWork * wp = &work;

void offscreenInit()
{
    wp->count = 10;
    wp->entries = (OffscreenEntry *) __memAlloc(HEAP_MAIN, wp->count * sizeof(OffscreenEntry));
}

void offscreenReset()
{
    memset(wp->entries, 0, wp->count * sizeof(OffscreenEntry));
}

s32 offscreenEntry(const char * name)
{
    s32 i, n;
    OffscreenEntry * entry;
    for (i = 0, n = wp->count, entry = wp->entries; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
            break;
    }
    if (i != n)
        __assert2("offscreendrv.c", 57, "i == n", "名前が重複(offscr) %s", name ? name : "no name\n");

    for (i = 0, entry = wp->entries; i < n; i++, entry++)
    {
        if (!(entry->flags & 1))
            break;
    }
    if (i >= n)
        __assert2("offscreendrv.c", 63, "i < n", "OFFSCREENのエントリ最大数 をこえた");
    if (strlen(name) >= OFFSCREEN_NAME_LENGTH)
        __assert2("offscreendrv.c", 65, "strlen(name) < OFFSCREEN_NAME_LENGTH",
                  "OFFSCREENの名前長い");

    entry->flags = 1;
    strcpy(entry->name, name);
    entry->left = 1020;
    entry->top = 1020;
    entry->right = 2;
    entry->bottom = 2;
    entry->prevLeft = 1020;
    entry->prevTop = 2;
    entry->prevRight = 2;
    entry->prevBottom = 2;
    entry->copyFormat = GX_TF_RGB5A3;
    entry->textureFormat = GX_TF_RGB5A3;
    entry->type = 1;
    return i;
}

void offscreenDisp(s32 cameraId, void * param)
{
    (void) param;
    s32 i, n;
    OffscreenEntry * entry;
    for (i = 0, n = wp->count, entry = wp->entries; i < n; i++, entry++)
    {
        if (!(entry->flags & 1) || !(entry->flags & 2) || cameraId != entry->type)
            continue;
        u16 width = (u16) (entry->right - entry->left);
        u16 height = (u16) (entry->bottom - entry->top);
        GXSetTexCopySrc(entry->left, entry->top, width, height);
        GXSetTexCopyDst(width, height, entry->copyFormat, false);
        u32 size = GXGetTexBufferSize(width, height, entry->copyFormat, false, 0);
        entry->allocation = smartAlloc(size, 3);
        GXSetZMode(true, GX_LEQUAL, true);
        GXCopyTex(entry->allocation->data, true);
        GXPixModeSync();
        DCFlushRange(entry->allocation->data,
                     GXGetTexBufferSize(width, height, entry->copyFormat, false, 0));
        GXInitTexObj(&entry->texture, entry->allocation->data, width, height, entry->textureFormat,
                     GX_CLAMP, GX_CLAMP, false);
        entry->flags |= 4;
        sysWaitDrawSync();
    }
}

void offscreenMain()
{
    s32 i, n;
    OffscreenEntry * entry;
    for (i = 0, n = wp->count, entry = wp->entries; i < n; i++, entry++)
    {
        if (entry->flags & 1)
        {
            entry->flags &= ~6;
            entry->prevLeft = entry->left;
            entry->prevTop = entry->top;
            entry->prevRight = entry->right;
            entry->prevBottom = entry->bottom;
            entry->left = 1020;
            entry->top = 1020;
            entry->right = 2;
            entry->bottom = 2;
        }
    }
    dispEntry(1, 14, 0.0f, offscreenDisp, NULL);
}

void offscreenAddBoundingBox(s32 id, u16 left, u16 top, u16 right, u16 bottom)
{
    if ((id >= 0 && id < wp->count) == false)
        __assert2("offscreendrv.c", 219, "(offscreenId >= 0 && offscreenId < wp->offscreen_num)",
                  "offscreenId が範囲外です。");
    if (right <= left)
        return;

    OffscreenEntry * entry = &wp->entries[id];
    if (!(entry->flags & 1))
        return;

    if (left >= 2)
        left -= 2;
    if (top >= 2)
        top -= 2;
    if (right <= fn_801A8898()->fbWidth - 2)
        right += 2;
    if (bottom <= fn_801A8898()->efbHeight - 2)
        bottom += 2;

    left -= left & 1;
    top -= top & 1;
    right += right & 1;
    bottom += bottom & 1;

    if (left < entry->left)
    {
        entry->left = left;
        entry->flags |= 2;
    }
    if (top < entry->top)
    {
        entry->top = top;
        entry->flags |= 2;
    }
    if (right > entry->right)
    {
        entry->right = right;
        entry->flags |= 2;
    }
    if (bottom > entry->bottom)
    {
        entry->bottom = bottom;
        entry->flags |= 2;
    }
}

BOOL fn_80034F84(s32 id, u16 * left, u16 * top, u16 * right, u16 * bottom)
{
    OffscreenEntry * entry = &wp->entries[id];
    if (!(entry->flags & 1))
        return false;
    if (!(entry->flags & 2))
        return false;
    *left = entry->left;
    *top = entry->top;
    *right = entry->right;
    *bottom = entry->bottom;
    return true;
}

void fn_80034FE0(s32 id, GXTexObj ** texture, SmartAllocation ** allocation)
{
    OffscreenEntry * entry = &wp->entries[id];
    if (!(entry->flags & 1))
    {
        *texture = NULL;
        *allocation = NULL;
        return;
    }
    if (!(entry->flags & 2))
    {
        *texture = NULL;
        *allocation = NULL;
        return;
    }
    if (!(entry->flags & 4))
    {
        *texture = NULL;
        *allocation = NULL;
        return;
    }
    *texture = &entry->texture;
    *allocation = entry->allocation;
}

s32 offscreenNameToId(const char * name)
{
    s32 i, n;
    OffscreenEntry * entry;
    for (i = 0, n = wp->count, entry = wp->entries; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
            break;
    }
    if (i >= n)
        __assert2("offscreendrv.c", 338, "i < n", "指定された名前のOFFSCREENはない\n [ %s ]", name);
    return i;
}

BOOL fn_80035100(const char * name)
{
    s32 i, n;
    OffscreenEntry * entry;
    for (i = 0, n = wp->count, entry = wp->entries; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
            break;
    }
    if (i >= n)
        return false;
    return true;
}

const char * fn_80035198(s32 id)
{
    return wp->entries[id].name;
}

OffscreenEntry * fn_800351B0(const char * name)
{
    s32 i, n;
    OffscreenEntry * entry;
    for (i = 0, n = wp->count, entry = wp->entries; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
            break;
    }
    if (i >= n)
        __assert2("offscreendrv.c", 393, "i < n",
                  "指定された名前のOFFSCREENはない\n [ %s ]\n %d %d %d\n %X %X %X %X",
                  name, marioGetPtr()->motionId, marioGetPtr()->prevMotionId,
                  marioGetPtr()->subMotionId, marioGetPtr()->flags, marioGetPtr()->miscFlags,
                  marioGetPtr()->dispFlags, marioGetPtr()->trigFlags);
    return entry;
}

void offscreenDelete(const char * name)
{
    s32 i, n;
    OffscreenEntry * entry;
    for (i = 0, n = wp->count, entry = wp->entries; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
            break;
    }
    if (i == n)
        __assert2("offscreendrv.c", 412, "i != n",
                  "リリース対象のオフスクリーン名がありません。\n[ %s ]", name);
    entry->flags = 0;
}

BOOL offscreenGetBoundingBox2(s32 id, u16 * left, u16 * top, u16 * right, u16 * bottom)
{
    OffscreenEntry * entry = &wp->entries[id];
    if (!(entry->flags & 1))
        return false;
    if (entry->prevLeft > entry->prevRight)
        return false;
    *left = entry->prevLeft;
    *top = entry->prevTop;
    *right = entry->prevRight;
    *bottom = entry->prevBottom;
    return true;
}

void offscreenSetEntryType(const char * name, u32 type)
{
    fn_800351B0(name)->type = (s32) type;
}

}
