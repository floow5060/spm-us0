#include <common.h>
#include <spm/framedrv.h>
#include <spm/icondrv.h>
#include <spm/offscreendrv.h>
#include <spm/npcdrv.h>
#include <spm/animdrv.h>
#include <spm/system.h>
#include <spm/dispdrv.h>
#include <spm/item_data_ids.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_sbr.h>
#include <spm/mario_fairy.h>
#include <spm/mot_fairy_enemy.h>
#include <spm/mario_motion.h>
#include <spm/fairy.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/camdrv.h>
#include <spm/hitdrv.h>
#include <msl/math.h>

extern "C" {

void fn_80068F38(const char * name, f32 x, f32 y);
bool fn_80069554(const char * name);
f32 fn_801C2834(NPCEntry * npc);
BOOL fn_80164690(s32 param_1, s32 param_2);
void fn_80164700(const char * name, Vec3 * out, f32 distance);
void fn_801648CC(const char * name, Vec3 * position);
void fn_80165930(MarioWork * mp);
void fn_80165A44(FairyEntry * fairy);
s32 fn_80165D30();

static inline f32 getFleepWidth()
{
    f32 width = 120.0f;
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
        width *= 0.75f;
    return width;
}

static const char * frameName = "mfEnemyFrm";
static const char * offscreenName = "mfEnemyOfs";
static const char * buttonName = "mapRevBtn";
static const char * stickName = "mapRevStick";

HitObj * fn_801404DC(Vec3 * pos, s32 mode, BOOL background, f32 width, f32 depth, f32 step);
BOOL fn_801614A0(s32 param_1, s32 param_2);
void fn_8016156C(BombWork * work);
BOOL fn_80162B24(BombWork * work, BOOL clearFlag);
void fn_80162EC4(s32 cameraId, void * param);
s32 fn_80163224(void * param, s32 cameraId);
void fn_80163430(BombWork * work);
void fn_80163478(BombWork * work);
void fn_80163488(BombWork * work);
BombWork * fn_80163498(Vec3 * pos, f32 * distance, f32 width, f32 height);
void * fn_80163634(Vec3 * pos, f32 * distance, f32 radius);
BombWork * fn_80163770();
void fn_801637BC(BombWork * work, Vec3 * direction, f32 speed);
void fn_80163928(void * data);
BOOL fn_80163964();
void fn_80164590(MarioWork * mp);

static inline void startBombFall(BombWork * work)
{
    f32 speed = -0.05f;
    f32 accel = -0.3f;
    f32 terminal = -10.0f;
    if (work->flags & 0x800)
    {
        speed *= 0.47f;
        accel *= 0.47f;
        terminal *= 0.47f;
    }
    fn_80144378(&work->jump, speed, accel, 0.0f, 0.0f, terminal);
}

static inline bool canHitBomb(BombWork * work)
{
    if (work->flags & 0x10)
        return false;
    if (marioCheck3d() != work->is3d)
        return false;
    if (work->flags & 0x20)
        return false;
    return !(work->flags & 0x40);
}

static inline void mirrorBomb(Mtx34 model, Mtx34 transform)
{
    PSMTXScale(transform, 1.0f, 1.0f, -1.0f);
    PSMTXConcat(transform, model, model);
}

static inline void restoreBombFlags(MarioWork * mp)
{
    if (!(mp->motTempU[5] & 0x100))
        mp->flags &= ~0x100;
    if (mp->motTempU[5] & 0x10000)
        mp->flags |= 0x10000;
    if (mp->motTempU[5] & 0x20000)
        mp->flags |= 0x20000;
    mp->motTempU[5] = 0;
}

s32 fn_80165D94();
void fn_80165DD8();
f32 fn_80165E0C();
f32 fn_80165EA8();
BOOL fn_80165F0C();

BOOL fn_801614A0(s32 param_1, s32 param_2)
{
    (void) param_1;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_SWIM && mp->motionId != MOT_SPACE_SWIM)
        return false;
    if (mp->caught.npc != NULL)
        return false;
    if (fn_8013045C(0) > 0)
    {
        if (((BombWork *) fn_80130404(0))->state == 42)
            fn_801302E8(0, 11);
        else
            return false;
    }
    mp->unknown_0xe7c = param_2;
    marioChgMot(MOT_BOMB);
    return true;
}

