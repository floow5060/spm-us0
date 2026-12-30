/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/evt_door.h>
#include <spm/evt_npc.h>
#include <spm/fadedrv.h>
#include <spm/filemgr.h>
#include <spm/hud.h>
#include <spm/map_data.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#include <spm/seq_game.h>
#include <spm/setup_data.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <msl/string.h>
#include <wii/mtx.h>

extern "C" {

s32 fn_80102604(EvtEntry * script, bool isFirstCall);
void fn_800678C0();
void spsndSetPosDirListener(Vec3 * pos, Vec3 * target, f32 angle);

typedef struct
{
    char mapNames[64][8];
    s32 mapCount;
    s32 index;
    s32 stage;
    s32 depth;
    char poseNames[64][64];
    s32 poseCount;
    u8 unknown_0x1214[4];
} PreloadWork;
SIZE_ASSERT(PreloadWork, 0x1218)

static PreloadWork preload;
static PreloadWork * wp = &preload;

// US0 assumes at most 64 connected maps and names that fit their slots.
static inline void addPoseName(const char * name)
{
    PreloadWork * work = wp;
    s32 count = work->poseCount;
    for (s32 i = 0; i < count; i++)
    {
        if (strcmp(name, work->poseNames[i]) == 0)
            return;
    }
    if (strncmp(name, "p_wii_", strlen("p_wii_")) == 0)
        return;
    if (work->poseCount < 64)
        strcpy(wp->poseNames[work->poseCount++], name);
}

static inline void addMapName(const char * name)
{
    if (name == NULL)
        return;
    if (strcmp(name, gp->mapName) == 0 || strncmp(name, gp->mapName, 3) != 0)
        return;

    PreloadWork * work = wp;
    s32 count = work->mapCount;
    for (s32 i = 0; i < count; i++)
    {
        if (strcmp(name, work->mapNames[i]) == 0)
            return;
    }
    strcpy(wp->mapNames[work->mapCount++], name);
}

void fn_8017B970(EvtScriptCode * script);
void fn_8017BD7C();
void fn_8017C148(const char * mapName);

void fn_8017B970(EvtScriptCode * script)
{
    if (script == NULL)
        return;

    // Map scripts contain a terminating END_EVT and valid argument counts.
    while (true)
    {
        s32 opcode = *script & 0xffff;
        u32 count = (u32) *script >> 16;
        if (opcode == EVT_OPC_END_EVT)
            break;

        if (wp->depth < 1 && opcode == EVT_OPC_RUN_CHILD_EVT && script[1] < EVTDAT_ADDR_MAX)
        {
            wp->depth++;
            fn_8017B970((EvtScriptCode *) script[1]);
            wp->depth--;
        }
        if (opcode == EVT_OPC_USER_FUNC)
        {
            if (script[1] == (EvtScriptCode) evt_npc_entry && script[3] < EVTDAT_ADDR_MAX)
                addPoseName((const char *) script[3]);
            if (script[1] == (EvtScriptCode) fn_80102604 && script[3] < EVTDAT_ADDR_MAX)
            {
                NPCPartDef * part = (NPCPartDef *) script[3];
                if (part->animPoseName != NULL)
                    addPoseName(part->animPoseName);
            }
        }
        script += count + 1;
    }
}

void seqGameReadConnectedMapNames()
{
    memset(wp, 0, sizeof(*wp));
    wp->mapCount = 0;

    DokanDesc * pipes = evt_door_get_dokan_descs();
    for (s32 i = 0; i < evt_door_get_dokan_desc_num(); i++, pipes++)
        addMapName(pipes->destMapName);

    MapDoorDesc * doors = evt_door_get_map_door_descs();
    for (s32 i = 0; i < evt_door_get_map_door_desc_num(); i++, doors++)
        addMapName(doors->destMapName);

    wp->depth = 0;
    wp->poseCount = 0;
    for (s32 i = 0; i < wp->mapCount; i++)
    {
        EvtScriptCode * script = mapDataEvtPtr(wp->mapNames[i]);
        if (script != NULL)
            fn_8017B970(script);
    }
}

void fn_8017BD7C()
{
    if (!fadeIsFinish())
        return;
    if (marioKeyOffChk())
        return;
    if (marioCtrlOffChk())
        return;

    s32 i;
    switch (wp->stage)
    {
        case 0:
            wp->stage++;
            wp->index = 0;
            break;
        case 1:
            for (i = wp->index; i < wp->mapCount; i++)
            {
                if (strcmp(gp->mapName, wp->mapNames[i]) == 0)
                {
                    wp->index++;
                    continue;
                }
                if (fileAsyncf(FILETYPE_GENERIC, NULL, "%s/%s.bin", getMapdataDvdRoot(), wp->mapNames[i]))
                    wp->index++;
                break;
            }
            if (i >= wp->mapCount)
            {
                wp->stage++;
                wp->index = 0;
            }
            break;
        case 2:
            for (i = wp->index; i < wp->mapCount; i++)
            {
                if (strcmp(gp->mapName, wp->mapNames[i]) == 0)
                {
                    wp->index++;
                    continue;
                }
                FileEntry * file = fileAsyncf(FILETYPE_GENERIC, NULL, "%s/setup/%s.dat", getSpmarioDVDRoot(),
                                              wp->mapNames[i]);
                if (file == NULL)
                    break;
                if (file == (FileEntry *) -1)
                {
                    wp->index++;
                    continue;
                }
                file = fileAllocf(FILETYPE_GENERIC, "%s/setup/%s.dat", getSpmarioDVDRoot(), wp->mapNames[i]);
                if (file == NULL)
                    break;
                if (file == (FileEntry *) -1)
                {
                    wp->index++;
                    continue;
                }
                SetupFileV6 setup;
                memcpy(&setup, file->sp->data, sizeof(setup));
                fileFree(file);
                npcUpdateSetupFile(&setup);
                // The setup file terminates the enemy list with type zero.
                for (SetupEnemyV6 * enemy = setup.enemies; enemy->type != 0; enemy++)
                {
                    NPCTribe * tribe = npcGetTribe(npcEnemyTemplates[enemy->type].tribeId);
                    if (tribe->animPoseName != NULL)
                        addPoseName(tribe->animPoseName);
                }
                wp->index++;
                break;
            }
            if (i >= wp->mapCount)
            {
                wp->stage++;
                wp->index = 0;
            }
            break;
        case 3:
            i = wp->index;
            if (i < wp->poseCount)
            {
                if (animGroupBaseAsync(wp->poseNames[i], 0, NULL))
                    wp->index++;
            }
            else
            {
                wp->stage++;
                wp->index = 0;
            }
            break;
        case 4:
            break;
    }
}

void fn_8017C148(const char * mapName)
{
    fileAsyncf(FILETYPE_GENERIC, NULL, "%s/%s.bin", getMapdataDvdRoot(), mapName);
}

void seq_gameInit(SeqWork * work)
{
    (void) work;
    gp->lastButtonPressTime = gp->time;
    hudUnblockDisp();
    seqGameReadConnectedMapNames();

    bool hideCursor = false;
    if (strcmp(gp->mapName, "aa4_01") == 0)
        hideCursor = true;
    if (strcmp(gp->mapName, "ls4_12") == 0 && strcmp(gp->doorName, "prorogue4") == 0)
        hideCursor = true;
    if (!hideCursor)
        wpadCursorOn();
}

void seq_gameMain(SeqWork * work)
{
    fn_8017BD7C();
    switch (work->stage)
    {
        case 0:
        {
            fn_800678C0();
            GXColor colour = {0, 0, 0, 255};
            fadeEntry(fadeGetMapChangeOutTransition(), fadeGetFadeInLength(), colour);
            fadeSetTransitionLengths(300, 300);
            work->stage++;
            break;
        }
        case 1:
        {
            CamEntry * cam = camGetPtr(CAM_ID_3D);
            Vec3 pos = {cam->pos.x, cam->pos.y, cam->pos.z};
            Vec3 target = {cam->target.x, cam->target.y, cam->target.z};
            spsndSetPosDirListener(&pos, &target, camGetPtr(CAM_ID_3D)->targetAngle);
            break;
        }
    }
}

void seq_gameExit(SeqWork * work)
{
    (void) work;
    wpadCursorOff();
}

}
