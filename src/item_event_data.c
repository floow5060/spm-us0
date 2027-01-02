/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/bgdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/eff/eff_item_exe.h>
#include <spm/eff/eff_pansy_kirakira.h>
#include <spm/evt_msg.h>
#include <spm/evt_npc.h>
#include <spm/fairy.h>
#include <spm/fontmgr.h>
#include <spm/guide.h>
#include <spm/icondrv.h>
#include <spm/item_data.h>
#include <spm/item_event_data.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/mario_sbr.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>
#include <spm/offscreendrv.h>
#include <spm/pausewin.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/temp_unk.h>
#include <spm/wpadmgr.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os/OSTime.h>

extern "C" {

typedef struct
{
    s32 value;
    s32 weight;
} ItemEventChoice;

extern ItemEventChoice lbl_803BF328[19];

double tan(double angle);
void fn_800B339C(EffEntry * eff);
void fn_800B33B4(EffEntry * eff, s32 scissorId);
void fn_80157EFC(bool enable);
void fn_80156C14(bool enable);
EffEntry * fn_800ADE18(s32 type, f32 x, f32 y, f32 z);
void fn_800ADF34(EffEntry * eff);
void fn_800ADF40(EffEntry * eff, s32 scissorId);
EffEntry * fn_800AE200(s32 type, f32 x, f32 y, f32 z);
void fn_800AE31C(EffEntry * eff);
void fn_800AE328(EffEntry * eff, s32 scissorId);
EffEntry * fn_800A84BC(s32 type);
void fn_800A859C(EffEntry * eff);
void fn_800A85AC(EffEntry * eff, s32 scissorId);
EffEntry * fn_800AA698(s32 type, f32 x, f32 y, f32 z);
s32 fn_80028658();
void fn_800C04E4(EffEntry * eff);
void fn_800C04F0(EffEntry * eff, s32 x, s32 y, s32 width, s32 height);
EffEntry * fn_800D19C4(s32 type, s32 xp, s32 multiplier, f32 x, f32 y, f32 z);
void fn_80157010(f32 timer);
EffEntry * fn_8024B61C(s32 type, f32 x, f32 y, f32 z);
void fn_8024B728(EffEntry * eff);
void fn_8024B740(EffEntry * eff);
void fn_8024B734(EffEntry * eff, s32 id);
f32 marioGetHeight();
EffEntry * fn_800A7F60(s32 type, f32 x, f32 y, f32 z, s32 arg4);
void fn_800A8090(EffEntry * eff, s32 arg1);
void fn_8006325C(const char * name);
void fn_80063284(const char * name);
void fn_80074E68(const char * name);
void fn_80074ED0(const char * name);
void fn_801C26A0(const char * npcName, const char * name);
void fn_80027C48(const char * name, bool enable);
void fn_80027DE8(const char * name, bool enable);
void fn_80028E70(const char * name, bool enable);
void fn_80027CC4(s32 type, Vec3 * pos);
EffEntry * fn_800CD754(s32 arg0, f32 x, f32 y, f32 z, s32 arg4, s32 arg5);
extern EvtScriptCode lbl_803BFB70[];
extern EvtScriptCode lbl_803BC7B0[];
extern const f32 lbl_8031FA18[4];
extern const f32 lbl_8031FA28[4];

// Known prefix of the work returned by fn_800CD754.
typedef struct
{
/* 0x00 */ u8 unknown_0x0[0x18];
/* 0x18 */ f32 angle;
} ItemEffectWork;

static ItemEventWork work;
static ItemEventWork * wp = &work;

FrameEntry * fn_80068A6C(const char * name, f32 x, f32 y, f32 width, f32 height);
void fn_801CEEE0(NPCPart ** parts, s32 count, s32 dimension, Vec3 min, Vec3 max, s32 arg5, u32 flags);
void fn_80069308(const char * name);
s32 fn_80069474(const char * name); // Only its zero or nonzero result is used here.
EffEntry * fn_800A3C5C(s32 type, f32 x, f32 y, f32 z, f32 scale);
extern EvtScriptCode lbl_803BC77C[];
s32 fn_80025160(EvtEntry * script, bool isFirstCall);
s32 fn_80025D90(EvtEntry * script, bool isFirstCall);
s32 fn_80026274(EvtEntry * script, bool isFirstCall);
s32 fn_800284E8(EvtEntry * script, bool isFirstCall);
s32 fn_8002783C(EvtEntry * script, bool isFirstCall);
s32 fn_8002565C(EvtEntry * script, bool isFirstCall);
bool fn_80026508(s32 itemId, char * msg);
s32 fn_800259D4(EvtEntry * script, bool isFirstCall);
s32 fn_80025A30(EvtEntry * script, bool isFirstCall);
s32 fn_800696D4(const char * name);
void fn_8002682C(PausewinEntry * entry);
void fn_80154448(u32 flags, s32 mode);
void fn_801556E0(s32 type, s32 mode);
void fn_80057D34(s32 id, s32 duration, s32 destCamId);
bool fn_80057DAC(s32 id);
void fn_80152E84(s32 character, s32 mode, s32 * x, s32 * y, s32 * width, s32 * height, s32 arg6);
EffEntry * fn_800A0FB8(f32 x, f32 y, f32 z, f32 scale, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void fn_800A110C(EffEntry * eff);
void fn_800A1118(EffEntry * eff, s32 id, const char * name);
void fn_800A1124(EffEntry * eff, s32 scissorId);
EffEntry * fn_800A14F4(f32 x, f32 y, f32 z, f32 scale, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void fn_800A1684(EffEntry * eff, s32 id, const char * name);
void fn_800A16F8(EffEntry * eff, s32 scissorId);
void fn_800A3358(EffEntry * eff, s32 id, const char * name);
void fn_800A3364(EffEntry * eff, s32 scissorId);

EvtScriptCode * getItemUseEvt(s32 itemId)
{
    u32 i;
    for (i = 0; i < ITEM_EVENT_DATA_COUNT; i++)
    {
        if (itemEventDataTable[i].itemId == itemId)
            break;
    }
    if (i >= ITEM_EVENT_DATA_COUNT)
        return lbl_803BFB70;
    return itemEventDataTable[i].useScript;
}

const char * getItemUseMsg(s32 itemId)
{
    u32 i;
    for (i = 0; i < ITEM_EVENT_DATA_COUNT; i++)
    {
        if (itemEventDataTable[i].itemId == itemId)
            break;
    }
    if (i >= ITEM_EVENT_DATA_COUNT)
        return NULL;
    return itemEventDataTable[i].useMsgName;
}

enum
{
    ITEM_EVENT_NPC_MAX = 80
};

// Finds the NPCs an item can affect: those near the player that are visible on screen.
s32 fn_80025160(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 flags = (u32) evtGetValue(script, args[0]);
    s32 output = args[1];
    s32 arg2 = evtGetValue(script, args[2]);
    MarioWork * mp = marioGetPtr();
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    SPM_ASSERT_(245, !wp->wp, "すでに使われています\n");

    NPCPart ** parts = (NPCPart **) __memAlloc(HEAP_MAP, ITEM_EVENT_NPC_MAX * sizeof(NPCPart *));
    memset(parts, 0, ITEM_EVENT_NPC_MAX * sizeof(NPCPart *));

    Vec3 min, max;
    if (!camCheck3d(CAM_ID_3D))
    {
        min.x = cam->target.x + cam->left;
        min.y = cam->target.y + cam->bottom;
        min.z = cam->target.z - 1000.0f;
        max.x = cam->target.x + cam->right;
        max.y = cam->target.y + cam->top;
        max.z = cam->target.z + 1000.0f;
    }
    else
    {
        Mtx34 rotation;
        Vec3 start = {-1000.0f, -125.0f, 0.0f};
        start.z = 100.0f + cam->left;
        Vec3 end = {1000.0f, 250.0f, 0.0f};
        end.z = 100.0f + cam->right;
        PSMTXRotRad(DEG_TO_RAD(camGetPtr(mp->camId)->targetAngle), rotation, 'y');
        PSMTXMultVec(rotation, &start, &min);
        PSMTXMultVec(rotation, &end, &max);
        if (min.x > max.x)
        {
            f32 tmp = max.x;
            max.x = min.x;
            min.x = tmp;
        }
        if (min.y > max.y)
        {
            f32 tmp = max.y;
            max.y = min.y;
            min.y = tmp;
        }
        if (min.z > max.z)
        {
            f32 tmp = max.z;
            max.z = min.z;
            min.z = tmp;
        }
        PSVECAdd(&min, &mp->position, &min);
        PSVECAdd(&max, &mp->position, &max);
    }
    // The query tests for modes 0 and 1 separately. US0 normalizes the camera
    // result again here, which MWCC folds away without the integer conversion.
    fn_801CEEE0(parts, 40, (s32) camCheck3d(CAM_ID_3D) ? 1 : 0, min, max, arg2,
                flags | 0xe011e);

    NPCEntry * npcs[ITEM_EVENT_NPC_MAX];
    memset(npcs, 0, sizeof(npcs));
    wp->npcCount = 0;
    for (s32 i = 0; i < ITEM_EVENT_NPC_MAX; i++)
    {
        if (parts[i] == NULL || parts[i]->owner == NULL)
            continue;
        npcGetFrameBoundingBox(parts[i]->owner, &min, &max);
        getScreenPoint(&min, &min);
        getScreenPoint(&max, &max);
        if (!(min.z > 0.0f && min.z < 1.0f && max.z > 0.0f && max.z < 1.0f))
            continue;
        f32 screenHeight = gp->framebufferHeight;
        f32 width = screenHeight * camGetPtr(CAM_ID_3D)->aspect / 2.0f;
        if ((fabsf(min.x) < width || fabsf(max.x) < width)
            && (fabsf(min.y) < screenHeight / 2.0f || fabsf(max.y) < screenHeight / 2.0f))
            npcs[wp->npcCount++] = parts[i]->owner;
    }

    wp->wp = (ItemEventNpcRef *) __memAlloc(HEAP_MAP, wp->npcCount * sizeof(ItemEventNpcRef));
    memset(wp->wp, 0, wp->npcCount * sizeof(ItemEventNpcRef));
    for (s32 i = 0; i < wp->npcCount; i++)
        wp->wp[i].npcId = npcs[i]->id;
    __memFree(HEAP_MAP, parts);
    evtSetValue(script, output, wp->npcCount);
    return EVT_RET_CONTINUE;
}

s32 evt_item_event_free_work(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    __memFree(HEAP_MAP, wp->wp);
    wp->wp = NULL;
    return EVT_RET_CONTINUE;
}

void itemEventDataExit()
{
    wp->wp = NULL;
}

typedef void (NpcBoundingBoxFunc)(NPCEntry * npc, Vec3 * min, Vec3 * max);

static inline void worldToScreen(Vec3 world, f32 * x, f32 * y, f32 * z)
{
    marioGetScreenPos(&world, x, y, z);
}

// Draws an outline box around an item's target. Index -1 is the player.
s32 fn_8002565C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    Vec3 min, max;
    char name[256];
    s32 index = evtGetValue(script, script->pCurData[0]);
    if (index == -1)
    {
        MarioWork * mp = marioGetPtr();
        sprintf(name, "frm_%03d", index);
        s32 x, y, width, height;
        f32 screenX, screenY, screenZ;
        worldToScreen(mp->position, &screenX, &screenY, &screenZ);
        mp->framebufferPos.x = (s32) screenX;
        mp->framebufferPos.y = (s32) screenY;
        mp->framebufferPos.z = (s32) screenZ;
        fn_80152E84(mp->character, 1, &x, &y, &width, &height, 1);
        wp->frame = fn_80068A6C(name, x, y, width, height);
        frameNameToPtr(name)->drawSpeed = 1.5f;
        spsndSFXOn_3D("SFX_I_LINE_DRAW1", &mp->position);
    }
    else
    {
        NPCEntry * npc = npcIdToPtr(wp->wp[index].npcId);
        sprintf(name, "frm_%03d", index);
        npcGetFrameBoundingBox(npc, &min, &max);
        NpcBoundingBoxFunc * func = (NpcBoundingBoxFunc *) npc->unknown_0x6b8;
        if (func != NULL)
            func(npc, &min, &max);
        min.x -= 10.0f;
        min.y -= 10.0f;
        min.z -= 10.0f;
        max.x += 10.0f;
        max.y += 10.0f;
        max.z += 10.0f;

        f32 left, top, minDepth, right, bottom, maxDepth;
        worldToScreen(min, &left, &bottom, &minDepth);
        worldToScreen(max, &right, &top, &maxDepth);
        s32 x = (s32) left;
        s32 y = (s32) top;
        s32 width = (s32) (right - left);
        s32 height = (s32) (bottom - top);
        wp->wp[index].frame = fn_80068A6C(name, x, y, width, height);
        frameNameToPtr(name)->drawSpeed = 1.5f;
        spsndSFXOn_3D("SFX_I_LINE_DRAW1", &npc->position);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800259D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    char name[256];
    s32 index = evtGetValue(script, script->pCurData[0]);
    sprintf(name, "frm_%03d", index);
    if (fn_800696D4(name))
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80025A30(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    char name[256];
    sprintf(name, "frm_%03d", evtGetValue(script, script->pCurData[0]));
    frameDeleteEntry(name);
    return EVT_RET_CONTINUE;
}

s32 fn_80025A80(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    NPCEntry * npc = npcIdToPtr(wp->wp[index].npcId);
    if (npc != NULL)
        evtSetValue(script, args[1], (s32) npc->name);
    else
        evtSetValue(script, args[1], 0);
    return EVT_RET_CONTINUE;
}

s32 fn_80025B04(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 flags = (u32) evtGetValue(script, args[0]);
    s32 mode = evtGetValue(script, args[1]);
    fn_80154448(flags, mode);
    return EVT_RET_CONTINUE;
}

s32 fn_80025B60(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 type = evtGetValue(script, script->pCurData[0]);
    fn_801556E0(type, 8);
    return EVT_RET_CONTINUE;
}

s32 fn_80025B94(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    u32 mask = (u32) evtGetValue(script, args[0]);
    s32 seconds = evtGetValue(script, args[1]);
    MarioStatus * status = marioGetPtr()->firstStatus;
    if (isFirstCall)
        return EVT_RET_BLOCK_WEAK;
    for (; status != NULL; status = status->next)
    {
        if ((status->flags & 1) && (status->type & mask))
        {
            status->timer = 60.0f * seconds;
            if (status->type & 0x100)
                fn_80157010(60.0f * seconds);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80025CAC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    evtGetValue(script, args[2]);
    s32 type = evtGetValue(script, args[3]);
    s32 power = evtGetValue(script, args[4]);
    u32 flags = (u32) evtGetValue(script, args[5]);
    s32 arg = evtGetValue(script, args[6]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    fn_801D0DB4(npc);
    fn_801C6E0C(camCheck3d(CAM_ID_3D) != 0, npc, type, power, flags, arg);
    return EVT_RET_CONTINUE;
}

// Draws a turning frame around a box. A width or height of -1 uses the named NPC's box.
s32 fn_80025D90(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * image = (const char *) evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    f32 width = evtGetFloat(script, args[5]);
    f32 height = evtGetFloat(script, args[6]);
    const char * npcName = (const char *) evtGetValue(script, args[7]);
    void * callback = (void *) evtGetValue(script, args[8]);
    if (isFirstCall)
    {
        MarioWork * mp = marioGetPtr();
        f32 sine, cosine;
        f32 left, top, right, bottom, depth;
        f32 half = 0.5f * width + 2.5f;
        sincosf(reviseAngle(90.0f + mp->unknown_0x170), &sine, &cosine);
        if (width != -1.0f && height != -1.0f)
        {
            Mtx34 rotation;
            Vec3 corner, down;
            marioGetGravUnitDown(&down);
            PSMTXRotRad(DEG_TO_RAD(angleABf(0.0f, 0.0f, down.x, down.y)), rotation, 'z');

            corner = (Vec3) {-half * sine, 2.5f + height, -half * cosine};
            PSMTXMultVec(rotation, &corner, &corner);
            PSVECAdd(&corner, &(Vec3) {x, y, z}, &corner);
            worldToScreen(corner, &left, &top, &depth);

            corner = (Vec3) {half * sine, -2.5f, half * cosine};
            PSMTXMultVec(rotation, &corner, &corner);
            PSVECAdd(&corner, &(Vec3) {x, y, z}, &corner);
            worldToScreen(corner, &right, &bottom, &depth);

            if (top > bottom)
            {
                f32 tmp = top;
                top = bottom;
                bottom = tmp;
            }
            if (left > right)
            {
                f32 tmp = left;
                left = right;
                right = tmp;
            }
            wp->soundPos = (Vec3) {x, y, z};
        }
        else
        {
            NPCEntry * npc = npcNameToPtr(npcName);
            Vec3 min, max;
            npcGetFrameBoundingBox(npc, &min, &max);
            NpcBoundingBoxFunc * func = (NpcBoundingBoxFunc *) npc->unknown_0x6b8;
            if (func != NULL)
                func(npc, &min, &max);
            min.x -= 10.0f;
            min.y -= 10.0f;
            min.z -= 10.0f;
            max.x += 10.0f;
            max.y += 10.0f;
            max.z += 10.0f;

            f32 x1, y2, z1, x2, y1, z2;
            worldToScreen(min, &x1, &y1, &z1);
            worldToScreen(max, &x2, &y2, &z2);
            left = x1;
            top = y2;
            right = x2;
            bottom = y1;
            if (top > bottom)
            {
                f32 tmp = top;
                top = bottom;
                bottom = tmp;
            }
            if (left > right)
            {
                f32 tmp = left;
                left = right;
                right = tmp;
            }
            wp->soundPos = npc->position;
        }

        offscreenEntry(name);
        offscreenSetEntryType(name, 1);
        frameOffscreenEntry(name, image, "Z_1", left, top, right - left, bottom - top);
        frameBindOffscreenEntry(name, name);
        frameOffscreenSetCallback(name, callback);
        spsndSFXOn_3D("SFX_I_LINE_DRAW1", &wp->soundPos);
    }
    if (!fn_80069474(name))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

// Changes a frame's image and waits for its turn animation to finish.
s32 fn_80026274(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * animName = (const char *) evtGetValue(script, args[1]);
    s32 mode = evtGetValue(script, args[2]);
    if (isFirstCall)
    {
        frameOffscreenSetImgAnim(name, animName);
        fn_80069308(name);
        if (mode == 0)
        {
            spsndSFXOn_3D("SFX_I_LINE_TURN1", &wp->soundPos);
        }
        else
        {
            script->tempS[0] = (s32) evtEntryType(lbl_803BC77C, 0, 0, 0);
            ((EvtEntry *) script->tempS[0])->lw[0] = FLOAT(wp->soundPos.x);
            ((EvtEntry *) script->tempS[0])->lw[1] = FLOAT(wp->soundPos.y);
            ((EvtEntry *) script->tempS[0])->lw[2] = FLOAT(wp->soundPos.z);
        }
        return EVT_RET_BLOCK_WEAK;
    }
    if (!fn_80069474(name))
        return EVT_RET_BLOCK_WEAK;
    if (mode != 0)
        evtDeleteID(((EvtEntry *) script->tempS[0])->id);
    return EVT_RET_CONTINUE;
}

s32 fn_800263E4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    spsndSFXOn_3D(name, &wp->soundPos);
    return EVT_RET_CONTINUE;
}

s32 fn_8002641C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    frameDeleteEntry(name);
    offscreenDelete(name);
    return EVT_RET_CONTINUE;
}

s32 fn_80026460(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    wp->unknown_0x1c = (marioGetPtr()->dispFlags & 0x80000000) != 0;
    return EVT_RET_CONTINUE;
}

s32 fn_80026494(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    if ((mp->miscFlags & 0x100) || (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM))
        evtSetValue(script, args[0], 1);
    else
        evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

// Writes the message shown when an item is used. Returns false if it has none.
bool fn_80026508(s32 itemId, char * msg)
{
    switch (itemId)
    {
        case ITEM_ID_USE_HEART_FUERU:
            sprintf(msg, msgSearch("level_up_00"), 5);
            evtMsgFmtInt(msg, 5);
            break;
        case ITEM_ID_USE_POWER_PLUS:
            sprintf(msg, msgSearch("level_up_01"), 1);
            evtMsgFmtInt(msg, 1);
            break;
        case ITEM_ID_USE_TUYOTUYO_DRINK:
        case ITEM_ID_USE_RED_CHILI_PEPPER:
        case ITEM_ID_USE_MEET:
        case ITEM_ID_COOK_KARAI_PASTA:
        case ITEM_ID_COOK_BARBECUE:
        case ITEM_ID_COOK_VOLCANO_KINOKO:
        case ITEM_ID_COOK_KARAKARA_COOK:
            sprintf(msg, msgSearch("item_use_00"));
            break;
        case ITEM_ID_USE_KACHIKACHI_KOURA:
        case ITEM_ID_USE_KAME_LEAF:
        case ITEM_ID_COOK_KAME_MAN:
        case ITEM_ID_COOK_KAME_TEA:
        case ITEM_ID_COOK_KAME_SPA:
        case ITEM_ID_COOK_KAMEKAME_RICE:
            sprintf(msg, msgSearch("item_use_01"));
            break;
        case ITEM_ID_USE_BIRIBIRI_KINOKO:
        case ITEM_ID_COOK_BIRI_CANDY:
            sprintf(msg, msgSearch("item_use_02"));
            break;
        case ITEM_ID_USE_BARIA_FRAME:
            sprintf(msg, msgSearch("item_use_03"));
            break;
        case ITEM_ID_USE_JIWAJIWA_DRINK:
        case ITEM_ID_COOK_JIWA_SYRUP:
        case ITEM_ID_COOK_MERO_CAKE:
        case ITEM_ID_COOK_SUTAMINA_JUICE:
            sprintf(msg, msgSearch("item_use_04"));
            break;
        case ITEM_ID_COOK_PANSY_SYRUP:
            sprintf(msg, msgSearch("item_use_05"));
            break;
        case ITEM_ID_COOK_HANAJIRU_SYRUP:
            sprintf(msg, msgSearch("item_use_07"));
            break;
        case ITEM_ID_COOK_LOVE_NOODLE:
        case ITEM_ID_COOK_LOVELY_CHOKO:
            sprintf(msg, msgSearch("item_use_06"));
            break;
        case ITEM_ID_NULL:
            sprintf(msg, msgSearch("item_use_08"));
            break;
        default:
            return false;
    }
    return true;
}

void fn_8002682C(PausewinEntry * entry)
{
    char msg[256];
    Mtx34 trans, scale;
    u16 lines;
    fn_80026508(entry->userWork[0], msg);
    FontGetMessageWidthLine(msg, &lines);
    lines++;
    f32 width = FontGetMessageWidth(msg);
    f32 available = entry->width - 20.0f;
    if (width > available)
    {
        PSMTXScale(scale, available / width, 1.0f, 1.0f);
        width = available;
    }
    else
    {
        PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    }

    PSMTXTrans(trans, entry->pos.x + (entry->width - width) / 2.0f,
               entry->pos.y - (entry->height - 24.0f * lines) / 2.0f, 0.0f);
    PSMTXConcat(trans, scale, trans);
    FontDrawStart_alpha((u8) entry->alpha);
    FontDrawMessageMtx(trans, msg);
}

s32 fn_80026980(EvtEntry * script, bool isFirstCall)
{
    s32 itemId = evtGetValue(script, script->pCurData[0]);
    if (isFirstCall)
    {
        char msg[256];
        if (!fn_80026508(itemId, msg))
            return EVT_RET_CONTINUE;

        u16 lines;
        FontGetMessageWidthLine(msg, &lines);
        script->tempS[0] = pausewinEntry(-200.0f, 104.0f, 400.0f, 38 * (lines + 1), true,
                                         0, 0, NULL, NULL, fn_8002682C, NULL, NULL);
        script->tempS[1] = 0;
        pausewinAppear(script->tempS[0]);
        pausewinGetEntry(script->tempS[0])->userWork[0] = itemId;
        switch (itemId)
        {
            case 0:
            case ITEM_ID_USE_HEART_FUERU:
            case ITEM_ID_USE_POWER_PLUS:
                script->tempS[2] = -1;
                break;
            default:
                script->tempS[2] = evtEntryType(lbl_803BC7B0, 0, 0, 0)->id;
                break;
        }
    }

    switch (script->tempS[1])
    {
        case 0:
            if (pausewinCheckVisible(script->tempS[0]))
                script->tempS[1]++;
            break;
        case 1:
            if (script->tempS[2] != -1 && evtCheckID(script->tempS[2]))
                break;
            if (wpadGetButtonsPressed(0) & 0x300)
            {
                pausewinDelete(script->tempS[0]);
                return EVT_RET_CONTINUE;
            }
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

static inline void clampCameraAxis(f32 & value, const f32 & min, const f32 & max, f32 left, f32 right)
{
    if (value + left < min)
        value = min - left;
    if (value + right > max)
        value = max - right;
}

s32 fn_80026B2C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mp = marioGetPtr();
    CamEntry * cam = camGetPtr(mp->camId);
    Vec3 pos, target, direction, down;
    marioGetGravUnitDown(&down);
    CamEntry * view = camGetPtr(mp->camId);
    direction.x = view->viewMtx[2][0];
    direction.y = view->viewMtx[2][1];
    direction.z = view->viewMtx[2][2];
    PSVECNormalize(&direction, &direction);

    f32 eyeHeight, height;
    f32 distance;
    if (camCheck3d(mp->camId))
    {
        target.x = mp->position.x;
        target.z = mp->position.z;
        target.y = mp->position.y;
        height = 57.0f;
        target.y -= height * down.y;
        eyeHeight = 78.0f;
        distance = 210.0f;
        f32 tilt = eyeHeight - height;
        pos.x = target.x + distance * direction.x;
        pos.y = target.y + distance * direction.y;
        pos.z = target.z + distance * direction.z;
        pos.y -= tilt * down.y;
    }
    else
    {
        height = lbl_8031FA28[mp->character];
        distance = lbl_8031FA18[mp->character];
        target.x = mp->position.x;
        target.y = mp->position.y;
        target.z = mp->position.z;
        target.x -= height * down.x;
        target.y -= height * down.y;
        target.z -= height * down.z;
        pos.x = target.x + distance * direction.x;
        pos.y = target.y + distance * direction.y;
        pos.z = target.z + distance * direction.z;
    }

    if (!(cam->flag & 0x200000))
    {
        f32 halfHeight = distance * (f32) tan(DEG_TO_RAD(cam->fovY / 2.0f));
        f32 right = halfHeight * cam->aspect;
        f32 left = -right;
        Vec3 max = mapGetWork()->entries[0].bboxCorners[1][0];
        Vec3 min = mapGetWork()->entries[0].bboxCorners[1][7];
        Vec3 roadPos, roadTarget;
        if (fn_800532B4(camCheck3d(mp->camId), &mp->position, &roadPos, &roadTarget))
        {
            f32 roadDistance = PSVECDistance(&roadPos, &roadTarget);
            f32 halfHeight = roadDistance * (f32) tan(DEG_TO_RAD(cam->fovY / 2.0f));
            f32 roadRight = halfHeight * cam->aspect;
            f32 roadLeft = -roadRight;
            min.x = roadTarget.x + roadLeft;
            min.z = roadTarget.z + roadLeft;
            max.x = roadTarget.x + roadRight;
            max.z = roadTarget.z + roadRight;
            max.y = min.y = roadTarget.y;
        }
        else
        {
            max.x -= 5.0f;
            max.z -= 5.0f;
            min.x += 5.0f;
            min.z += 5.0f;
        }

        if (fabsf(direction.x) > 0.5f)
        {
            clampCameraAxis(target.z, min.z, max.z, left, right);
            clampCameraAxis(pos.z, min.z, max.z, left, right);
        }
        else
        {
            clampCameraAxis(target.x, min.x, max.x, left, right);
            clampCameraAxis(pos.x, min.x, max.x, left, right);
        }
    }
    fn_80057C88(mp->camId, pos, target, 300, CAM_ID_2D);
    return EVT_RET_CONTINUE;
}

s32 fn_80026F30(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mp = marioGetPtr();
    CamEntry * cam = camGetPtr(mp->camId);
    Vec3 pos, target, direction, down;
    marioGetGravUnitDown(&down);
    CamEntry * view = camGetPtr(mp->camId);
    direction.x = view->viewMtx[2][0];
    direction.y = view->viewMtx[2][1];
    direction.z = view->viewMtx[2][2];
    PSVECNormalize(&direction, &direction);

    f32 eyeHeight, height;
    f32 distance;
    if (camCheck3d(mp->camId))
    {
        target.x = mp->position.x;
        target.z = mp->position.z;
        target.y = mp->position.y;
        height = 94.91f;
        eyeHeight = 123.08f;
        target.y -= height * down.y;
        distance = cam->targetDistance;
        f32 tilt = eyeHeight - height - distance * direction.y;
        pos.x = target.x + distance * direction.x;
        pos.y = target.y + distance * direction.y;
        pos.z = target.z + distance * direction.z;
        pos.y -= tilt * down.y;
    }
    else
    {
        height = 101.26f;
        distance = cam->targetDistance;
        target.x = mp->position.x;
        target.y = mp->position.y;
        target.z = mp->position.z;
        target.x -= height * down.x;
        target.y -= height * down.y;
        target.z -= height * down.z;
        pos.x = target.x + distance * direction.x;
        pos.y = target.y + distance * direction.y;
        pos.z = target.z + distance * direction.z;
    }

    if (!(cam->flag & 0x200000))
    {
        f32 halfHeight = distance * (f32) tan(DEG_TO_RAD(cam->fovY / 2.0f));
        f32 right = halfHeight * cam->aspect;
        f32 left = -right;
        Vec3 max = mapGetWork()->entries[0].bboxCorners[1][0];
        Vec3 min = mapGetWork()->entries[0].bboxCorners[1][7];
        Vec3 roadPos, roadTarget;
        if (fn_800532B4(camCheck3d(mp->camId), &mp->position, &roadPos, &roadTarget))
        {
            f32 roadDistance = PSVECDistance(&roadPos, &roadTarget);
            f32 halfHeight = roadDistance * (f32) tan(DEG_TO_RAD(cam->fovY / 2.0f));
            f32 roadRight = halfHeight * cam->aspect;
            f32 roadLeft = -roadRight;
            min.x = roadTarget.x + roadLeft;
            min.z = roadTarget.z + roadLeft;
            max.x = roadTarget.x + roadRight;
            max.z = roadTarget.z + roadRight;
            max.y = min.y = roadTarget.y;
        }
        else
        {
            max.x -= 5.0f;
            max.z -= 5.0f;
            min.x += 5.0f;
            min.z += 5.0f;
        }

        if (fabsf(direction.x) > 0.5f)
        {
            clampCameraAxis(target.z, min.z, max.z, left, right);
            clampCameraAxis(pos.z, min.z, max.z, left, right);
        }
        else
        {
            clampCameraAxis(target.x, min.x, max.x, left, right);
            clampCameraAxis(pos.x, min.x, max.x, left, right);
        }
    }
    fn_80057C88(mp->camId, pos, target, 300, CAM_ID_2D);
    return EVT_RET_CONTINUE;
}

s32 fn_80027320(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    MarioWork * mp = marioGetPtr();
    camGetPtr(mp->camId);
    if (isFirstCall)
        fn_80057D34(mp->camId, 300, CAM_ID_2D);
    if (fn_80057DAC(mp->camId))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 fn_80027394(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    animPoseSetMaterialFlagOn(marioGetPtr()->animPoseIds[0], 0x40000000);
    return EVT_RET_CONTINUE;
}

s32 fn_800273C4(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    animPoseSetMaterialFlagOff(marioGetPtr()->animPoseIds[0], 0x40000000);
    return EVT_RET_CONTINUE;
}

s32 fn_800273F4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    s32 variant = evtGetValue(script, args[1]);
    s32 arg2 = evtGetValue(script, args[2]);
    s32 arg3 = evtGetValue(script, args[3]);
    if (index >= 0)
    {
        NPCEntry * npc = npcIdToPtr(wp->wp[index].npcId);
        FrameEntry * frame = wp->wp[index].frame;
        if (index >= 32)
            return EVT_RET_CONTINUE;
        if (npc == NULL)
            return EVT_RET_CONTINUE;

        EffEntry * eff = fn_800A0FB8(0.0f, 0.0f, 0.0f, 1.0f, variant, arg2, arg3, 0);
        fn_800A1118(eff, -1, npc->name);
        fn_800A1124(eff, index);
        dispSetScissor(index, (u32) frame->lineScissorScreenPos.x, (u32) frame->lineScissorScreenPos.y,
                       (u32) frame->lineScissorDestSize.x, (u32) frame->lineScissorDestSize.y);
    }
    else
    {
        MarioWork * mp = marioGetPtr();
        Vec3 pos = mp->position;
        s32 x, y, width, height;
        f32 screenX, screenY, screenZ;
        marioGetScreenPos(&pos, &screenX, &screenY, &screenZ);
        mp->framebufferPos.x = (s32) screenX;
        mp->framebufferPos.y = (s32) screenY;
        mp->framebufferPos.z = (s32) screenZ;
        fn_80152E84(mp->character, 1, &x, &y, &width, &height, 1);
        EffEntry * eff = fn_800A0FB8(0.0f, 0.0f, 0.0f, 1.0f, variant, arg2, arg3, 0);
        fn_800A110C(eff);
        fn_800A1124(eff, 0);
        dispSetScissor(0, (u32) x, (u32) y, (u32) width, (u32) height);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800275F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    s32 variant = evtGetValue(script, args[1]);
    s32 arg2 = evtGetValue(script, args[2]);
    s32 arg3 = evtGetValue(script, args[3]);
    NPCEntry * npc = npcIdToPtr(wp->wp[index].npcId);
    FrameEntry * frame = wp->wp[index].frame;
    if (index >= 32)
        return EVT_RET_CONTINUE;
    if (npc == NULL)
        return EVT_RET_CONTINUE;

    EffEntry * eff = fn_800A14F4(0.0f, 0.0f, 0.0f, 1.0f, variant, arg2, arg3, 0);
    fn_800A1684(eff, -1, npc->name);
    fn_800A16F8(eff, index);
    dispSetScissor(index, (u32) frame->lineScissorScreenPos.x, (u32) frame->lineScissorScreenPos.y,
                   (u32) frame->lineScissorDestSize.x, (u32) frame->lineScissorDestSize.y);
    return EVT_RET_CONTINUE;
}

s32 fn_8002770C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    s32 variant = evtGetValue(script, args[1]);
    s32 scale = evtGetValue(script, args[2]);
    s32 arg3 = evtGetValue(script, args[3]);
    s32 arg4 = evtGetValue(script, args[4]);
    NPCEntry * npc = npcIdToPtr(wp->wp[index].npcId);
    FrameEntry * frame = wp->wp[index].frame;
    if (npc == NULL)
        return EVT_RET_CONTINUE;

    EffEntry * eff = effItemThunderEntry(0.0f, 0.0f, 0.0f, (f32) scale, variant, arg3, arg4, 0);
    fn_800A3358(eff, -1, npc->name);
    fn_800A3364(eff, 0);
    dispSetScissor(0, (u32) frame->lineScissorScreenPos.x, (u32) frame->lineScissorScreenPos.y,
                   (u32) frame->lineScissorDestSize.x, (u32) frame->lineScissorDestSize.y);
    return EVT_RET_CONTINUE;
}

// Spawns a sparkle at a random point on an NPC, or in front of the player.
s32 fn_8002783C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    s32 mode = evtGetValue(script, args[2]);
    f32 x, y, z;
    if (mode == 0)
    {
        NPCEntry * npc = npcIdToPtr(wp->wp[index].npcId);
        if (npc == NULL)
            return EVT_RET_CONTINUE;
        Vec3 min, max;
        npcGetFrameBoundingBox(npc, &min, &max);
        x = min.x + frand(max.x - min.x);
        y = min.y + frand(max.y - min.y);
        z = min.z + frand(max.z - min.z);
        fn_800A3C5C(type, x, y, z, 1.0f);
        Vec3 pos = {x, y, z};
        spsndSFXOn_3D("SFX_I_KIRAKIRA1", &pos);
    }
    else
    {
        MarioWork * mp = marioGetPtr();
        CamEntry * cam = camGetPtr(mp->camId);
        if (cam->viewMtx[2][2] != 0.0f)
        {
            x = mp->position.x + (-200.0f + frand(400.0f));
            y = mp->position.y + frand(400.0f);
            z = mp->position.z + (-50.0f + frand(55.0f));
        }
        else
        {
            x = mp->position.x + (-50.0f + frand(100.0f));
            y = mp->position.y + frand(400.0f);
            z = mp->position.z + (-200.0f + frand(400.0f));
        }
        fn_800A3C5C(type, x, y, z, 1.0f);
        Vec3 pos = {x, y, z};
        spsndSFXOn_3D("SFX_I_KIRAKIRA1", &pos);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80027A84(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    Vec3 pos, offset;
    PSVECScale(&mp->gravUnitUp, &offset, 20.0f + marioGetHeight());
    PSVECAdd(&mp->position, &offset, &pos);
    evtSetFloat(script, args[0], pos.x);
    evtSetFloat(script, args[1], pos.y);
    evtSetFloat(script, args[2], pos.z);
    return EVT_RET_CONTINUE;
}

s32 fn_80027B24(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    s32 arg4 = evtGetValue(script, args[4]);
    EffEntry * eff = fn_800A7F60(0, x, y, z, arg4);
    effSetName(eff, name);
    return EVT_RET_CONTINUE;
}

s32 fn_80027BE4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 arg1 = evtGetValue(script, args[1]);
    fn_800A8090(effNameToPtr(name), arg1);
    return EVT_RET_CONTINUE;
}

void fn_80027C48(const char * name, bool enable)
{
    if (enable)
    {
        func_8004f5c8(name);
        func_8008f2a4(name);
        fn_8002D78C(name);
        func_801c37e4(name);
        fn_8006325C(name);
    }
    else
    {
        func_8004f5f0(name);
        func_8008f324(name);
        fn_8002D7F8(name);
        func_801c3848(name);
        fn_80063284(name);
    }
}

void fn_80027CC4(s32 type, Vec3 * pos)
{
    MarioWork * mp = marioGetPtr();
    Vec3 offset, view;
    f32 sine, cosine;
    // US0 also compares type with zero here. Its effect on the calculation is unresolved.
    (void) type;
    const f32 distance = 1.0f;
    sincosf(fn_8014FB94(mp->dispDirectionTarget), &sine, &cosine);
    PSVECScale(&mp->gravUnitRight, &offset, sine * distance);
    PSVECAdd(&mp->position, &offset, pos);
    PSVECScale(&mp->gravUnitForward, &offset, cosine * distance);
    PSVECAdd(pos, &offset, pos);
    if (camCheck3d(mp->camId))
    {
        CamEntry * cam = camGetPtr(mp->camId);
        view = *(Vec3 *) cam->viewMtx[2];
        if (wp->unknown_0x1c)
        {
            PSVECScale(&view, &view, -1.0f);
            PSVECAdd(pos, &view, pos);
        }
        else
        {
            PSVECAdd(pos, &view, pos);
        }
    }
}

void fn_80027DE8(const char * name, bool enable)
{
    if (enable)
    {
        func_8004f5c8(name);
        func_8008f2a4(name);
        fn_8002D78C(name);
        fn_80074E68(name);
        fn_8006325C(name);
    }
    else
    {
        func_8004f5f0(name);
        func_8008f324(name);
        fn_8002D7F8(name);
        fn_80074ED0(name);
        fn_80063284(name);
    }
}

s32 fn_80027E64(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    Vec3 pos;
    fn_80027CC4(type, &pos);
    f32 width = type == 0 ? 18.0f : 80.0f;
    f32 height = type == 0 ? 18.0f : 60.0f;
    evtSetFloat(script, args[1], pos.x);
    evtSetFloat(script, args[2], pos.y);
    evtSetFloat(script, args[3], pos.z);
    evtSetFloat(script, args[4], width);
    evtSetFloat(script, args[5], height);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80027F50

s32 fn_800282A0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    EffEntry * eff = effItemExeEntry(3);
    fn_800B339C(eff);
    effSetName(eff, name);
    return EVT_RET_CONTINUE;
}

s32 fn_800282FC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    if (evtGetValue(script, script->pCurData[0]))
        fn_80157EFC(true);
    else
        fn_80157EFC(false);
    return EVT_RET_CONTINUE;
}

s32 fn_80028344(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    FrameEntry * frame = wp->frame;
    EffEntry * eff = fn_800ADE18(0, 0.0f, 0.0f, 0.0f);
    fn_800ADF34(eff);
    fn_800ADF40(eff, 0);
    dispSetScissor(0, (u32) frame->lineScissorScreenPos.x, (u32) frame->lineScissorScreenPos.y,
                   (u32) frame->lineScissorDestSize.x, (u32) frame->lineScissorDestSize.y);
    return EVT_RET_CONTINUE;
}

s32 fn_800283BC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    FrameEntry * frame = wp->frame;
    EffEntry * eff = fn_800AE200(0, 0.0f, 0.0f, 0.0f);
    fn_800AE31C(eff);
    fn_800AE328(eff, 0);
    dispSetScissor(0, (u32) frame->lineScissorScreenPos.x, (u32) frame->lineScissorScreenPos.y,
                   (u32) frame->lineScissorDestSize.x, (u32) frame->lineScissorDestSize.y);
    return EVT_RET_CONTINUE;
}

s32 fn_80028434(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    FrameEntry * frame = wp->frame;
    EffEntry * eff = fn_800A84BC(2);
    fn_800A859C(eff);
    fn_800A85AC(eff, 0);
    dispSetScissor(0, (u32) frame->lineScissorScreenPos.x, (u32) frame->lineScissorScreenPos.y,
                   (u32) frame->lineScissorDestSize.x, (u32) frame->lineScissorDestSize.y);
    return EVT_RET_CONTINUE;
}

s32 fn_800284A0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    if (evtGetValue(script, script->pCurData[0]))
        fn_80156C14(true);
    else
        fn_80156C14(false);
    return EVT_RET_CONTINUE;
}

// Known fields of the work returned by fn_8015DF28.
typedef struct
{
/* 0x00 */ u8 unknown_0x0[0x8];
/* 0x08 */ s32 animPoseId;
/* 0x0C */ u8 unknown_0xc[0x14 - 0xc];
/* 0x14 */ Vec3 position;
} ItemBooWork;
OFFSET_ASSERT(ItemBooWork, position, 0x14)

ItemBooWork * fn_8015DF28();

// Plays the Boo's appearance animation and waits for it to finish.
s32 fn_800284E8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    // This event requires the active effect returned by fn_8015DF28.
    ItemBooWork * boo = fn_8015DF28();
    if (isFirstCall)
        animPoseSetAnim(boo->animPoseId, "O_1_b", true);
    if (animPoseGetLoopTimes(boo->animPoseId) >= 1.0f)
    {
        spsndSFXOn_3D("SFX_I_OBAKE_APPEAR1", &boo->position);
        spsndSFXOn_3D("SFX_I_OBAKE_APPEAR2", &boo->position);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80028584(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    fn_800AA698(0, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 fn_80028608(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    EffEntry * eff = effItemExeEntry(0);
    fn_800B33B4(eff, 0);
    FrameEntry * frame = wp->frame;
    dispSetScissor(0, (u32) frame->lineScissorScreenPos.x, (u32) frame->lineScissorScreenPos.y,
                   (u32) frame->lineScissorDestSize.x, (u32) frame->lineScissorDestSize.y);
    return EVT_RET_CONTINUE;
}

s32 fn_80028658()
{
    s32 total = 0;
    for (s32 i = 0; i < 19; i++)
        total += lbl_803BF328[i].weight;
    s32 roll = rand() % total;
    s32 start = 0;
    for (s32 i = 0; i < 19; i++)
    {
        if (roll < start + lbl_803BF328[i].weight)
            return lbl_803BF328[i].value;
        start += lbl_803BF328[i].weight;
    }
    return lbl_803BF328[0].value;
}

typedef struct
{
    s32 state;
    f32 offset;
    s32 count;
    s32 selected;
    OSTime start;
    s32 * items;
    s32 totalWeight;
} ItemRouletteWork;
SIZE_ASSERT(ItemRouletteWork, 0x20)

void fn_8002870C(s32 cameraId, void * param);
s32 fn_80028AA4(EvtEntry * script, bool isFirstCall);

void fn_8002870C(s32 cameraId, void * param)
{
    ItemRouletteWork * work = (ItemRouletteWork *) param;
    CamEntry * cam = camGetPtr(cameraId);
    MarioWork * mp = marioGetPtr();
    f32 height = marioGetHeight();
    Vec3 pos;
    pos.x = mp->position.x;
    pos.y = mp->position.y;
    pos.z = mp->position.z;
    switch (mp->gravityType)
    {
        case MARIO_GRAVITY_DOWN:
            pos.y += height;
            pos.y += 12.0f;
            break;
        case MARIO_GRAVITY_UP:
            pos.y = pos.y - height - 12.0f;
            break;
        case MARIO_GRAVITY_LEFT:
            pos.x += height;
            pos.x += 12.0f;
            break;
        case MARIO_GRAVITY_RIGHT:
            pos.x = pos.x - height - 12.0f;
            break;
    }
    u32 left, top, width, scissorHeight;
    f32 x, y, z;
    GXProject(pos.x, pos.y, pos.z, cam->viewMtx, cam->projection, cam->viewport, &x, &y, &z);
    GXGetScissor(&left, &top, &width, &scissorHeight);
    switch (mp->gravityType)
    {
        case MARIO_GRAVITY_DOWN:
            GXSetScissor((u32) (x - 20.0f), (u32) (y - 40.0f), 40, 40);
            break;
        case MARIO_GRAVITY_UP:
            GXSetScissor((u32) (x - 20.0f), (u32) y, 40, 40);
            break;
        case MARIO_GRAVITY_LEFT:
            GXSetScissor((u32) x, (u32) (y - 20.0f), 40, 40);
            break;
        case MARIO_GRAVITY_RIGHT:
            GXSetScissor((u32) (x - 40.0f), (u32) (y - 20.0f), 40, 40);
            break;
    }

    f32 baseY, step, limit;
    baseY = pos.y;
    limit = 72.0f + baseY;
    for (s32 i = 0; i < work->count; i++)
    {
        Mtx34 mtx, rotation;
        GXColor color = {255, 255, 255, 255};
        step = -24.0f;
        f32 iconY = work->offset + (baseY + step * i);
        while (iconY > limit)
            iconY -= 24.0f * work->count;
        PSMTXTrans(mtx, pos.x, iconY, pos.z);
        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(mp->camId)->targetAngle), rotation, 'y');
        PSMTXConcat(mtx, rotation, mtx);
        iconDispGxCol(mtx, 0x60, (u16) itemDataTable[work->items[i]].iconId, color);
    }
    GXSetScissor(left, top, width, scissorHeight);
}

// The US0 loop that sums the weights is unrolled by the current compiler.
s32 fn_80028AA4(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    ItemRouletteWork * work;
    if (isFirstCall)
    {
        work = (ItemRouletteWork *) __memAlloc(HEAP_MAP, sizeof(ItemRouletteWork));
        memset(work, 0, sizeof(ItemRouletteWork));
        work->state = 0;
        work->offset = 0.0f;
        work->start = script->lifetime;
        work->totalWeight = 0;
        for (s32 i = 0; i < 19; i++)
            work->totalWeight += lbl_803BF328[i].weight;
        work->items = (s32 *) __memAlloc(HEAP_MAP, work->totalWeight * sizeof(s32));
        s32 n = 0;
        for (s32 i = 0; i < 19; i++)
        {
            for (s32 j = 0; j < lbl_803BF328[i].weight; j++)
                work->items[n++] = lbl_803BF328[i].value;
        }
        for (s32 i = 0; i < 100; i++)
        {
            s32 a = rand() % work->totalWeight;
            s32 b = rand() % work->totalWeight;
            s32 temp = work->items[a];
            work->items[a] = work->items[b];
            work->items[b] = temp;
        }
        work->count = 20;
        work->selected = rand() % work->count;
        script->tempS[0] = (s32) work;
        spsndSFX_flagOn((u32) spsndSFXOn("SFX_I_WHAT1"), 0x800);
    }

    work = (ItemRouletteWork *) script->tempS[0];
    switch (work->state)
    {
        case 0:
        {
            u32 elapsed = OSTicksToMilliseconds((u32) (script->lifetime - work->start));
            if (elapsed > 5000.0f * gp->gameSpeed)
                elapsed = (u32) (5000.0f * gp->gameSpeed);
            work->offset = intplGetValue(4, 0.0f,
                3.0f * (24.0f * work->count) + 24.0f * work->selected,
                (s32) elapsed, (s32) (5000.0f * gp->gameSpeed));
            if (elapsed >= 5000.0f * gp->gameSpeed)
                work->state++;
            break;
        }
        case 1:
            evtSetValue(script, args[0], work->items[work->selected]);
            EvtScriptCode * use = getItemUseEvt(work->items[work->selected]);
            evtSetValue(script, args[1], (s32) use);
            __memFree(HEAP_MAP, work->items);
            __memFree(HEAP_MAP, work);
            return EVT_RET_CONTINUE;
    }
    dispEntry(CAM_ID_7, 4, 0.0f, fn_8002870C, work);
    return EVT_RET_BLOCK_WEAK;
}

void fn_80028E70(const char * name, bool enable)
{
    if (enable)
    {
        NPCEntry * npc = npcIdToPtr(wp->wp[0].npcId);
        func_8004f5c8(name);
        func_8008f2a4(name);
        fn_8002D78C(name);
        func_801c37e4(name);
        if (npc != NULL)
            fn_801C26A0(npc->name, name);
        fn_80074E68(name);
        fn_8006325C(name);
    }
    else
    {
        func_8004f5f0(name);
        func_8008f324(name);
        fn_8002D7F8(name);
        func_801c3848(name);
        fn_80074ED0(name);
        fn_80063284(name);
    }
}

s32 fn_80028F30(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 arg0 = evtGetValue(script, args[0]);
    s32 arg1 = evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    Vec3 pos, down;
    marioGetGravUnitDown(&down);
    PSVECScale(&down, &pos, -(7.0f + marioGetHeight()));
    PSVECAdd(&pos, &mp->position, &pos);
    wp->effect = fn_800CD754(arg0, pos.x, pos.y, pos.z, arg1, 60);
    ((ItemEffectWork *) wp->effect->userWork)->angle = angleABf(0.0f, 0.0f, down.x, down.y);
    return EVT_RET_CONTINUE;
}

s32 fn_80029010(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 variant = evtGetValue(script, script->pCurData[0]);
    wp->effect = effPansyKirakiraEntry(variant);
    fn_800C04E4(wp->effect);
    FrameEntry * frame = wp->frame;
    fn_800C04F0(wp->effect, frame->lineScissorScreenPos.x, frame->lineScissorScreenPos.y,
                frame->lineScissorDestSize.x, frame->lineScissorDestSize.y);
    return EVT_RET_CONTINUE;
}

s32 evt_item_event_get_item_hp_gain(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 itemId = evtGetValue(script, args[0]);
    // The event zero-extends the halfword despite the signed table declaration.
    evtSetValue(script, args[1], (u16) itemDataTable[itemId].hpGain);
    return EVT_RET_CONTINUE;
}

s32 fn_800290D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 itemId = evtGetValue(script, args[0]);
    s32 bonus = evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    ItemData * item = &itemDataTable[itemId];
    if (item->xpGain != 0 || bonus != 0)
    {
        Vec3 pos = mp->position;
        s32 multiplier = 1;
        pos.y += 5.0f + marioGetHeight();
        // Speed Flower and Slow Flower both triple XP.
        if (mp->statusFlags & 0xc00)
            multiplier = 3;
        if (item->xpGain + bonus > 0)
            pouchAddXp(multiplier * (item->xpGain + bonus));
        fn_800D19C4(1, item->xpGain + bonus, multiplier, pos.x, pos.y, pos.z);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800291DC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    if (strstr(gp->mapName, name) != NULL)
        evtSetValue(script, args[1], 1);
    else
        evtSetValue(script, args[1], 0);
    return EVT_RET_CONTINUE;
}

s32 fn_80029258(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 variant = evtGetValue(script, script->pCurData[0]);
    fn_800B339C(effItemExeEntry(variant));
    return EVT_RET_CONTINUE;
}

s32 fn_8002928C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_8024B728(fn_8024B61C(0, 0.0f, 0.0f, 0.0f));
    if (!(guideGetWork()->flag0 & GUIDE_FLAG0_DISABLE))
        fn_8024B740(fn_8024B61C(0, 0.0f, 0.0f, 0.0f));
    if (fairyIdToPtr(0) != NULL)
        fn_8024B734(fn_8024B61C(0, 0.0f, 0.0f, 0.0f), 0);
    return EVT_RET_CONTINUE;
}

s32 evt_item_event_get_return_pipe_info(EvtEntry * script, bool isFirstCall);

s32 evt_item_event_get_return_pipe_info(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    pouchResetFlip();
    if (strncmp(gp->mapName, "ls", 2) == 0)
    {
        evtSetValue(script, args[0], (s32) "mac_12");
        evtSetValue(script, args[1], (s32) "dokan_6");
    }
    else
    {
        evtSetValue(script, args[0], (s32) "mac_02");
        evtSetValue(script, args[1], (s32) "dokan_3");
    }
    return EVT_RET_CONTINUE;
}

}