void fn_8016156C(BombWork * work)
{
    MarioWork * mp = marioGetPtr();
    f32 decay = 0.6f;
    MarioJumpFallPara * jump = &work->jump;
    Vec3 pos, delta;
    if (work->flags & 1)
    {
        fn_80143A04(jump);
        PSVECScale(&mp->gravUnitUp, &delta, jump->speedY);
        PSVECAdd(&work->position, &delta, &work->position);
        if (jump->jumpFallPhase >= jump->maxJumpFallPhase)
        {
            work->flags &= ~1;
            work->flags |= 2;
            fn_801443F0(jump);
            fn_80144378(jump, jump->nextSpeedY, jump->nextJumpAccel, jump->nextParam_3,
                        jump->nextParam_4, (mp->flags & MARIO_FLAG_BG_MODE) ? -4.0f : -10.0f);
        }
    }
    else if (work->flags & 2)
    {
        fn_801437E8(jump);
        pos = work->position;
        f32 width = work->width;
        f32 height = work->height;
        f32 speed = jump->speedY;
        HitObj * hit = fn_801404DC(&pos, work->is3d, false, width, height, speed);
        work->hit = hit;
        if (hit != NULL)
        {
            work->position = pos;
            if (!(hitGetAttr(hit) & 0x2000) && !(hit->flags & 2))
                spsndSFXOn_3D("SFX_F_BOMB_SET1", &work->position);
            work->speed *= decay;
            fn_801443F0(jump);
            work->bounceSpeed *= decay;
            work->lastBounce = work->position;
            if (fabsf(work->bounceSpeed) < 1.66666667f)
            {
                work->speed = 0.0f;
                work->flags &= ~2;
            }
            else
            {
                fn_80144318(jump, work->bounceSpeed, jump->nextJumpAccel, jump->nextParam_3,
                            jump->nextParam_4);
                work->flags |= 1;
                work->flags &= ~2;
            }
        }
        else
        {
            PSVECScale(&mp->gravUnitUp, &delta, jump->speedY);
            PSVECAdd(&work->position, &delta, &work->position);
        }
    }
}

// NOT_DECOMPILED fn_8016179C
// NOT_DECOMPILED fn_8016192C
BOOL fn_80162B24(BombWork * work, BOOL clearFlag)
{
    marioGetPtr();
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_BAKUDAN);
    if (clearFlag)
        fairy->flag0 &= ~2;
    fairyEnterRunMode(fairy, 2);
    if (work->flags & 0x10)
        marioDropCatch();

    if (work->state >= 20 && work->state < 90)
    {
        if (work->state == 20 || work->state == 21)
        {
            spsndSFXOff(work->sfxId);
            work->sfxId = -1;
        }
        return true;
    }
    work->flags |= 0x80;
    return false;
}
// NOT_DECOMPILED fn_80162BD8

