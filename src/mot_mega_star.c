/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/evt_cam.h>
#include <spm/evtmgr.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/mario_motion.h>
#include <spm/mobjdrv.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {

void fn_801172C4(s32 cameraId, void * param);

void fn_80118110();

void fn_801172C4(s32 cameraId, void * param)
{
    MarioWork * mp = (MarioWork *) param;
    s32 poseId = mp->motTempS[0];
    f32 cameraAngle = camGetPtr(cameraId)->targetAngle;
    f32 angle = mp->motTempF[2] - cameraAngle;
    u8 alpha = (u8) mp->motTime;
    Mtx34 model, scale, rotation;
    PSMTXTrans(model, mp->position.x, mp->position.y, mp->position.z);
    f32 size = marioGetScale();
    PSMTXScale(scale, mp->scale.x * size, mp->scale.y * size, mp->scale.z * size);
    PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'y');
    PSMTXConcat(model, rotation, model);
    PSMTXConcat(model, scale, model);
    animPoseMain(poseId);
    animPoseSetMaterialFlagOn(poseId, 0x2000);
    animPoseSetMaterialEvtColor(poseId, (GXColor) {255, 255, 255, alpha});
    animPoseDrawMtx(poseId, model, 1, 0.0f, 1.0f);
    animPoseDrawMtx(poseId, model, 2, 0.0f, 1.0f);
    animPoseDrawMtx(poseId, model, 3, 0.0f, 1.0f);
}

void fn_80057D34(s32 id, s32 duration, s32 destCamId);
void fn_8011742C(s32 phase, CamEntry * cam);

static const f32 megaCameraDistance[] = {750.0f, 1100.0f, 1500.0f, 750.0f};
static const f32 megaCameraHeight[] = {130.0f, 190.0f, 260.0f, 130.0f};

void fn_8011742C(s32 phase, CamEntry * cam)
{
    MarioWork * mp = marioGetPtr();
    switch (phase)
    {
        case 0:
        {
            cam->unknown_0x1a8.y = cam->unknown_0x19c.y =
                cam->unknown_0x100.y + megaCameraHeight[mp->character];
            cam->unknown_0x19c.z = cam->unknown_0x1a8.z + megaCameraDistance[mp->character];

            Vec3 min, max;
            hitGetMapEntryBbox(0, &min, &max);
            if (cam->unknown_0x1a8.x + cam->left < min.x)
                cam->unknown_0x1a8.x = cam->unknown_0x19c.x = min.x - cam->left;
            if (cam->unknown_0x1a8.x + cam->right > max.x)
                cam->unknown_0x1a8.x = cam->unknown_0x19c.x = max.x - cam->right;
            break;
        }
    }

    if (mp->motionId != MOT_MEGA_STAR && !(mp->flags & 0x40000000))
    {
        fn_80057C88(mp->camId, cam->pos, cam->target, 0, CAM_ID_2D);
        fn_80057D34(mp->camId, 500, CAM_ID_2D);
        cam->unknown_0x25c = 0;
    }
}

// NOT_DECOMPILED fn_80117590

void fn_80118110()
{
    MarioWork * mp = marioGetPtr();
    if (!(mp->flags & 0x40000000))
    {
        marioDropCatch();
        marioChgMot(MOT_MEGA_STAR);
        mp->flags |= 0x10000000;
    }
}

}
