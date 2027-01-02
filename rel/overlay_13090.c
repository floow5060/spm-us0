// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/fontmgr.h>
#include <spm/msgdrv.h>
#include <spm/windowdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_1C958[];

enum
{
    OVERLAP = 6, LEFT_X = 24, TOP_Y = 25, RIGHT_X = 26, RIGHT_LIMIT = 27
};

s32 fn_1_13090(EvtEntry * script, bool isFirstCall);

s32 fn_1_13090(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 side = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    s32 parent = evtGetValue(script, args[2]);
    script->msgWindowId = msgWindow_Entry(msgSearch(name), NULL, (s16) (parent + 1));
    WindowEntry * window = windowGetPointer(script->msgWindowId);
    ((MsgSpeaker *) window->speakerSp->data)->msgName = name;
    ((MsgSpeaker *) window->speakerSp->data)->flags |= 0x1000;
    window->scale.x = FontGetMessageWidth(msgSearch(name)) + 60;

    if (side == 0)
    {
        if (parent == -1)
        {
            window->pos.x = lbl_1_rodata_1C958[LEFT_X];
            window->pos.y = lbl_1_rodata_1C958[TOP_Y];
        }
        else
        {
            window->pos.x = windowGetPointer(parent)->pos.x + windowGetPointer(parent)->scale.x
                          - lbl_1_rodata_1C958[OVERLAP];
            window->pos.y = windowGetPointer(parent)->pos.y - lbl_1_rodata_1C958[OVERLAP];
        }
    }
    else
    {
        if (parent == -1)
        {
            window->pos.x = lbl_1_rodata_1C958[RIGHT_X] - window->scale.x;
            window->pos.y = lbl_1_rodata_1C958[TOP_Y];
        }
        else
        {
            window->pos.x = lbl_1_rodata_1C958[OVERLAP] + (windowGetPointer(parent)->pos.x - window->scale.x);
            window->pos.y = windowGetPointer(parent)->pos.y - lbl_1_rodata_1C958[OVERLAP];
        }
    }
    if (window->pos.x + window->scale.x > lbl_1_rodata_1C958[RIGHT_LIMIT])
        window->pos.x = lbl_1_rodata_1C958[RIGHT_LIMIT] - window->scale.x;
    evtSetValue(script, args[3], script->msgWindowId);
    return EVT_RET_CONTINUE;
}

}