void fn_80162EC4(s32 cameraId, void * param)
{
    (void) cameraId;
    BombWork * work = (BombWork *) param;
    MarioWork * mp = marioGetPtr();
    if (fn_8013045C(0) > 0 || fn_8013045C(1) == 0)
    {
        Mtx34 model, transform, translation, rotation;
        Vec3 pos, delta;
        model[0][0] = mp->gravUnitRight.x;
        model[1][0] = mp->gravUnitRight.y;
        model[2][0] = mp->gravUnitRight.z;
        model[0][1] = mp->gravUnitUp.x;
        model[1][1] = mp->gravUnitUp.y;
        model[2][1] = mp->gravUnitUp.z;
        model[0][2] = mp->gravUnitForward.x;
        model[1][2] = mp->gravUnitForward.y;
        model[2][2] = mp->gravUnitForward.z;
        model[0][3] = 0.0f;
        model[1][3] = 0.0f;
        model[2][3] = 0.0f;
        f32 scale = (work->flags & 0x800) ? 0.8f * work->scale : 2.0f * work->scale;
        PSMTXScale(transform, scale, scale, scale);
        PSMTXConcat(model, transform, model);

        BOOL flipped = work->dispAngle >= 90.0f && work->dispAngle <= 270.0f;
        PSMTXScale(transform, 1.0f, 1.0f, flipped ? -1.0f : 1.0f);
        PSMTXConcat(transform, model, model);
        if (marioCheck3d() == 1 &&
            (mp->gravityType == MARIO_GRAVITY_LEFT || mp->gravityType == MARIO_GRAVITY_RIGHT))
            mirrorBomb(model, transform);

        f32 angle = fn_8014F9F4(work->dispAngle - mp->unknown_0x170);
        if (marioCheck3d() == 1)
        {
            if (mp->gravityType == MARIO_GRAVITY_UP)
                PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'y');
            else if (mp->gravityType == MARIO_GRAVITY_LEFT)
            {
                Vec3 axis = {-1.0f, 0.0f, 0.0f};
                PSMTXRotAxisRad(rotation, &axis, DEG_TO_RAD(angle));
            }
            else
                PSMTXRotAxisRad(rotation, &mp->gravUnitUp, DEG_TO_RAD(angle));
        }
        else
            PSMTXRotAxisRad(rotation, &mp->gravUnitUp, DEG_TO_RAD(angle));
        PSMTXConcat(rotation, model, model);

        f32 offset = -2.2f;
        if (work->flags & 0x800)
            offset = 0.4f * offset;
        PSVECScale(&mp->gravUnitUp, &delta, offset);
        PSVECAdd(&work->position, &delta, &pos);
        PSMTXTrans(translation, pos.x, pos.y, pos.z);
        PSMTXConcat(translation, model, model);

        if ((work->flags & 0x100) && !marioCheck3d())
            GXSetZScaleOffset(0.1f, 0.0f);
        if (!(work->flags & 0x200))
            animPoseMain(work->poseId);
        animPoseDrawMtx(work->poseId, model, 1, 0.0f, 1.0f);
        animPoseDrawMtx(work->poseId, model, 2, 0.0f, 1.0f);
        animPoseDrawMtx(work->poseId, model, 3, 0.0f, 1.0f);
        if ((work->flags & 0x100) && !marioCheck3d())
            GXSetZScaleOffset(1.0f, 0.0f);
    }
}

// Queues the bomb for display. Returns false while it is hidden.
s32 fn_80163224(void * param, s32 cameraId)
{
    BombWork * work = (BombWork *) param;
    if (work->flags & 0x400)
        return false;

    Vec3 pos;
    pos.x = work->position.x;
    pos.y = work->position.y;
    pos.z = work->position.z;
    PSMTX44MultVec(camGetPtr(cameraId)->projMtx, &pos, &pos);
    f32 depth = 5000.0f * pos.z + 5000.0f;
    if (depth < 0.0f)
        depth = 0.0f;
    else if (depth > 10000.0f)
        depth = 10000.0f;
    depth *= -1.0f;
    dispEntry(cameraId, 7, depth, fn_80162EC4, work);
    return true;
}

void fn_801632F0(BombWork * work)
{
    MarioWork * mp = marioGetPtr();
    work->is3d = (s16) marioCheck3d();
    work->speed = 0.0f;
    work->angle = fn_8014FB94(mp->dispDirectionTarget);
    work->flags &= ~0x10;
    startBombFall(work);
    work->flags |= 0x1002;
    work->flags &= ~4;
}

