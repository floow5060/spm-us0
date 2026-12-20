/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Lookup, lead-byte and icon routines adapted with reference to the TTYD
    decompilation, src/driver/msgdrv.c. Copyright (c) 2019-2025 NWPlayer123.
    MIT license, see LICENSE-ttyd.txt. US0 differences checked against SPM.
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/dvdmgr.h>
#include <spm/msgdrv.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <msl/string.h>

extern "C" {

static MsgWork work;
static MsgWork * wp = &work;
extern const char * lbl_8056D7A8;
extern IconNameIdDef lbl_803C65B8[24];

void dvdCb(s32 result, DVDFileInfo * fileInfo);
s32 msg_compare(const MsgEntry * a, const MsgEntry * b);
bool _ismbblead(char c);

void dvdCb(s32 result, DVDFileInfo * fileInfo)
{
    (void) result;
    DVDMgrClose((DVDEntry *) fileInfo->commandBlock.userData);
    wp->discReadFinished = true;
}

// NOT_DECOMPILED fn_8002ECB4
// NOT_DECOMPILED msgdrvMain
// NOT_DECOMPILED msgLoad

void msgUnLoad(s32 slot)
{
    MsgFile * file = &wp->files[slot];
    file->size = 0;
    file->contents = NULL;
    file->messageCount = 0;
    file->messages = NULL;
}

// NOT_DECOMPILED fn_8002F260
// NOT_DECOMPILED msgSpeakerInit
// NOT_DECOMPILED msgMain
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

s32 msg_compare(const MsgEntry * a, const MsgEntry * b)
{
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
// NOT_DECOMPILED msgWindow_Entry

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
// NOT_DECOMPILED msgWindow_Clear_Main
// NOT_DECOMPILED msgWindow_disp
// NOT_DECOMPILED fn_8003440C
// NOT_DECOMPILED fn_800347F0

}
