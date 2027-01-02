/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/eff/eff_spm_dimension.h>
#include <spm/evt_door.h>
#include <spm/fairy.h>
#include <spm/guide.h>
#include <spm/icondrv.h>
#include <spm/itemdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario_fairy.h>
#include <spm/mobjdrv.h>
#include <spm/mot_fairy_enemy.h>
#include <spm/search.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <wii/gx.h>

extern "C" {

BOOL fn_80246F08();

static SearchWork work;
static SearchWork * wp = &work;

// fn_80086DDC passes eight words and reads back the updated TEV stage.
typedef struct
{
    u32 unknown_0x00[4];
    s32 stage;
    u32 unknown_0x14[3];
} SearchDrawParams;
SIZE_ASSERT(SearchDrawParams, 0x20)

typedef struct
{
    const char * mapName;
    bool (*condition)();
    s16 type;
    u8 unknown_0x0a[2];
    const char * message;
    const char * names[3];
} SearchTarget;
SIZE_ASSERT(SearchTarget, 0x1c)

extern const SearchTarget lbl_80349990[378];

typedef struct
{
    void * object;
    s32 type;
    Vec3 min;
    Vec3 max;
    f32 unknown_0x20;
} SearchBounds;
SIZE_ASSERT(SearchBounds, 0x24)

void fn_80241208();
void fn_802412D8();
void fn_80241358();
void fn_8024136C();
void fn_80241380();
void fn_80241394(SearchDrawParams * draw, void * param);
void fn_8024115C();
s32 fn_80244C14(void * lhs, void * rhs);
BOOL fn_80247160();
bool fn_8024718C();
void fn_802471A4(SearchDrawParams * draw, void * param);
void fn_8024736C(s32 cameraId, void * param);

bool fn_802401E8();
bool fn_8024025C();
bool fn_8024028C();
bool fn_80240304();
bool fn_80240354();
bool fn_802403D8();
bool fn_80240570();
bool fn_8024062C();
bool fn_80240FA4();
bool fn_802403A4();
bool fn_8024053C();
bool fn_80240504();
bool fn_802406B4();
bool fn_80240414();
bool fn_8024046C();
bool fn_802404C4();
bool fn_802405AC();
bool fn_802405EC();
bool fn_80240674();
bool fn_802406EC();
bool fn_8024072C();
bool fn_8024076C();
bool fn_802407AC();
bool fn_8024105C();
bool fn_8024109C();
bool fn_802410DC();
bool fn_8024111C();
bool fn_802407EC();
bool fn_80240850();
bool fn_802408D8();
bool fn_8024093C();
bool fn_802409C4();
bool fn_80240A28();
bool fn_80240AB0();
bool fn_80240B14();
bool fn_80240B9C();
bool fn_80240C00();
bool fn_80240C88();
bool fn_80240CEC();
bool fn_80240D74();
bool fn_80240DD8();
bool fn_80240E60();
bool fn_80240EC4();
bool fn_80240F4C();
bool fn_80241004();

bool fn_802401E8()
{
    return marioGetPtr()->pane == 0;
}

// NOT_DECOMPILED fn_80240214

bool fn_8024025C()
{
    return marioGetPtr()->pane == 1;
}

bool fn_8024028C()
{
    return marioGetPtr()->pane == 2;
}

// NOT_DECOMPILED fn_802402BC

bool fn_80240304()
{
    return marioGetPtr()->pane == 0 || marioGetPtr()->pane == 1;
}

bool fn_80240354()
{
    return marioGetPtr()->pane == 1 || marioGetPtr()->pane == 2;
}

bool fn_802403A4()
{
    return evtGetValue(NULL, GSWF(510)) == 0;
}

bool fn_802403D8()
{
    return !fn_802403A4();
}

bool fn_80240414()
{
    if (evtGetValue(NULL, GSW(0)) < 48)
        return false;
    return evtGetValue(NULL, LSW(1)) == 1;
}

bool fn_8024046C()
{
    if (evtGetValue(NULL, GSW(0)) < 48)
        return false;
    return evtGetValue(NULL, LSW(1)) == 2;
}

bool fn_802404C4()
{
    return evtGetValue(NULL, GSW(0)) >= 74;
}

bool fn_80240504()
{
    return evtGetValue(NULL, GSWF(809)) != 0;
}

bool fn_8024053C()
{
    return evtGetValue(NULL, GSWF(830)) == 0;
}

bool fn_80240570()
{
    return !fn_8024053C();
}

bool fn_802405AC()
{
    return evtGetValue(NULL, GSW(0)) >= 136;
}

bool fn_802405EC()
{
    return evtGetValue(NULL, GSW(0)) < 206;
}

bool fn_8024062C()
{
    return !fn_802405EC();
}

bool fn_80240674()
{
    return evtGetValue(NULL, GSW(0)) < 212;
}

bool fn_802406B4()
{
    return evtGetValue(NULL, GSWF(1102)) != 0;
}

bool fn_802406EC()
{
    return evtGetValue(NULL, GSW(0)) >= 309;
}

bool fn_8024072C()
{
    return evtGetValue(NULL, GSW(0)) >= 317;
}

bool fn_8024076C()
{
    return evtGetValue(NULL, GSW(0)) >= 324;
}

bool fn_802407AC()
{
    return evtGetValue(NULL, GSW(0)) < 64;
}

bool fn_802407EC()
{
    if (evtGetValue(NULL, GSW(0)) < 8)
        return false;
    return evtGetValue(NULL, GSW(0)) < 11;
}

bool fn_80240850()
{
    if (evtGetValue(NULL, GSW(0)) < 8)
        return false;
    return !fn_802407EC();
}

bool fn_802408D8()
{
    if (evtGetValue(NULL, GSW(0)) < 65)
        return false;
    return evtGetValue(NULL, GSW(0)) < 66;
}

bool fn_8024093C()
{
    if (evtGetValue(NULL, GSW(0)) < 65)
        return false;
    return !fn_802408D8();
}

bool fn_802409C4()
{
    if (evtGetValue(NULL, GSW(0)) < 100)
        return false;
    return evtGetValue(NULL, GSW(0)) < 101;
}

bool fn_80240A28()
{
    if (evtGetValue(NULL, GSW(0)) < 100)
        return false;
    return !fn_802409C4();
}

bool fn_80240AB0()
{
    if (evtGetValue(NULL, GSW(0)) < 128)
        return false;
    return evtGetValue(NULL, GSW(0)) < 129;
}

bool fn_80240B14()
{
    if (evtGetValue(NULL, GSW(0)) < 128)
        return false;
    return !fn_80240AB0();
}

bool fn_80240B9C()
{
    if (evtGetValue(NULL, GSW(0)) < 177)
        return false;
    return evtGetValue(NULL, GSW(0)) < 179;
}

bool fn_80240C00()
{
    if (evtGetValue(NULL, GSW(0)) < 177)
        return false;
    return !fn_80240B9C();
}

bool fn_80240C88()
{
    if (evtGetValue(NULL, GSW(0)) < 224)
        return false;
    return evtGetValue(NULL, GSW(0)) < 225;
}

bool fn_80240CEC()
{
    if (evtGetValue(NULL, GSW(0)) < 224)
        return false;
    return !fn_80240C88();
}

bool fn_80240D74()
{
    if (evtGetValue(NULL, GSW(0)) < 303)
        return false;
    return evtGetValue(NULL, GSW(0)) < 304;
}

bool fn_80240DD8()
{
    if (evtGetValue(NULL, GSW(0)) < 303)
        return false;
    return !fn_80240D74();
}

bool fn_80240E60()
{
    if (evtGetValue(NULL, GSW(0)) < 356)
        return false;
    return evtGetValue(NULL, GSW(0)) < 359;
}

bool fn_80240EC4()
{
    if (evtGetValue(NULL, GSW(0)) < 356)
        return false;
    return !fn_80240E60();
}

bool fn_80240F4C()
{
    if (fn_8024028C() && evtGetValue(NULL, GSW(0)) < 355)
        return true;
    return false;
}

bool fn_80240FA4()
{
    return !fn_80240F4C();
}

bool fn_80241004()
{
    return marioGetPtr()->pane == 1 && !evtGetValue(NULL, GSWF(508));
}

bool fn_8024105C()
{
    return evtGetValue(NULL, GSW(0)) >= 153;
}

bool fn_8024109C()
{
    return evtGetValue(NULL, GSW(0)) < 152;
}

bool fn_802410DC()
{
    return evtGetValue(NULL, GSW(0)) < 154;
}

bool fn_8024111C()
{
    return evtGetValue(NULL, GSW(0)) >= 157;
}

void fn_8024115C()
{
    const SearchTarget * target = lbl_80349990;
    for (u32 i = 0; i < sizeof(lbl_80349990) / sizeof(SearchTarget); i++, target++)
    {
        if (strcmp(target->mapName, gp->mapName) == 0 && target->type == 1)
        {
            for (s32 j = 1; j < 3; j++)
            {
                if (target->names[j] != NULL)
                    hitGrpFlagOn(false, target->names[j], 4);
            }
        }
    }
}

void fn_80241208()
{
    memset(wp, 0, sizeof(*wp));
    wp->screenTexture = smartAlloc(GXGetTexBufferSize(608, 480, GX_TF_RGBA8, false, 0), SMART_TYPE_0);
    wp->smallTexture = smartAlloc(GXGetTexBufferSize(32, 32, GX_TF_IA8, false, 0), SMART_TYPE_0);
    wp->particles = (SearchParticle *) __memAlloc(HEAP_MAIN, 16 * sizeof(SearchParticle));
    wp->capacity = 32;
    wp->records = (SearchRecord *) __memAlloc(HEAP_MAIN, wp->capacity * sizeof(SearchRecord));
    wp->selectedObject = NULL;
    wp->selectedType = -1;
}

void fn_802412D8()
{
    wp->flags = 0;
    wp->state = 0;
    wp->unknown_0x008 = 0;
    wp->rumbleTimer = 0;
    wp->selectedObject = NULL;
    wp->selectedType = -1;
    memset(wp->particles, 0, 16 * sizeof(SearchParticle));
    memset(wp->records, 0, wp->capacity * sizeof(SearchRecord));
}

void fn_80241358()
{
    wp->flags &= ~4;
}

void fn_8024136C()
{
    wp->flags |= 4;
}

void fn_80241380()
{
    wp->flags |= 8;
}

void fn_80241394(SearchDrawParams * draw, void * param)
{
    (void) param;
    GXTevStageID stage = (GXTevStageID) draw->stage;
    if (wp->unknown_0x030)
    {
        f32 intensity = intplGetValue(11, 0.0f, 1.0f, (s32) (gp->frameCounter % 60), 30);
        GXSetTevOrder(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevColorIn(stage, GX_CC_KONST, GX_CC_C1, GX_CC_A1, GX_CC_ZERO);
        GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevSwapMode(stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevKColorSel(stage, GX_TEV_KCSEL_K3);
        GXColor colour;
        colour = (GXColor) {255, 255, 255, 255};
        GXSetTevKColor(GX_KCOLOR3, colour);
        colour = (GXColor) {255, 0, 0, 255};
        colour.a = (u8) (255.0f * intensity);
        GXSetTevColor(GX_TEVREG1, colour);
        draw->stage = stage + 1;
    }
}

// NOT_DECOMPILED fn_8024155C

// NOT_DECOMPILED fn_80241814

// NOT_DECOMPILED fn_80241FF0

// NOT_DECOMPILED fn_8024344C

// NOT_DECOMPILED fn_802435F0

// NOT_DECOMPILED fn_80243754

// NOT_DECOMPILED searchGetNpcMsg

// NOT_DECOMPILED fn_80243D8C

// NOT_DECOMPILED fn_80244184

// NOT_DECOMPILED fn_80244484

void fn_80244568(s32 type, void * object);
void fn_802448D8(s32 type, void * object);

static inline void highlightPose(s32 poseId, bool on)
{
    if (on)
        animPoseSetFlagF4On(poseId, 0x100000);
    else
        animPoseSetFlagF4Off(poseId, 0x100000);
}

static inline void highlightNpc(NPCEntry * npc, bool on)
{
    if (npc->m_Anim.m_nPoseId != -1)
        highlightPose(npc->m_Anim.m_nPoseId, on);
    for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
    {
        if (part->m_Anim.m_nPoseId != -1)
            highlightPose(part->m_Anim.m_nPoseId, on);
    }
}

static inline void highlightItem(ItemEntry * item, bool on)
{
    if (on)
        item->flags |= 0x8000000;
    else
        item->flags &= ~0x8000000;
}

// Each map call reads the current name from the descriptor.
static inline void highlightGroup(const char * const & name, bool on)
{
    if (name != NULL)
    {
        if (on)
        {
            mapGrpFlagOff(false, name, 0x80);
            mapGrpFlag4On(false, name, 0x100000);
        }
        else
        {
            mapGrpFlagOn(false, name, 0x80);
            mapGrpFlag4Off(false, name, 0x100000);
        }
    }
}

static inline void highlightTargetGroup(SearchTarget * target, bool on)
{
    if (on)
    {
        wp->savedGroupFlags = mapGetMapObj(target->names[0])->flag0 & 0x80;
        mapGrpFlagOff(false, target->names[0], 0x80);
        mapGrpFlag4On(false, target->names[0], 0x100000);
    }
    else
    {
        mapGrpFlagOn(false, target->names[0], wp->savedGroupFlags);
        mapGrpFlag4Off(false, target->names[0], 0x100000);
    }
}

static inline void highlightTarget(SearchTarget * target, bool on)
{
    switch (target->type)
    {
        case 0:
            highlightTargetGroup(target, on);
            break;
        case 1:
        case 2:
            if (target->names[0] != NULL)
                highlightTargetGroup(target, on);
            break;
        case 3:
            highlightItem(itemNameToPtr(target->names[0]), on);
            break;
        case 4:
        {
            NPCEntry * npc = npcNameToPtr_NoAssert(target->names[0]);
            if (npc != NULL)
                highlightNpc(npc, on);
            break;
        }
        case 5:
            highlightPose(mobjNameToPtrNoAssert(target->names[0])->animPoseId, on);
            break;
        case 6:
            if (iconNameToPtr(target->names[0]) != NULL)
            {
                if (on)
                    iconFlagOn(target->names[0], 0x100000);
                else
                    iconFlagOff(target->names[0], 0x100000);
            }
            break;
    }
}

// The search list includes spm_dimension effects (fn_80244C58).
static inline void highlightDimension(EffEntry * effect, bool on)
{
    if (effect != NULL)
        ((SpmDimensionWork *) effect->userWork)->pulsing = on;
}

static inline void setHighlight(s32 type, void * object, bool on)
{
    if (object == NULL)
        return;
    if (on)
        wp->savedGroupFlags = 0;
    switch (type)
    {
        case -1:
            break;
        case 0:
        {
            MarioWork * mp = (MarioWork *) object;
            for (s32 i = 0; i < 5; i++)
            {
                if (mp->animPoseIds[i] != -1)
                    highlightPose(mp->animPoseIds[i], on);
            }
            break;
        }
        case 1:
        case 2:
            highlightPose(((FairyEntry *) object)->animPoseId, on);
            break;
        case 3:
            highlightNpc((NPCEntry *) object, on);
            break;
        case 4:
            highlightPose(((MobjEntry *) object)->animPoseId, on);
            break;
        case 5:
            highlightItem((ItemEntry *) object, on);
            break;
        case 6:
        {
            MapDoorDesc * door = (MapDoorDesc *) object;
            highlightGroup(door->name_l, on);
            highlightGroup(door->name_r, on);
            break;
        }
        case 7:
        {
            SearchRecord * record = (SearchRecord *) object;
            if (record->self->groupName != NULL)
            {
                if (on)
                {
                    mapGrpFlagOff(false, record->self->groupName, 0x80);
                    mapGrpFlag4On(false, record->self->groupName, 0x100000);
                }
                else
                {
                    mapGrpFlagOn(false, record->self->groupName, 0x80);
                    mapGrpFlag4Off(false, record->self->groupName, 0x100000);
                }
            }
            else if (record->self->bounds != NULL)
                highlightPose(record->self->poseId, on);
            break;
        }
        case 8:
            highlightTarget((SearchTarget *) object, on);
            break;
        case 9:
            highlightPose(((GuideWork *) object)->animPoseId, on);
            break;
        case 10:
        {
            BombWork * bomb = (BombWork *) fn_80130404(0);
            if (bomb != NULL)
                highlightPose(bomb->poseId, on);
            break;
        }
        case 11:
            highlightGroup(((DoorDesc *) object)->name, on);
            break;
        case 12:
            highlightDimension((EffEntry *) object, on);
            break;
    }
}

void fn_80244568(s32 type, void * object)
{
    setHighlight(type, object, true);
}

void fn_802448D8(s32 type, void * object)
{
    setHighlight(type, object, false);
}

s32 fn_80244C14(void * lhs, void * rhs)
{
    SearchBounds * a = (SearchBounds *) lhs;
    SearchBounds * b = (SearchBounds *) rhs;
    f32 z1 = (a->min.z + a->max.z) / 2.0f;
    f32 z2 = (b->min.z + b->max.z) / 2.0f;
    if (z1 > z2)
        return 1;
    if (z1 < z2)
        return -1;
    return 0;
}

// NOT_DECOMPILED fn_80244C58

static inline bool cursorOnScreen()
{
    WpadWork * pad = wpadGetWork();
    u16 height = gp->framebufferHeight;
    f32 halfWidth = height * camGetPtr(CAM_ID_2D)->aspect / 2.0f;
    f32 halfHeight = height / 2.0f;
    if (fabsf(wp->cursorX) < halfWidth && fabsf(wp->cursorY) < halfHeight &&
        pad->statuses[0][0].dpdStatus > 1)
        return true;
    return false;
}

BOOL fn_80246F08()
{
    if (wp->selectedType == -1 || wp->selectedObject == NULL)
        return false;
    if (!cursorOnScreen())
        return false;

    f32 centerX = (wp->selectedMin.x + wp->selectedMax.x) / 2.0f;
    f32 centerY = (wp->selectedMin.y + wp->selectedMax.y) / 2.0f;
    if (distABf(wp->cursorX, wp->cursorY, centerX, centerY) < 256.0f / 3.0f)
        return true;
    if (wp->cursorX < wp->selectedMin.x || wp->cursorX > wp->selectedMax.x)
        return false;
    if (wp->cursorY < wp->selectedMin.y || wp->cursorY > wp->selectedMax.y)
        return false;
    return true;
}

// NOT_DECOMPILED fn_80247098

BOOL fn_80247160()
{
    if (wp->state < 1 || wp->state > 3)
        return false;
    return wp->flags & 1;
}

bool fn_8024718C()
{
    return wp->state != 0;
}

void fn_802471A4(SearchDrawParams * draw, void * param)
{
    (void) param;
    GXTevStageID stage = (GXTevStageID) draw->stage;
    f32 intensity = intplGetValue(11, 0.0f, 1.0f, (s32) (gp->frameCounter % 60), 30);
    if (fn_80247160())
    {
        GXSetTevOrder(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C1, GX_CC_KONST);
        GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevSwapMode(stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevKColorSel(stage, GX_TEV_KCSEL_K3);
        GXColor colour = {255, 0, 0, 255};
        colour.r = (u8) (255.0f * intensity);
        GXSetTevKColor(GX_KCOLOR3, colour);
        colour.r = colour.g = colour.b = (u8) (255.0f - 48.0f * intensity);
        GXSetTevColor(GX_TEVREG1, colour);
        draw->stage = stage + 1;
    }
}

void fn_8024736C(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    GXSetTexCopySrc(0, 0, 608, 480);
    GXSetTexCopyDst(608, 480, GX_TF_RGBA8, false);
    GXCopyTex(wp->screenTexture->data, false);
    GXPixModeSync();
    wp->flags |= 1;
}

// NOT_DECOMPILED fn_802473D8

// NOT_DECOMPILED fn_80247E98

}