// NOT_DECOMPILED fn_80163394

void fn_80163430(BombWork * work)
{
    if (work->state != 91)
        return;
    if (work->flags & 0x80)
    {
        fn_801302E8(0, 11);
        return;
    }
    work->flags &= ~0x200;
    work->scale = 1.25f;
    work->timer = 90.0f;
    work->state = 92;
}

void fn_80163478(BombWork * work)
{
    work->flags &= ~0x400;
}

void fn_80163488(BombWork * work)
{
    work->flags |= 0x400;
}

BombWork * fn_80163498(Vec3 * pos, f32 * distance, f32 width, f32 height)
{
    marioGetPtr();
    BombWork * work = (BombWork *) fn_80130404(0);
    if (work == NULL)
        return NULL;
    if (!canHitBomb(work))
        return NULL;

    Vec3 point, bomb;
    marioGravityDotProduct(pos, &point);
    marioGravityDotProduct(&work->position, &bomb);
    f32 d;
    if (work->is3d == 0)
        d = fabsf(point.x - bomb.x);
    else
        d = distABf(point.x, point.z, bomb.x, bomb.z);
    if (d > 0.5f * (width + work->width))
        return NULL;
    if (point.y > bomb.y)
    {
        if (point.y - bomb.y > work->height)
            return NULL;
    }
    else if (bomb.y - point.y > height)
        return NULL;
    *distance = PSVECDistance(pos, &work->position);
    return work;
}

void * fn_80163634(Vec3 * pos, f32 * distance, f32 radius)
{
    marioGetPtr();
    BombWork * work = (BombWork *) fn_80130404(0);
    if (work == NULL)
        return NULL;
    if (!canHitBomb(work))
        return NULL;

    Vec3 point, bomb;
    marioGravityDotProduct(pos, &point);
    marioGravityDotProduct(&work->position, &bomb);
    bomb.y += 0.5f * work->height;
    f32 d;
    if (work->is3d == 0)
        d = distABf(point.x, point.y, bomb.x, bomb.y);
    else
        d = PSVECDistance(&point, &bomb);
    if (radius < d)
        return NULL;
    *distance = d;
    return work;
}

BombWork * fn_80163770()
{
    marioGetPtr();
    BombWork * work = (BombWork *) fn_80130404(0);
    if (work == NULL)
        return NULL;
    if (work->flags & 0x2000)
        return work;
    return NULL;
}

void fn_801637BC(BombWork * work, Vec3 * direction, f32 speed)
{
    if (work->state >= 20)
        return;
    if (work->flags & 0x10)
        return;
    if (work->flags & 0x40)
        return;
    if (!work->velocity && !speed)
        return;
    if (speed)
    {
        if (!work->velocity)
        {
            work->flags |= 0x4000;
            work->flags &= ~3;
        }
        if (PSVecMag(direction))
            PSVECNormalize(direction, &work->direction);
        else
            work->direction = (Vec3) {0.0f, 0.0f, 0.0f};
        work->velocity = speed / 60.0f;
    }
    else
    {
        work->velocity = 0.0f;
        if (work->hit == NULL && !(work->flags & 4))
        {
            startBombFall(work);
            work->flags |= 2;
        }
        work->flags &= ~0x4000;
    }
}

void fn_80163928(void * data)
{
    BombWork * work = (BombWork *) data;
    if (work->state < 10)
        return;
    if (work->state >= 20)
        return;
    if (work->flags & 0x4010)
        return;
    if (work->flags & 0x1000)
        return;
    if (work->flags & 0x80)
        return;
    work->flags |= 0x8000;
}

BOOL fn_80163964()
{
    marioGetPtr();
    BombWork * work = (BombWork *) fn_80130404(0);
    if (work == NULL)
        return false;
    if (work->state >= 30 && work->state < 40)
        return true;
    return false;
}

