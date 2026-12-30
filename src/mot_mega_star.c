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

void fn_80118160(HitObj * floor, u32 interval);

static EVT_BEGIN(stepShake)
    USER_FUNC(evt_cam_shake, LW(0), FLOAT(0.0f), FLOAT(0.4f), FLOAT(0.0f), 100, 0)
    RETURN()
EVT_END()

static const char * normalSteps[8] = {
    "SFX_P_MARIO_MOVE1R", "SFX_P_MARIO_MOVE1L",
    "SFX_P_PEACH_MOVE1R", "SFX_P_PEACH_MOVE1L",
    "SFX_P_KOOPA_MOVE1R", "SFX_P_KOOPA_MOVE1L",
    "SFX_P_LUIGI_MOVE1R", "SFX_P_LUIGI_MOVE1L",
};

static const char * waterSteps[8] = {
    "SFX_P_MARIO_WATER_STEP1R", "SFX_P_MARIO_WATER_STEP1L",
    "SFX_P_PEACH_WATER_STEP1R", "SFX_P_PEACH_WATER_STEP1L",
    "SFX_P_KOOPA_WATER_STEP1R", "SFX_P_KOOPA_WATER_STEP1L",
    "SFX_P_LUIGI_WATER_STEP1R", "SFX_P_LUIGI_WATER_STEP1L",
};

static const char * surfaceSteps[8] = {
    "SFX_P_MARIO_MOVE1R_WATER", "SFX_P_MARIO_MOVE1L_WATER",
    "SFX_P_PEACH_MOVE1R_WATER", "SFX_P_PEACH_MOVE1L_WATER",
    "SFX_P_KOOPA_MOVE1R_WATER", "SFX_P_KOOPA_MOVE1L_WATER",
    "SFX_P_LUIGI_MOVE1R_WATER", "SFX_P_LUIGI_MOVE1L_WATER",
};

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

// NOT_DECOMPILED fn_8011742C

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

// Both walk callbacks pass an even interval of at least two frames.
void fn_80118160(HitObj * floor, u32 interval)
{
    MarioWork * mp = marioGetPtr();
    s32 frame = (s32) mp->motTime;
    s32 sound = -1;
    u32 attr = floor != NULL ? hitGetAttr(floor) : 0;

    if (frame % interval == 0)
    {
        if (mp->miscFlags & 0x800000)
            sound = spsndSFXOn_3D("SFX_F_NORIMONO_MOVE1", &mp->position);
        else if (!(mp->flags & 0x40000000))
        {
            if (attr & 0x100000)
                return;
            if ((attr & 0x80000000) && floor != NULL &&
                strcmp(mobjGetModelName(floor->owner.mobj), "MOBJ_ta3_kaze_aka") == 0)
                return;

            if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
                sound = spsndSFXOn_3D(waterSteps[mp->character * 2], &mp->position);
            else if ((attr & 0x100) || ((mp->miscFlags & 0x4000) && (attr & 0x200)))
                sound = spsndSFXOn_3D(surfaceSteps[mp->character * 2], &mp->position);
            else
                sound = spsndSFXOn_3D(normalSteps[mp->character * 2], &mp->position);
        }

        if (mp->flags & 0x40000000)
        {
            EvtEntry * evt = evtEntry(stepShake, 0, 0);
            evt->lw[0] = 5;
        }
    }
    else if (frame % (interval / 2) == 0)
    {
        if (!(mp->miscFlags & 0x800000) && !(mp->flags & 0x40000000))
        {
            if (attr & 0x100000)
                return;
            if ((attr & 0x80000000) && floor != NULL &&
                strcmp(mobjGetModelName(floor->owner.mobj), "MOBJ_ta3_kaze_aka") == 0)
                return;

            if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
                sound = spsndSFXOn_3D(waterSteps[mp->character * 2 + 1], &mp->position);
            else if ((attr & 0x100) || ((mp->miscFlags & 0x4000) && (attr & 0x200)))
                sound = spsndSFXOn_3D(surfaceSteps[mp->character * 2 + 1], &mp->position);
            else
                sound = spsndSFXOn_3D(normalSteps[mp->character * 2 + 1], &mp->position);
        }
    }

    if ((mp->miscFlags & 0x4000) && sound != 0xffffffff)
        spsndSFX_vol(sound, 88);
}

}
