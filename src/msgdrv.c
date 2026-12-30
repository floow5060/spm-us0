/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Lookup, lead-byte and icon routines adapted with reference to the TTYD
    decompilation, src/driver/msgdrv.c. Copyright (c) 2019-2025 NWPlayer123.
    MIT license, see LICENSE-ttyd.txt. US0 differences checked against SPM.
*/

#include <common.h>
#include <spm/sptexture.h>
#include <spm/spmario_snd.h>
#include <wii/os/OSTime.h>
#include <spm/icondrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/wpadmgr.h>
#include <wii/wpad.h>
#include <spm/system.h>
#include <msl/stdio.h>
#include <spm/animdrv.h>
#include <spm/dvdmgr.h>
#include <spm/msgdrv.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <msl/string.h>

extern "C" {

void fn_8003440C(WindowEntry * window);

static inline MsgSpeaker * getSpeaker(WindowEntry * window)
{
    return (MsgSpeaker *) window->speakerSp->data;
}

void fn_80039A64(u8 alpha, f32 x, f32 y, f32 width, f32 height);
BOOL fn_8002FBB0(SmartAllocation * speakerSp, u8 alpha, f32 x, f32 y);
void fn_800347F0(s32 cameraId, void * param);

extern const char * lbl_803C6830[8];
void fn_8002ECB4();
void fn_8002F260(const char * filename);

static MsgWork work;
static MsgWork * wp = &work;
extern const char * lbl_8056D7A8;
extern IconNameIdDef lbl_803C65B8[24];

void dvdCb(s32 result, DVDFileInfo * fileInfo);
void qsort(void * base, size_t count, size_t width, int (*compare)(const void *, const void *));
int msg_compare(const void * lhs, const void * rhs);
bool _ismbblead(char c);

void dvdCb(s32 result, DVDFileInfo * fileInfo)
{
    (void) result;
    DVDMgrClose((DVDEntry *) fileInfo->commandBlock.userData);
    wp->discReadFinished = true;
}

void fn_8002ECB4()
{
    wp->hoshi_2AnimPoseId = -1;
    for (s32 i = 0; i < 9; i++)
    {
        wp->files[i].contents = NULL;
        wp->files[i].messages = NULL;
    }

    const char * name = "global";
    MsgFile * file = &wp->files[0];
    char path[128];
    sprintf(path, "%s/%s/%s.txt", getSpmarioDVDRoot(), lbl_803C6830[gp->language], name);
    DVDEntry * entry = DVDMgrOpen(path, 2, 0);
    s32 length = DVDMgrGetLength(entry);
    wp->discReadFinished = false;
    wp->parseFinished = false;
    file->size = (u32) length;
    file->contents = (const char *) __memAlloc(HEAP_MAIN, (file->size + 31) & ~31);
    DVDMgrReadAsync(entry, (void *) file->contents, (s32) ((file->size + 31) & ~31), 0, dvdCb);
}

// NOT_DECOMPILED msgdrvMain
bool msgLoad(const char * textFileName, s32 slot)
{
    MsgFile * file = &wp->files[slot];
    file->messageCount = 0;
    file->size = 0;
    file->messages = NULL;

    char path[128];
    sprintf(path, "%s/%s/%s.txt", getSpmarioDVDRoot(), lbl_803C6830[gp->language], textFileName);
    FileEntry * entry = fileAsyncf(FILETYPE_GENERIC, NULL, path);
    if (entry == NULL)
        return false;
    if ((s32) entry == -1)
        return true;
    entry = fileAllocf(FILETYPE_GENERIC, path);
    if ((s32) entry == -1)
        return true;
    if (entry != NULL)
    {
        file->size = entry->sp->size;
        file->contents = (const char *) __memAlloc(HEAP_MAP, (file->size + 31) & ~31);
        memcpy((void *) file->contents, entry->sp->data, entry->sp->size);
        fileFree(entry);
    }

    MsgEntry * message;
    const char * p = file->contents;
    s32 i;
    s32 count;
    u32 offset;
    if (p == NULL)
    {
        file->messageCount = 0;
        file->size = 0;
    }
    else
    {
        // The text is a run of name and message strings, ended by an empty string.
        count = 0;
        while (*p != '\0')
        {
            p += strlen(p) + 1;
            count++;
        }
        file->messageCount = count / 2;
    }

    if (file->messageCount == 0)
    {
        file->messages = NULL;
    }
    else
    {
        offset = 0;
        file->messages = smartAlloc(file->messageCount * sizeof(MsgEntry), SMART_TYPE_1);
        p = file->contents;
        message = (MsgEntry *) file->messages->data;
        for (i = 0; i < file->messageCount; i++, message++)
        {
            message->nameOffset = offset;
            offset += strlen(p) + 1;
            p += strlen(p) + 1;
            message->contentsOffset = offset;
            offset += strlen(p) + 1;
            p += strlen(p) + 1;
        }
        lbl_8056D7A8 = file->contents;
        qsort(file->messages->data, (size_t) file->messageCount, sizeof(MsgEntry),
              msg_compare);
    }
    return true;
}

void msgUnLoad(s32 slot)
{
    MsgFile * file = &wp->files[slot];
    file->size = 0;
    file->contents = NULL;
    file->messageCount = 0;
    file->messages = NULL;
}

void fn_8002F260(const char * filename)
{
    char path[256];
    sprintf(path, "%s/%s/%s.txt", getSpmarioDVDRoot(), lbl_803C6830[gp->language], filename);
    fileAsyncf(FILETYPE_GENERIC, NULL, path);
}

// NOT_DECOMPILED msgSpeakerInit

static BOOL lbl_8056D7A0; // Set once a talking sound has been played in this update
extern const char ** lbl_803C66B8[14]; // Four talking sounds per group
extern const char * lbl_803C66F0[16]; // Sound for advancing to the next page

static inline bool messageAdvancePressed(SmartAllocation * speakerSp)
{
    MsgSpeaker * speaker = (MsgSpeaker *) speakerSp->data;
    if ((speaker->flags & 0x800) && (wpadGetButtonsPressed(0) & (WPAD_BTN_A | WPAD_BTN_2)))
        return true;
    return (wpadGetButtonsPressed(0) & (WPAD_BTN_1 | WPAD_BTN_2)) != 0;
}

// Remembers where a page starts, so that the player can scroll back to it.
static inline void addPageOffset(SmartAllocation * speakerSp, s32 offset)
{
    MsgSpeaker * speaker = (MsgSpeaker *) speakerSp->data;
    if (speaker->flags & 0x400)
        return;
    if (speaker->pageCount >= 110)
        return;
    if (speaker->pageCount != 0)
    {
        s32 last = speaker->pageCount - 1;
        if (speaker->pageOffsets[last] == offset)
            return;
    }
    speaker->pageOffsets[speaker->pageCount++] = offset;
}

// Plays a random talking sound, at most once per update.
static inline void playTalkSound(SmartAllocation * speakerSp)
{
    MsgSpeaker * speaker = (MsgSpeaker *) speakerSp->data;
    if (speaker->window->type == 1 || speaker->window->type == 15)
        return;
    if (lbl_8056D7A0)
        return;
    const char ** sounds = lbl_803C66B8[speaker->talkSfxGroup];
    spsndSFXOnVol(sounds[irand(3)], (s8) speaker->talkVolume);
    lbl_8056D7A0 = true;
}

// Advances a message: scrolling, input and the text cells that have become due.
// Returns 0 at the end, 1 when the window should pause, 2 while waiting for input and 3 otherwise.
s32 msgMain(SmartAllocation * speakerSp)
{
    MsgSpeaker * speaker = (MsgSpeaker *) speakerSp->data;
    MsgCell * cell;
    s32 i;
    lbl_8056D7A0 = false;

    if (speaker->flags & 2)
    {
        if (speaker->mainFunc != NULL)
            speaker->mainFunc(0, speakerSp);
        speaker->flags &= ~2;
        addPageOffset(speakerSp, 0);
    }

    if (speaker->unknown_0x24 > speaker->unknown_0x28)
    {
        speaker->unknown_0x28 +=
            0.36f * OSTicksToMilliseconds(gp->time - speaker->messageStartTime);
        if (!(speaker->flags & 0x80) && messageAdvancePressed(speakerSp))
            speaker->flags |= 4;
        if (!(speaker->flags & 0x10) && (speaker->flags & 4))
        {
            speaker->unknown_0x28 +=
                0.36f * OSTicksToMilliseconds(gp->time - speaker->messageStartTime);
        }
        if (speaker->unknown_0x24 < speaker->unknown_0x28)
            speaker->unknown_0x28 = speaker->unknown_0x24;
        speaker->messageStartTime = gp->time;
        return 3;
    }

    switch (speaker->unknown_0xa)
    {
        case 1:
            return 2;

        case 2:
            speaker->unknown_0xc = 1;
            speaker->unknown_0x8++;
            speaker->unknown_0xa = 0;
            if (lbl_803C66F0[speaker->talkSfxGroup] != NULL)
                spsndSFXOnVol(lbl_803C66F0[speaker->talkSfxGroup], (s8) speaker->talkVolume);
            speaker->unknown_0x20 += 100;
            if (speaker->mainFunc != NULL)
                speaker->mainFunc(3, speakerSp);
            break;

        default:
        {
            u32 elapsed = (u32) OSTicksToMilliseconds(gp->time - speaker->messageStartTime);
            if (!(speaker->flags & 0x80) && messageAdvancePressed(speakerSp))
                speaker->flags |= 4;
            if (!(speaker->flags & 0x10) && (speaker->flags & 4))
                elapsed *= 100;
            speaker->unknown_0x20 += elapsed;
            break;
        }
    }
    speaker->messageStartTime = gp->time;

    cell = &speaker->cells[speaker->unknown_0x10];
    for (i = speaker->unknown_0x10; i < 2560; i++, cell++)
    {
        if (cell->time > speaker->unknown_0x20)
            break;

        switch (cell->code)
        {
            case 0xffff: // end
                if (speaker->mainFunc != NULL)
                    speaker->mainFunc(1, speakerSp);
                speaker->unknown_0x10 = i;
                return 0;

            case 0xfffe: // wait for input
                if (cell->unknown_0x06 == speaker->unknown_0x8)
                {
                    speaker->unknown_0xa = 1;
                    speaker->unknown_0x20 = cell->time;
                    speaker->flags &= ~4;
                    if (speaker->mainFunc != NULL)
                        speaker->mainFunc(2, speakerSp);
                }
                break;

            case 0xfffd: // scroll
                speaker->unknown_0x24 -= cell->unknown_0x08;
                speaker->unknown_0x20 = cell->time;
                addPageOffset(speakerSp, speaker->unknown_0x24);
                break;

            case 0xfffc: // pause the window
                speaker->unknown_0x10 = i + 1;
                speaker->unknown_0x20 = cell->time;
                speaker->flags &= ~4;
                return 1;

            case 0xfffb:
                if (speaker->mainFunc != NULL)
                    speaker->mainFunc(4, speakerSp);
                break;

            case 0xfffa:
                speaker->talkSfxGroup = (s32) cell->value;
                break;

            case 0xfff9:
                speaker->talkVolume = (u8) cell->value;
                break;

            case 0xfff8:
            case 0xfff4:
                break;

            case 0xfff5: // turn skipping off or on
                if (cell->value != 0)
                {
                    speaker->flags |= 0x80;
                    speaker->flags &= ~4;
                    speaker->unknown_0x20 = cell->time;
                }
                else
                {
                    speaker->flags &= ~0x80;
                }
                break;

            case 0xfff1:
                spsndSFXOn(*cell->sound);
                break;

            case 0xfff0:
            {
                Vec3 pos;
                pos.x = cell->unknown_0x06;
                pos.y = cell->unknown_0x08;
                pos.z = cell->unknown_0xa;
                spsndSFXOn_3D(*cell->sound, &pos);
                break;
            }

            default:
                if (speaker->mainFunc != NULL)
                    speaker->mainFunc(5, speakerSp);
                if (cell->value & 0x10)
                {
                    playTalkSound(speakerSp);
                }
                else if (cell->value & 8)
                {
                    MsgSpeaker * talker = (MsgSpeaker *) speakerSp->data;
                    if (talker->window->type != 3)
                        talker->talkPoseTime = 15;
                    playTalkSound(speakerSp);
                }
                break;
        }
    }
    speaker->unknown_0x10 = i;
    if (speaker->unknown_0xa != 0)
        return 2;
    return 3;
}
// NOT_DECOMPILED fn_8002FBB0
// NOT_DECOMPILED fn_8003087C

void msgDispKeyWait_render(s32 stage)
{
    AnimWork * anim = animGetPtr();
    GXSetZMode(true, GX_ALWAYS, false);
    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(false);
    GXSetAlphaCompare(GX_GEQUAL, 128, GX_AOP_OR, GX_NEVER, 0);
    anim->unknown_0xe0 = stage;
}

// NOT_DECOMPILED msgAnalize

int msg_compare(const void * lhs, const void * rhs)
{
    const MsgEntry * a = (const MsgEntry *) lhs;
    const MsgEntry * b = (const MsgEntry *) rhs;
    s32 cmp = strcmp(lbl_8056D7A8 + a->nameOffset, lbl_8056D7A8 + b->nameOffset);
    if (cmp > 0)
        return 1;
    return cmp < 0 ? -1 : 0;
}

// NOT_DECOMPILED msgSearch

const char * msgSearchNoFallback(const char * msgName)
{
    MsgEntry * messages;
    for (s32 i = 0; i < 9; i++)
    {
        MsgFile * file = &wp->files[i];
        if (file->messages == NULL)
            continue;
        messages = (MsgEntry *) file->messages->data;
        s32 high, low;
        low = 0;
        high = file->messageCount;
        while (high >= low)
        {
            s32 index = (low + high) / 2;
            if (index >= file->messageCount)
                break;
            s32 cmp = strcmp(msgName, file->contents + messages[index].nameOffset);
            if (cmp == 0)
                return file->contents + messages[index].contentsOffset;
            if (cmp < 0)
                high = index - 1;
            if (cmp >= 0)
                low = index + 1;
        }
    }
    return NULL;
}

bool _ismbblead(char c)
{
    if (gp->language != 0)
        return false;
    u8 byte = (u8) c;
    if ((byte >= 0x81 && byte <= 0x9f) || (byte >= 0xe0 && byte <= 0xfc))
        return true;
    return false;
}

const char * msgGetCommand(const char * command, char * tagOut, char * valueOut)
{
    bool readingValue = false;
    for (s32 i = 0; i < 128; i++, command++)
    {
        switch (*command)
        {
            case '>':
                if (!readingValue)
                    *tagOut = '\0';
                else
                    *valueOut = '\0';
                return command + 1;
            case ' ':
                if (!readingValue)
                {
                    *tagOut = '\0';
                    readingValue = true;
                }
                else
                {
                    *valueOut++ = *command;
                }
                break;
            default:
                if (!readingValue)
                    *tagOut++ = *command;
                else
                    *valueOut++ = *command;
                break;
        }
    }
    return NULL;
}

s32 msgIconStr2ID(const char * iconStr)
{
    IconNameIdDef * icon = lbl_803C65B8;
    for (u32 i = 0; i < 24; i++, icon++)
    {
        if (strcmp(icon->name, iconStr) == 0)
            return lbl_803C65B8[i].iconId;
    }
    return -1;
}

// NOT_DECOMPILED msgSetTalkPose
// NOT_DECOMPILED msgSetStayPose

s32 msgWindow_Entry(const char * msg, MsgSpeakerFunc * mainFunc, s16 priority)
{
    WindowEntry * window;
    s32 id = windowEntry(priority);
    window = windowGetPointer(id);
    window->mainFunc = msgWindow_Main;
    window->deleteFunc = msgWindow_Delete;
    window->state = 5;
    window->type = -1;
    window->flags |= 2;
    // The message can set the window type.
    window->speakerSp = msgSpeakerInit(msg, mainFunc, window);
    MsgSpeaker * speaker = getSpeaker(window);
    speaker->talkPoseTime = 0;
    speaker->isInTalkPose = 0;

    switch (window->type)
    {
        case 10:
            window->mainFunc = msgWindow_Clear_Main;
            // Fall through
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
        case 14:
            if (!(window->flags & 4))
            {
                window->pos.x = -280.0f;
                window->pos.y = 225.0f;
                window->scale.x = 560.0f;
                window->scale.y = 176.0f;
            }
            break;

        case 5:
        case 15:
            window->mainFunc = fn_8003440C;
            window->pos.x = -getSpeaker(window)->unknown_0xf244 / 2;
            window->pos.y = getSpeaker(window)->unknown_0xf246;
            window->scale.x = getSpeaker(window)->unknown_0xf244;
            window->scale.y = (s16) (getSpeaker(window)->selectionCount * 32 + 52);
            getSpeaker(window)->selectionResult = (s8) getSpeaker(window)->unknown_0xf241;
            speaker->selectionCursorY = window->pos.y - (speaker->selectionResult * 31 + 58);
            break;

        case 1:
        {
            GXTexObj texture;
            sptextureGet(5, &texture);
            window->priority = 10;
            if (gp->language == 0)
            {
                window->scale.x = 0.7f * GXGetTexObjWidth(&texture);
                window->scale.y = 0.7f * GXGetTexObjHeight(&texture);
            }
            else
            {
                window->scale.x = 0.9f * GXGetTexObjWidth(&texture);
                window->scale.y = 0.9f * GXGetTexObjHeight(&texture);
            }
            break;
        }
    }
    return id;
}

void msgWindow_Delete(WindowEntry * window)
{
    if (window->speakerSp != NULL)
    {
        smartFree(window->speakerSp);
        window->speakerSp = NULL;
    }
}

void msgWindow_Add(const char * msg, s32 windowId)
{
    WindowEntry * window = windowGetPointer(windowId);
    SmartAllocation * speakerSp = window->speakerSp;
    MsgSpeaker * speaker = (MsgSpeaker *) speakerSp->data;
    speaker->messageStartTime = gp->time;
    msgAnalize(speakerSp, msg);
    window->state = 1;
    window->flags |= 2;
}

// NOT_DECOMPILED msgWindow_Continue

void msgWindow_Repeat(s32 windowId)
{
    WindowEntry * window = windowGetPointer(windowId);
    window->state = 1;
    window->flags |= 2;
    MsgSpeaker * speaker = (MsgSpeaker *) window->speakerSp->data;
    speaker->messageStartTime = gp->time;
    speaker->openTime = gp->time;
    speaker->unknown_0x20 = 0;
    speaker->unknown_0x24 = 0;
    speaker->unknown_0x28 = 0;
    speaker->unknown_0x10 = 0;
}

static inline void closeMessages(const char * name, bool all)
{
    for (s32 i = 0; i < WINDOW_MAX; i++)
    {
        WindowEntry * window = windowGetPointer(i);
        if (!window->flags || !window->state || window->speakerSp == NULL)
            continue;
        MsgSpeaker * speaker = (MsgSpeaker *) window->speakerSp->data;
        if (speaker->msgName == NULL)
            continue;
        if (all || strcmp(speaker->msgName, name) == 0)
        {
            window->state = 7;
            msgSetStayPose(window->speakerSp);
        }
    }
}

void msgWindow_ForceClose(const char * messageName)
{
    closeMessages(messageName, false);
}

void msgWindow_ForceCloseAll()
{
    closeMessages(NULL, true);
}

// NOT_DECOMPILED msgWindow_Main

void msgWindow_Clear_Main(WindowEntry * window)
{
    MsgSpeaker * speaker = (MsgSpeaker *) window->speakerSp->data;
    switch (window->state)
    {
        case 5:
            window->state = 1;
            window->lastUpdateTime = gp->time;
            speaker->openTime = gp->time;
            speaker->messageStartTime = gp->time;
            // fall through
        case 1:
        case 2:
        case 3:
        case 6:
            window->flags |= 2;
            if (window->alpha < 255)
            {
                window->alpha = (s16) (OSTicksToMilliseconds(gp->time - window->lastUpdateTime) * 255 / 200);
                if (window->alpha > 255)
                    window->alpha = 255;
            }

            if (window->state == 2)
                break;
            if (window->state == 3)
            {
                if (messageAdvancePressed(window->speakerSp))
                {
                    window->state = 1;
                    speaker->unknown_0xa = 2;
                }
            }
            else
            {
                switch (msgMain(window->speakerSp))
                {
                    case 3:
                        // Keep the current window state while the message is active.
                        break;
                    case 0:
                        window->state = 7;
                        window->lastUpdateTime = gp->time;
                        msgSetStayPose(window->speakerSp);
                        break;
                    case 1:
                        window->state = 2;
                        window->flags &= ~2;
                        msgSetStayPose(window->speakerSp);
                        break;
                    case 2:
                        window->state = 3;
                        break;
                }
            }
            break;

        case 7:
            if (window->alpha == 0)
            {
                windowDelete(window);
                return;
            }
            window->alpha = (s16) (255 - OSTicksToMilliseconds(gp->time - window->lastUpdateTime) * 255 / 200);
            if (window->alpha <= 0)
                window->alpha = 0;
            break;
    }

    dispEntry(CAM_ID_2D, 4, -(f32) window->priority + 400.0f, msgWindow_disp, window);
}

// NOT_DECOMPILED msgWindow_disp
// NOT_DECOMPILED fn_8003440C

// Draws the cursor of a selection window, moving it part of the way to the selected line.
static inline void dispSelectionCursor(WindowEntry * window, MsgSpeaker * speaker, Vec3 * pos,
                                       f32 offsetX, s32 iconId)
{
    pos->x = offsetX + window->pos.x;
    speaker->selectionCursorY +=
        0.3f * (window->pos.y - (speaker->selectionResult * 31 + 58) - speaker->selectionCursorY);
    pos->y = speaker->selectionCursorY;
    pos->z = 0.0f;
    iconDispGxAlpha(1.0f, pos, 20, iconId, (u8) window->alpha);
}

// Draws the selection window and its cursor.
void fn_800347F0(s32 cameraId, void * param)
{
    (void) cameraId;
    WindowEntry * window = (WindowEntry *) param;
    MsgSpeaker * speaker = (MsgSpeaker *) window->speakerSp->data;
    GXSetFog(GX_FOG_NONE, (GXColor) {0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 0.0f);
    switch (window->type)
    {
        case 5:
            windowDispGX_ItemBox(51, (GXColor) {255, 255, 255, (u8) window->alpha}, window->pos.x,
                                 window->pos.y, window->scale.x, window->scale.y, 30.0f);
            break;
        case 15:
            fn_80039A64((u8) window->alpha, window->pos.x, window->pos.y, window->scale.x,
                        window->scale.y);
            break;
    }
    fn_8002FBB0(window->speakerSp, (u8) window->alpha, 40.0f + window->pos.x,
                window->pos.y - 25.0f);
    // US0 icon numbers differ from some of the regional enum annotations.
    Vec3 pos;
    if (window->type == 5)
        dispSelectionCursor(window, speaker, &pos, 2.0f, 179);
    else
        dispSelectionCursor(window, speaker, &pos, 20.0f, 336);
}

}