// NOT_DECOMPILED fn_801639BC
// NOT_DECOMPILED fn_80163B80
// NOT_DECOMPILED fn_80163EC4

void fn_80164590(MarioWork * mp)
{
    if (fn_8013045C(0) == 0)
    {
        FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_BAKUDAN);
        fairy->unknown_0x80 = (Vec3) {1.0f, 1.0f, 1.0f};
        fairy->unknown_0xa4 = (Vec3) {0.0f, 0.0f, 0.0f};
        fairy->flag0 &= ~2;
        fairyEnterRunMode(fairy, 2);
    }
    restoreBombFlags(mp);
}

BOOL fn_80164690(s32 param_1, s32 param_2)
{
    (void) param_1;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_SWIM && mp->motionId != MOT_SPACE_SWIM)
        return false;
    mp->unknown_0xe7c = param_2;
    marioChgMot(MOT_FLEEP);
    return true;
}

void fn_80164700(const char * name, Vec3 * out, f32 distance)
{
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    FrameEntry * frame = frameNameToPtr(name);
    f32 x = 0.5f * getFleepWidth() + frame->screenPos.x;
    f32 y = frame->screenPos.y - 60.0f;
    switch (marioGetGravity())
    {
        case MARIO_GRAVITY_UP:
            y -= distance;
            break;
        case MARIO_GRAVITY_LEFT:
            x += distance;
            break;
        case MARIO_GRAVITY_RIGHT:
            x -= distance;
            break;
        default:
            y += distance;
            break;
    }

    Vec3 dir, delta;
    sincosf(reviseAngle(90.0f + camGetPtr(CAM_ID_3D)->targetAngle), &dir.x, &dir.z);
    dir.y = 0.0f;
    PSVECScale(&dir, &delta, (x / gp->framebufferWidth) * fabsf(cam->right - cam->left));
    PSVECAdd(&cam->pos, &delta, out);
    out->y += (y / gp->framebufferHeight) * fabsf(cam->top - cam->bottom);
}

void fn_801648CC(const char * name, Vec3 * position)
{
    FrameEntry * frame = frameNameToPtr(name);
    f32 x, y, z;
    f32 left, top;
    Vec3 pos = *position;
    marioGetScreenPos(&pos, &x, &y, &z);
    switch (marioGetGravity())
    {
        case MARIO_GRAVITY_UP:
            y = 23.5f + y;
            left = x - 0.5f * getFleepWidth();
            top = y - 60.0f;
            break;
        case MARIO_GRAVITY_LEFT:
            x = 23.5f + x;
            left = x - 60.0f;
            top = y - 0.5f * getFleepWidth();
            break;
        case MARIO_GRAVITY_RIGHT:
            x -= 23.5f;
            left = x - 60.0f;
            top = y - 0.5f * getFleepWidth();
            break;
        default:
            y -= 23.5f;
            left = x - 0.5f * getFleepWidth();
            top = y - 60.0f;
            break;
    }

    if (left + getFleepWidth() > 608.0f)
        frame->destSize.x = 608.0f - left;
    else
        frame->destSize.x = getFleepWidth();
    f32 height = 120.0f;
    if (top + height > 480.0f)
        frame->destSize.y = 480.0f - top;
    else
        frame->destSize.y = height;
    if (fn_80069554(name))
    {
        frame->size.x = frame->destSize.x;
        frame->size.y = frame->destSize.y;
    }
    fn_80068F38(name, left, top);
}

// NOT_DECOMPILED fn_80164B6C

