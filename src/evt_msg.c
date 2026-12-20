/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/evt_msg.h>
#include <spm/evt_npc.h>
#include <spm/fairy.h>
#include <spm/guide.h>
#include <spm/itemdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/windowdrv.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>

extern "C" {

f32 fn_801C2834(NPCEntry * npc);
extern char lbl_804CA4C0[0xa00];
extern char lbl_804CC2C0[0xa00];

void evt_msg_init()
{
}

static inline f32 messageScreenLimit()
{
    CamEntry * cam = camGetPtr(CAM_ID_2D);
    return 300.0f * (gp->framebufferHeight * cam->aspect / 608.0f);
}

typedef void (SpeakerPosFunc)(NPCEntry * npc, Vec3 * pos);

s32 _evt_msg_print(EvtEntry * script, int isFirstCall, u32 flags, const char * msg, void * mainFunc,
                   const char * speaker)
{
    MarioWork * mario = NULL;
    NPCEntry * npc;
    const char * name;
    GuideWork * guide = NULL;
    FairyEntry * fairy = NULL;
    FairyEntry * extra = NULL;
    ItemEntry * item = NULL;
    Vec3 screen, player;
    if (isFirstCall)
    {
        const char * text;
        if (!(flags & 1))
        {
            text = msgSearch(msg);
            name = msg;
        }
        else
        {
            text = msg;
            name = "DIRECT";
        }

        script->printWindowId = msgWindow_Entry(text, (MsgSpeakerFunc *) mainFunc, (s16) script->msgPri);
        script->msgPri = 0;
        WindowEntry * window = windowGetPointer(script->printWindowId);
        ((MsgSpeaker *) window->speakerSp->data)->msgName = name;
        ((MsgSpeaker *) window->speakerSp->data)->script = script;

        npc = (NPCEntry *) script->ownerNPC;
        if (speaker != NULL && strcmp(speaker, "__guide__") == 0)
            guide = guideGetWork();
        else if (speaker != NULL && strcmp(speaker, "__fairy__") == 0)
            fairy = fairyIdToPtr(0);
        else if (speaker != NULL && strcmp(speaker, "__tmr__") == 0)
            extra = fairyGetExtra();
        else if (speaker != NULL && strcmp(speaker, "__mario__") == 0)
            mario = marioGetPtr();
        else if (speaker != NULL && (flags & 2))
            item = itemNameToPtr(speaker);
        else
            npc = speaker != NULL ? evtNpcNameToPtr(script, speaker) : NULL;

        u32 mode = (u32) script->msgTogeFlags & 0x1effffff;
        if (mode == 4)
            mode = 0;
        if (guide != NULL)
        {
            if (mode == 0)
            {
                window->speakerPos = guide->pos;
                window->speakerPos.y += 20.0f;
            }
            strcpy(((MsgSpeaker *) window->speakerSp->data)->npcName, "__guide__");
        }
        else if (fairy != NULL)
        {
            if (mode == 0)
            {
                window->speakerPos = fairy->position;
                window->speakerPos.y += 32.0f;
            }
            strcpy(((MsgSpeaker *) window->speakerSp->data)->npcName, "__fairy__");
        }
        else if (extra != NULL)
        {
            if (mode == 0)
            {
                window->speakerPos = extra->position;
                window->speakerPos.y += 32.0f;
            }
            strcpy(((MsgSpeaker *) window->speakerSp->data)->npcName, "__tmr__");
        }
        else if (mario != NULL)
        {
            if (mode == 0)
            {
                window->speakerPos = mario->position;
                window->speakerPos.y += marioGetHeight();
                if (mario->character == 2)
                {
                    window->speakerPos.x += 30.0f * sinf(DEG_TO_RAD(mario->dispDirectionCurrent));
                    window->speakerPos.z += -30.0f * cosf(DEG_TO_RAD(mario->dispDirectionCurrent));
                }
            }
            strcpy(((MsgSpeaker *) window->speakerSp->data)->npcName, "__mario__");
        }
        else if (item != NULL)
        {
            if (mode == 0)
            {
                Vec3 pos;
                pos = item->position;
                window->speakerPos = pos;
                window->speakerPos.y += 18.0f;
            }
            sprintf(((MsgSpeaker *) window->speakerSp->data)->npcName, "__item__%s", item->name);
        }
        else if (npc != NULL)
        {
            if (mode == 0)
            {
                SpeakerPosFunc * getPos = (SpeakerPosFunc *) npc->unknown_0x6cc;
                if (getPos != NULL)
                    getPos(npc, &window->speakerPos);
                else
                {
                    window->speakerPos = npc->position;
                    window->speakerPos.y += fn_801C2834(npc);
                }
                if (strcmp(npc->m_Anim.animPoseName, "p_wii_kuppa") == 0 ||
                    strcmp(npc->m_Anim.animPoseName, "p_wii_kuppa_e") == 0 ||
                    strcmp(npc->m_Anim.animPoseName, "p_wii_kuppa_w") == 0)
                {
                    window->speakerPos.x += 30.0f * npc->axisMovementUnit;
                }
                else if (strcmp(npc->m_Anim.animPoseName, "e_kamere") == 0)
                {
                    window->speakerPos.x += 40.0f * npc->axisMovementUnit;
                }
                else if (strcmp(npc->m_Anim.animPoseName, "e_smrb1") == 0 ||
                         strcmp(npc->m_Anim.animPoseName, "e_smrb2") == 0 ||
                         strcmp(npc->m_Anim.animPoseName, "e_smrb3") == 0)
                {
                    window->speakerPos.y -= fn_801C2834(npc) > 100.0f ? 80.0f : 0.0f;
                }
            }
            strcpy(((MsgSpeaker *) window->speakerSp->data)->npcName, npc->name);
        }

        switch (script->msgTogeFlags & 0x1effffff)
        {
            case 0:
            case 4:
                if (npc != NULL || guide != NULL || fairy != NULL || extra != NULL || mario != NULL || item != NULL)
                {
                    MarioWork * mp = marioGetPtr();
                    if (((u32) script->msgTogeFlags & 0x1effffff) == 4)
                        PSVECAdd(&window->speakerPos, &script->msgTogePos, &window->speakerPos);
                    getScreenPoint(&window->speakerPos, &screen);
                    if (window->type == 1)
                    {
                        window->speakerFlags = 7;
                    }
                    else if (fabs(screen.x) >= messageScreenLimit())
                    {
                        window->speakerFlags = 2;
                    }
                    else
                    {
                        getScreenPoint(&mp->position, &player);
                        if (screen.x < player.x)
                            window->speakerFlags = 3;
                        else
                            window->speakerFlags = 7;
                    }
                }
                break;
            case 1:
                window->speakerFlags = 0;
                break;
            case 2:
                window->speakerFlags = 7;
                window->speakerPos = script->msgTogePos;
                break;
            case 3:
                window->speakerFlags = 2;
                window->speakerPos = script->msgTogePos;
                break;
        }
        if (script->msgTogeFlags & 0x80000000)
        {
            window->speakerFlags = 3;
            if (script->msgTogeFlags & 0x40000000)
                window->speakerFlags |= 4;
            if (script->msgTogeFlags & 0x20000000)
                window->speakerFlags |= 8;
        }
        if (script->msgTogeFlags & 0x01000000)
            window->speakerFlags |= 0x10;
        script->msgTogeFlags = 0;
    }
    if (windowCheckID(script->printWindowId))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_msg_print(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    u32 flags = (u32) evtGetValue(script, args[0]);
    const char * msg = (const char *) evtGetValue(script, args[1]);
    void * mainFunc = (void *) evtGetValue(script, args[2]);
    const char * speaker = (const char *) evtGetValue(script, args[3]);
    return _evt_msg_print(script, isFirstCall, flags, msg, mainFunc, speaker);
}

static inline void formatMessage(char * buffer, u32 flags, const char * msg, s32 count, s32 * values)
{
    const char * format;
    if (flags & 1)
        format = msg;
    else
        format = msgSearch(msg);

    switch (count)
    {
        case 0:
            break;
        case 1:
            sprintf(buffer, format, values[0]);
            break;
        case 2:
            sprintf(buffer, format, values[0], values[1]);
            break;
        case 3:
            sprintf(buffer, format, values[0], values[1], values[2]);
            break;
        case 4:
            sprintf(buffer, format, values[0], values[1], values[2], values[3]);
            break;
    }
}

s32 evt_msg_print_insert(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 count = (args[-2] >> 16) - 5;
    u32 flags = (u32) evtGetValue(script, *args++);
    const char * msg = (const char *) evtGetValue(script, *args++);
    void * mainFunc = (void *) evtGetValue(script, *args++);
    const char * speaker = (const char *) evtGetValue(script, *args++);
    char buffer[0xa00];
    s32 values[4];
    for (s32 i = 0; i < count; i++)
        values[i] = evtGetValue(script, *args++);
    if (isFirstCall)
        formatMessage(buffer, flags, msg, count, values);
    return _evt_msg_print(script, isFirstCall, flags | 1, buffer, mainFunc, speaker);
}

s32 evt_msg_print_add(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    u32 flags = (u32) evtGetValue(script, args[0]);
    const char * msg = (const char *) evtGetValue(script, args[1]);
    if (isFirstCall)
    {
        if (!(flags & 1))
            msgWindow_Add(msgSearch(msg), script->printWindowId);
        else
            msgWindow_Add(msg, script->printWindowId);
    }
    return windowCheckID(script->printWindowId) ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 evt_msg_print_add_insert(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 count = (args[-2] >> 16) - 3;
    u32 flags = (u32) evtGetValue(script, *args++);
    const char * msg = (const char *) evtGetValue(script, *args++);
    char buffer[0xa00];
    s32 values[4];
    for (s32 i = 0; i < count; i++)
        values[i] = evtGetValue(script, *args++);

    if (isFirstCall)
    {
        formatMessage(buffer, flags, msg, count, values);
        msgWindow_Add(buffer, script->printWindowId);
    }
    if (windowCheckID(script->printWindowId))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_msg_continue(EvtEntry * script, bool isFirstCall)
{
    if (isFirstCall)
        msgWindow_Continue(script->printWindowId);
    if (windowCheckID(script->printWindowId))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_msg_repeat(EvtEntry * script, bool isFirstCall)
{
    if (isFirstCall)
        msgWindow_Repeat(script->printWindowId);
    if (windowCheckID(script->printWindowId))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_msg_close(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    msgWindow_ForceClose((const char *) evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_msg_select(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    u32 flags = (u32) evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    if (isFirstCall)
    {
        const char * msg;
        if (!(flags & 1))
            msg = msgSearch(name);
        else
        {
            msg = name;
            name = "DIRECT";
        }

        script->msgWindowId = msgWindow_Entry(msg, NULL, 20);
        WindowEntry * window = windowGetPointer(script->msgWindowId);
        MsgSpeaker * speaker = (MsgSpeaker *) window->speakerSp->data;
        speaker->msgName = name;
    }
    if (windowCheckID(script->msgWindowId))
        return EVT_RET_BLOCK_WEAK;

    WindowEntry * window = windowGetPointer(script->msgWindowId);
    MsgSpeaker * speaker = (MsgSpeaker *) window->speakerSp->data;
    script->lw[0] = speaker->selectionResult;
    windowDeleteID(script->msgWindowId);
    return EVT_RET_CONTINUE;
}

s32 evt_msg_toge(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 flags = evtGetValue(script, args[0]);
    script->msgTogeFlags = (script->msgTogeFlags & (s32) 0xe1000000) | flags;
    script->msgTogePos.x = evtGetFloat(script, args[1]);
    script->msgTogePos.y = evtGetFloat(script, args[2]);
    script->msgTogePos.z = evtGetFloat(script, args[3]);
    return EVT_RET_CONTINUE;
}

s32 evt_msg_togelr(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 direction = evtGetValue(script, script->pCurData[0]);
    script->msgTogeFlags |= (s32) 0x80000000;
    switch (direction)
    {
        case 0:
            break;
        case 1:
            script->msgTogeFlags |= 0x40000000;
            break;
        case 2:
            script->msgTogeFlags |= 0x20000000;
            break;
        case 3:
            script->msgTogeFlags |= 0x60000000;
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_msg_pri(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    script->msgPri = evtGetValue(script, script->pCurData[0]);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evtMsgFmtStr

s32 evt_msg_fmt_str(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = args[0];
    s32 output = args[1];
    const char * msg = (const char *) evtGetValue(script, args[2]);
    const char * value = (const char *) evtGetValue(script, args[3]);
    const char * format;
    switch (mode)
    {
        case 0:
            format = msgSearch(msg);
            break;
        case 1:
            format = msg;
            break;
    }
    strcpy(lbl_804CA4C0, format);
    evtMsgFmtStr(lbl_804CA4C0, value);
    evtSetValue(script, output, (s32) lbl_804CA4C0);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evtMsgFmtInt

s32 evt_msg_fmt_int(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = args[0];
    s32 output = args[1];
    const char * msg = (const char *) evtGetValue(script, args[2]);
    s32 value = evtGetValue(script, args[3]);
    const char * format;
    switch (mode)
    {
        case 0:
            format = msgSearch(msg);
            break;
        case 1:
            format = msg;
            break;
    }
    strcpy(lbl_804CC2C0, format);
    evtMsgFmtInt(lbl_804CC2C0, value);
    evtSetValue(script, output, (s32) lbl_804CC2C0);
    return EVT_RET_CONTINUE;
}

s32 fn_800FD2C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    evtSetValue(script, args[1], (s32) msgSearch(name));
    return EVT_RET_CONTINUE;
}

}
