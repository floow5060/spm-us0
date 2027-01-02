#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/fairy.h>
#include <spm/framedrv.h>
#include <spm/guide.h>
#include <spm/item_data_ids.h>
#include <spm/mario.h>
#include <spm/mario_fairy.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_pouch.h>
#include <spm/mario_sbr.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>
#include <spm/offscreendrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/windowdrv.h>
#include <wii/gx.h>
#include <evt_cmd.h>

extern "C" {

double tan(double angle);
void fn_80154100(const char * name, BOOL enable);
void fn_80068F38(const char * name, f32 x, f32 y);
void fn_80069308(const char * name);
s32 fn_80069474(const char * name);
bool fn_80069554(const char * name);
void fn_80152E84(s32 character, s32 mode, s32 * x, s32 * y, s32 * w, s32 * h, s32 arg);
void fn_80153458(s32 * left, s32 * top, s32 * widthOut, s32 * heightOut);
void fn_80153884(s32 x, s32 y, s32 width, s32 height, s32 * left, s32 * top);
EffEntry * fn_800B7874(s32 type, f32 x, f32 y, f32 z);
void fn_8012C4C8(s32 useOverride);
void fn_80129330();
void fn_801CA884(NPCEntry * npc, s32 to3d, f32 remaining, f32 duration);
BOOL fn_80058584(s32 id);
s32 fn_801517D4();
NPCPart * fn_801C2B44(MarioWork * mp, s32 mode, s32 param3);
void fn_80112AC8();
void fn_8011E940();
void fn_8015E4F8();
void fn_8015E598(MarioWork * mp);
void fn_8015F308(MarioWork * mp);
void fn_80151800();

typedef void (FlipCameraCallback)(s32 id, CamEntry * cam);

typedef struct
{
    BOOL initialized;
    BOOL to3d;
    Vec3 initialScreen;
    Vec3 previousPos;
    s32 windowId;
} FlipWork;
SIZE_ASSERT(FlipWork, 0x24)

static FlipWork flipWork;
static FlipWork * wp = &flipWork;
static const char * voiceSounds[] = {
    "SFX_P_MARIO_3D2D_VOICE1", "SFX_P_MARIO_3D2D_VOICE2", "SFX_P_MARIO_3D2D_VOICE3",
    "SFX_P_MARIO_3D2D_VOICE4"
};
static const char * offscreenName = "marioCamChgofs";
static const char * frameName = "marioCamChgfrm";

void fn_8015E4F8()
{
    MarioWork * mp = marioGetPtr();
    s32 roll = irand(10000);
    if (pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
        return;

    s32 index;
    if (roll < 2500)
        index = 0;
    else if (roll < 5000)
        index = 1;
    else if (roll < 7500)
        index = 2;
    else
        index = 3;
    spsndSFXOn_3D(voiceSounds[index], &mp->position);
}

void fn_8015E598(MarioWork * mp)
{
    const char * offscreen = offscreenName;
    const char * frame = frameName;
    s32 x, y, width, height;

    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        marioClearJumpPara(&mp->jumpFallPara);
        mp->subMotionId = 0;
        mp->xzSpeed = 0.0f;
        mp->xzSpeedFactor = 0.0f;
        mp->airTimer = 0.0f;
        mp->motTime = 0.0f;
        if (mp->caught.npc != NULL)
            marioChgPose("N_4");
        else if (mp->character == PLAYER_MARIO)
            marioChgPose("M_2A");
        else
            marioChgPose("S_1");
        mp->flags |= 0x10000000;
        fn_80130204(4);
        camGetPtr(mp->camId)->flag |= 0x800;
        memset(wp, 0, sizeof(FlipWork));
        wp->to3d = !marioCheck3d();
        mp->motTempF[2] = fn_8014FA28(mp->dispDirectionTarget);
    }

    switch (mp->subMotionId)
    {
        case 0:
        {
            if (mp->miscFlags & 0x40)
                fn_80153458(&x, &y, &width, &height);
            else
                fn_80152E84(mp->character, 2, &x, &y, &width, &height, 1);
            mp->motTempF[0] = width;
            mp->motTempF[1] = height;
            offscreenEntry(offscreen);
            offscreenSetEntryType(offscreen, 1);
            frameOffscreenEntry(frame, "OFF_rot", camCheck3d(mp->camId) ? "A_3" : "A_1",
                                x, y, width, height);
            frameBindOffscreenEntry(frame, offscreen);
            frameOffscreenSetCallback(frame, (void *) fn_80154100);
            frameNameToPtr(frame)->flags |= 0x40;
            OffscreenEntry * entry = fn_800351B0(offscreen);
            entry->copyFormat = GX_TF_RGBA8;
            entry->textureFormat = GX_TF_RGBA8;

            f32 aspect = camGetPtr(mp->camId)->aspect;
            f32 scale = gp->framebufferHeight * aspect / 608.0f;
            fn_800B7874(0, scale * (x + width / 2 - 304.0f), 240.0f - (y + height / 2), 0.0f);
            spsndSFXOn("SFX_P_MARIO_3D2D_EFFECT1");
            spsndSFXOn_3D("SFX_P_MARIO_3D2D_CURSOR1", &mp->position);
            if (mp->character == PLAYER_MARIO)
                fn_8015E4F8();
            mp->subMotionId++;
            break;
        }
        case 1:
            if (!fn_80069554(frame))
                break;
            if (!marioCheck3d())
                spsndSFXOn("SFX_P_MARIO_3D2D_CHANGE1");
            else
                spsndSFXOn("SFX_P_MARIO_3D2D_CHANGE2");
            frameNameToPtr(frame)->flags &= ~0x40;
            mp->subMotionId++;
            break;
        case 2:
            if (!fn_80069474(frame))
                break;
            frameOffscreenSetImgAnim(frame, camCheck3d(mp->camId) ? "A_6" : "A_5");
            mp->dispFlags |= MARIO_DISP_FLAG_INVISIBLE;
            if (mp->miscFlags & 0x800000)
            {
                FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_MOVE);
                if (fairy != NULL)
                    fairy->flag0 |= 2;
            }
            fn_8012C4C8(0);
            if (mp->caught.npc == NULL && mp->character == PLAYER_MARIO)
                marioChgPose("S_1");
            if (!marioCheck3d())
                spsndSFXOn("SFX_P_MARIO_3D1");
            else
                spsndSFXOn("SFX_P_MARIO_2D1");
            fn_80129330();
            mp->motTime = 5.0f;
            mp->subMotionId++;
            break;
        case 3:
            mp->motTime -= 1.0f;
            if (mp->caught.npc != NULL && mp->catchType == 1)
            {
                if (!marioCheck3d())
                    fn_801CA884(mp->caught.npc, 0, mp->motTime, 5.0f);
                else
                    fn_801CA884(mp->caught.npc, 1, mp->motTime, 5.0f);
            }
            if (mp->motTime <= 0.0f)
                mp->subMotionId++;
            break;
        case 4:
            if (fn_80058584(mp->camId))
            {
                mp->motTime = 0.0f;
                mp->subMotionId++;
            }
            break;
        case 5:
            mp->motTime -= 1.0f;
            if (mp->motTime <= 0.0f)
            {
                frameOffscreenSetImgAnim(frame, camCheck3d(mp->camId) ? "A_2" : "A_4");
                fn_80069308(frame);
                mp->subMotionId++;
                if (marioCheck3d() == 1)
                {
                    CamEntry * cam = camGetPtr(mp->camId);
                    f32 angle = angleABf(cam->unknown_0x19c.x, cam->unknown_0x19c.z,
                                         cam->unknown_0x1a8.x, cam->unknown_0x1a8.z);
                    if (fabsf(compAngle(mp->motTempF[2], angle)) < 5.0f)
                    {
                        mp->directionWorld = angle;
                        mp->directionView = angle;
                    }
                    else
                    {
                        angle = reviseAngle(180.0f + angle);
                        mp->directionWorld = angle;
                        mp->directionView = angle;
                    }
                }
                mp->dispFlags &= ~MARIO_DISP_FLAG_INVISIBLE;
                if (mp->miscFlags & 0x800000)
                {
                    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_MOVE);
                    if (fairy != NULL)
                        fairy->flag0 &= ~2;
                }
                fn_8012C4C8(1);
            }
            break;
        case 6:
            if (!fn_80069474(frame))
                break;
            frameDeleteEntry(frame);
            offscreenDelete(offscreen);
            if (!evtGetValue(NULL, GSWF(386)))
                wp->windowId = msgWindow_Entry(msgSearch("sys_jigenwaza"), NULL, 0);
            else
                wp->windowId = -1;
            mp->subMotionId++;
            break;
        case 7:
        {
            if (wp->windowId != -1)
            {
                if (windowCheckID(wp->windowId))
                    break;
                evtSetValue(NULL, GSWF(386), 1);
            }
            mp->flags &= ~0x10000000;
            if (!(mp->flags & 0x40000000) || mp->unknown_0x3e8 < 30.0f)
                marioSetInvincibility(30.0f, 1);
            if (!marioCheck3d())
                marioAdjustMoveDir();

            bool fall = true;
            if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                fall = false;
            else if ((mp->flags & 0x100) || mp->hitObjRide != NULL)
                fall = false;
            if (fn_801C2B44(mp, fn_8014630C(), fn_801517D4()) != NULL)
                fall = false;
            if (fall)
            {
                if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
                {
                    marioDropCatch();
                    if (mp->miscFlags & 0x800000)
                    {
                        marioChgMot(MOT_FALL);
                        marioSetFallPara();
                    }
                    else
                        fn_80112AC8();
                }
                else
                    marioChgMot(MOT_FLIP_AIR);
                return;
            }
            fn_80121358();
            fn_8011E940();
            mp->flags &= ~0x80;
            marioChgMot(MOT_STAY);
            return;
        }
    }

    BOOL hasFrame = frameNameToPtr(frame) != NULL;
    if (hasFrame)
    {
        CamEntry * cam = camGetPtr(mp->camId);
        Vec3 corners[4];
        Mtx34 view;
        Mtx44 proj;
        Vec3 screen, pos, target, eye;
        Vec3 up = {0.0f, 1.0f, 0.0f};

        // Use the bottom centre of the rotated bounds when gravity changes.
        if (mp->miscFlags & 0x40)
        {
            Vec3 side, top, min, max;
            pos.x = mp->unknown_0x130c[0][3];
            pos.y = mp->unknown_0x130c[1][3];
            pos.z = mp->unknown_0x130c[2][3];
            PSVECScale(&mp->gravUnitRight, &side, 0.5f * fn_80130D24());
            PSVECScale(&mp->gravUnitUp, &top, marioGetHeight());
            PSVECSubtract(&pos, &side, &corners[0]);
            PSVECAdd(&corners[0], &top, &corners[0]);
            PSVECAdd(&pos, &side, &corners[1]);
            PSVECAdd(&corners[1], &top, &corners[1]);
            PSVECAdd(&pos, &side, &corners[2]);
            PSVECSubtract(&pos, &side, &corners[3]);
            min = corners[0];
            max = corners[0];
            for (s32 i = 1; i < 4; i++)
            {
                if (corners[i].x < min.x)
                    min.x = corners[i].x;
                if (corners[i].x > max.x)
                    max.x = corners[i].x;
                if (corners[i].y < min.y)
                    min.y = corners[i].y;
                if (corners[i].y > max.y)
                    max.y = corners[i].y;
                if (corners[i].z < min.z)
                    min.z = corners[i].z;
                if (corners[i].z > max.z)
                    max.z = corners[i].z;
            }
            pos.x = 0.5f * (min.x + max.x);
            pos.z = 0.5f * (min.z + max.z);
            pos.y = min.y;
        }
        else
            pos = mp->position;

        PSMTXMultVec(cam->viewMtx, &pos, &screen);
        PSMTX44MultVec(cam->projMtx, &screen, &screen);
        screen.x = 304.0f * screen.x + 304.0f;
        screen.y = 240.0f - 240.0f * screen.y;
        if (!wp->initialized || memcmp_as4(&wp->previousPos, &pos, sizeof(Vec3)))
        {
            wp->initialScreen = screen;
            wp->previousPos = pos;
            wp->initialized = 1;
        }

        // Interpolate the frame between the original and destination camera projections.
        if (fn_800532B4(wp->to3d, &cam->unknown_0x100, &eye, &target))
        {
            Vec3 projected;
            if ((mp->miscFlags & 0x40) && cam->unknown_0x25c != NULL)
            {
                Vec3 oldEye, oldTarget, deltaEye, deltaTarget;
                oldEye = cam->unknown_0x19c;
                oldTarget = cam->unknown_0x1a8;
                ((FlipCameraCallback *) cam->unknown_0x25c)(0, cam);
                PSVECSubtract(&cam->unknown_0x19c, &oldEye, &deltaEye);
                PSVECSubtract(&cam->unknown_0x1a8, &oldTarget, &deltaTarget);
                PSVECAdd(&eye, &deltaEye, &eye);
                PSVECAdd(&target, &deltaTarget, &target);
            }
            C_MTXLookAt(view, &eye, &up, &target);
            f32 aspect = 608.0f / 480.0f;
            if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
                aspect *= 4.0f / 3.0f;
            if (wp->to3d)
                C_MTXPerspective(proj, 50.0f, aspect, 1.0f, 1000.0f);
            else
            {
                f32 distance = PSVECDistance(&eye, &target);
                f32 halfHeight = distance * (f32) tan(DEG_TO_RAD(12.5f));
                f32 right = halfHeight * aspect;
                C_MTXOrtho(proj, halfHeight, -halfHeight, -right, right, 1.0f, 1000.0f);
            }
            PSMTXMultVec(view, &pos, &projected);
            PSMTX44MultVec(proj, &projected, &projected);
            projected.x = 304.0f * projected.x + 304.0f;
            projected.y = 240.0f - 240.0f * projected.y;
            f32 t = wp->to3d ? cam->unknown_0xe8 : cam->unknown_0xec;
            screen.x = projected.x * t + wp->initialScreen.x * (1.0f - t);
            screen.y = projected.y * t + wp->initialScreen.y * (1.0f - t);
        }
        s32 left, top;
        fn_80153884((s32) screen.x, (s32) screen.y, (s32) mp->motTempF[0],
                    (s32) mp->motTempF[1], &left, &top);
        fn_80068F38(frame, left, top);
    }
}

void fn_8015F308(MarioWork * mp)
{
    const char * offscreen = offscreenName;
    const char * frame = frameName;
    if (fn_80035100(offscreen))
    {
        offscreenDelete(offscreen);
        frameDeleteEntry(frame);
        mp->dispFlags &= ~MARIO_DISP_FLAG_INVISIBLE;
    }
    fn_80151800();
}

}