void fn_80165930(MarioWork * mp)
{
    const char * offscreen = offscreenName;
    const char * frame = frameName;
    const char * button = buttonName;
    const char * stick = stickName;
    mp->trigFlags &= ~0x900000;
    if (iconNameToPtr(button) != NULL)
        iconDelete(button);
    if (iconNameToPtr(stick) != NULL)
        iconDelete(stick);
    BOOL hasFrame = frameNameToPtr(frame) != NULL;
    if (hasFrame)
    {
        FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_KUUKAN);
        frameDeleteEntry(frame);
        offscreenDelete(offscreen);
        fairy->flag0 &= ~0x10;
        fairyEnterRunMode(fairy, 2);
        fairy->unknown_0x8 = CAM_ID_3D;
    }
    mp->flags &= ~0x300;
    if ((mp->trigFlags & 0x200000) && mp->motionId != MOT_FAIRY_CHANGE)
    {
        mp->trigFlags &= ~0x200000;
        marioChgMotSub(MOT_FAIRY_CHANGE, 0);
        // No other change of the motion after this one, see marioChgMotSub
        mp->flags |= 0x10000000;
    }
}

void fn_80165A44(FairyEntry * fairy)
{
    MarioWork * mp = marioGetPtr();
    NPCEntry * npc = npcGetEntries();
    s32 max = npcGetMaxEntries();
    f32 width = fn_80165E0C();
    f32 height = fn_80165EA8();
    f32 halfWidth = 0.5f * width;
    f32 halfHeight = 0.5f * height;
    f32 maxWidth = 2.0f * width;
    f32 maxHeight = 2.0f * height;
    for (s32 i = 0; i < max; i++, npc++)
    {
        s32 best;
        NPCPart * chosen;
        NPCPart * part;
        BOOL npc3d = npc->flippedTo3d;
        if (npc->flag8 & 0x80000)
            npc3d = marioCheck3d() != 0;
        if (npc->flag8 & 0x400000)
            continue;
        best = -1;
        chosen = NULL;
        if (!(npc->flag8 & 1))
            continue;
        if (marioGetPaneForPos(&npc->position) != mp->pane &&
            camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
            continue;
        if (fn_801C2824(npc) > maxWidth)
            continue;
        if (fn_801C2834(npc) > maxHeight)
            continue;
        if (npc->flagC & 0x40000)
            continue;
        if (npc->fleep.stunTime > 0.0f)
            continue;

        for (part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (part->minimum_damage <= best)
                continue;
            if (part->flag2c & 1)
                continue;
            if (part->flag2c & 0x10)
                continue;
            if (part->flag2c & 2)
                continue;
            if (npc->flagC & 0x10000)
            {
                if (!(part->flag2c & 8))
                {
                    if (npc3d != 0)
                        continue;
                }
                else
                    npc3d = 0;
            }
            else if (!(npc->flag8 & 0x80000) && npc3d != 0)
                continue;

            Vec3 point;
            fn_801B3F84(part, &point);
            if (point.x < fairy->position.x - halfWidth)
                continue;
            if (point.x > fairy->position.x + halfWidth)
                continue;
            if (point.y < fairy->position.y - halfHeight)
                continue;
            if (point.y > fairy->position.y + halfHeight)
                continue;
            chosen = part;
            best = part->minimum_damage;
        }
        if (chosen != NULL)
            npcFleeped(npc);
    }
}

s32 fn_80165D30()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_FLEEP)
        return 1;
    if (mp->subMotionId >= 0 && mp->subMotionId < 10)
        return 0;
    if (mp->subMotionId >= 30)
        return 0;
    return 1;
}

s32 fn_80165D94()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_FLEEP)
        return false;
    return mp->subMotionId == 20;
}

void fn_80165DD8()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_FLEEP)
        mp->motTempS[1] = 1;
}

f32 fn_80165E0C()
{
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 width = 120.0f;
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
        width *= 0.75f;
    return (width / gp->framebufferWidth) * fabsf(cam->right - cam->left);
}

f32 fn_80165EA8()
{
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    return (120.0f / gp->framebufferHeight) * fabsf(cam->top - cam->bottom);
}

BOOL fn_80165F0C()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_FLEEP)
        return false;
    if (mp->subMotionId >= 30 && mp->subMotionId < 40)
        return true;
    return false;
}

}
