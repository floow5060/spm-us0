/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/evt_door.h>
#include <spm/mario_sbr.h>
#include <spm/spmario_snd.h>
#include <spm/camdrv.h>
#include <spm/evt_cam.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <wii/mtx.h>

extern "C" {

void fn_800582EC(s32 camId, s32 param);

void fn_80058688(f32 x, f32 y, f32 z, s32 id, u32 duration);
s32 fn_800586E8(s32 id);
s32 fn_8005829C();
s32 fn_80058704();
void fn_80058728(f32 value);
void fn_80053088();
void fn_80054688();
void fn_800530FC(const char * name);
void fn_80053190(const char * name);
void fn_80053224();
void fn_8005326C();
s32 fn_800E1208();

s32 evt_cam_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    s32 id = evtGetValue(script, args[1]);
    u32 mask = (u32) args[2];
    if (on)
        camGetPtr(id)->flag |= mask;
    else
        camGetPtr(id)->flag &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_cam_get_at(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    CamEntry * cam = camGetPtr(id);
    evtSetFloat(script, args[1], cam->target.x);
    evtSetFloat(script, args[2], cam->target.y);
    evtSetFloat(script, args[3], cam->target.z);
    return EVT_RET_CONTINUE;
}

s32 evt_cam_get_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    CamEntry * cam = camGetPtr(id);
    evtSetFloat(script, args[1], cam->pos.x);
    evtSetFloat(script, args[2], cam->pos.y);
    evtSetFloat(script, args[3], cam->pos.z);
    return EVT_RET_CONTINUE;
}

s32 evt_cam_shake(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    u32 duration = (u32) evtGetValue(script, args[4]);
    s32 mode = evtGetValue(script, args[5]);
    if (isFirstCall)
    {
        if (mode == 0)
            camShakeInit(x, y, z, (CameraId) id, duration);
        else
            fn_80058688(x, y, z, id, duration);
    }
    return fn_800586E8(id) ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 evt_cam3d_evt_zoom_in(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 projection = args[0];
    EvtVar posXArg = args[1];
    f32 posX = evtGetFloat(script, posXArg);
    EvtVar posYArg = args[2];
    f32 posY = evtGetFloat(script, posYArg);
    EvtVar posZArg = args[3];
    f32 posZ = evtGetFloat(script, posZArg);
    EvtVar targetXArg = args[4];
    f32 targetX = evtGetFloat(script, targetXArg);
    EvtVar targetYArg = args[5];
    f32 targetY = evtGetFloat(script, targetYArg);
    EvtVar targetZArg = args[6];
    f32 targetZ = evtGetFloat(script, targetZArg);
    s32 duration = evtGetValue(script, args[7]);
    s32 dest = evtGetValue(script, args[8]);
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    cam->zoomStartPos.x = cam->pos.x;
    cam->zoomStartPos.y = cam->pos.y;
    cam->zoomStartPos.z = cam->pos.z;
    cam->zoomStartTarget.x = cam->target.x;
    cam->zoomStartTarget.y = cam->target.y;
    cam->zoomStartTarget.z = cam->target.z;
    cam->zoomDestPos.x = cam->pos.x;
    cam->zoomDestPos.y = cam->pos.y;
    cam->zoomDestPos.z = cam->pos.z;
    cam->zoomDestTarget.x = cam->target.x;
    cam->zoomDestTarget.y = cam->target.y;
    cam->zoomDestTarget.z = cam->target.z;
    if (posXArg != EVT_NULLPTR)
        cam->zoomDestPos.x = posX;
    if (posYArg != EVT_NULLPTR)
        cam->zoomDestPos.y = posY;
    if (posZArg != EVT_NULLPTR)
        cam->zoomDestPos.z = posZ;
    if (targetXArg != EVT_NULLPTR)
        cam->zoomDestTarget.x = targetX;
    if (targetYArg != EVT_NULLPTR)
        cam->zoomDestTarget.y = targetY;
    if (targetZArg != EVT_NULLPTR)
        cam->zoomDestTarget.z = targetZ;
    cam->zoomStartTime = gp->time;
    cam->zoomDuration = duration;
    cam->zoomDestCamId = dest;
    cam->unknown_0xe4 = 0;
    cam->cameraMode = 2;
    cam->unknown_0x250 = 0;
    if (projection == -1)
        cam->zoomProjection = cam->projectionType;
    else
        cam->zoomProjection = (GXProjectionType) projection;

    if ((camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9) &&
        targetZArg != EVT_NULLPTR && posZArg != EVT_NULLPTR &&
        !(cam->flag & 0x20000000) && !(fn_800E1208() & 1))
    {
        Vec3 direction;
        f32 distance = PSVECDistance(&cam->zoomDestPos, &cam->zoomDestTarget);
        PSVECSubtract(&cam->zoomDestPos, &cam->zoomDestTarget, &direction);
        PSVECNormalize(&direction, &direction);
        PSVECScale(&direction, &direction, 0.84f * distance);
        PSVECAdd(&cam->zoomDestTarget, &direction, &cam->zoomDestPos);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E03C8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    cam->zoomStartPos.x = cam->pos.x;
    cam->zoomStartPos.y = cam->pos.y;
    cam->zoomStartPos.z = cam->pos.z;
    cam->zoomStartTarget.x = cam->target.x;
    cam->zoomStartTarget.y = cam->target.y;
    cam->zoomStartTarget.z = cam->target.z;
    cam->zoomDestPos.x = cam->pos.x;
    cam->zoomDestPos.y = cam->pos.y;
    cam->zoomDestPos.z = cam->pos.z;
    cam->zoomDestTarget.x = cam->target.x;
    cam->zoomDestTarget.y = cam->target.y;
    cam->zoomDestTarget.z = cam->target.z;
    cam->zoomStartTime = gp->time;
    cam->zoomDuration = 0;
    cam->zoomDestCamId = CAM_ID_2D;
    cam->unknown_0xe4 = 0;
    cam->cameraMode = 2;
    cam->unknown_0x250 = 0;
    cam->zoomProjection = cam->projectionType;
    return EVT_RET_CONTINUE;
}

s32 func_800e02bc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    Vec3 target, pos, point;
    point.x = x;
    point.y = y;
    point.z = z;
    fn_800532B4(id, &point, &pos, &target);
    cam->zoomStartPos.x = pos.x;
    cam->zoomStartPos.y = pos.y;
    cam->zoomStartPos.z = pos.z;
    cam->zoomStartTarget.x = target.x;
    cam->zoomStartTarget.y = target.y;
    cam->zoomStartTarget.z = target.z;
    cam->zoomDestPos.x = pos.x;
    cam->zoomDestPos.y = pos.y;
    cam->zoomDestPos.z = pos.z;
    cam->zoomDestTarget.x = target.x;
    cam->zoomDestTarget.y = target.y;
    cam->zoomDestTarget.z = target.z;
    cam->zoomStartTime = gp->time;
    cam->zoomDuration = 0;
    cam->zoomDestCamId = CAM_ID_2D;
    cam->unknown_0xe4 = 0;
    cam->cameraMode = 2;
    cam->unknown_0x250 = 0;
    cam->zoomProjection = cam->projectionType;
    return EVT_RET_CONTINUE;
}

s32 evt_cam_zoom_to_coords(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 duration = evtGetValue(script, args[0]);
    s32 dest = evtGetValue(script, args[1]);
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    if (cam->cameraMode == 2)
    {
        cam->zoomStartPos.x = cam->pos.x;
        cam->zoomStartPos.y = cam->pos.y;
        cam->zoomStartPos.z = cam->pos.z;
        cam->zoomStartTarget.x = cam->target.x;
        cam->zoomStartTarget.y = cam->target.y;
        cam->zoomStartTarget.z = cam->target.z;
        cam->zoomStartTime = gp->time;
        cam->zoomDuration = duration;
        cam->zoomDestCamId = dest;
        cam->unknown_0xe4 = 0;
        cam->cameraMode = 2;
        cam->unknown_0x250 = 1;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_cam_look_at_door(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    s32 wait = evtGetValue(script, args[0]);
    s32 to3d = evtGetValue(script, args[1]);
    if (isFirstCall)
    {
        script->tempS[0] = 0;
        if (!camCheck3d(mp->camId))
        {
            if (to3d)
                fn_800582EC(mp->camId, 0);
            else
                return EVT_RET_CONTINUE;
        }
        else if (!to3d)
        {
            if ((mp->dispFlags & 0x80000000) && strcmp(gp->mapName, "mac_03") != 0)
            {
                if (evtDoorGetActiveDoorDesc() == NULL)
                {
                    Vec3 view = *(Vec3 *) camGetPtr(mp->camId)->viewMtx[2];
                    if (view.x > 0.0f)
                        script->tempS[0] = 2;
                    else
                        script->tempS[0] = 1;
                }
                else
                {
                    Vec3 view = *(Vec3 *) camGetPtr(mp->camId)->viewMtx[2];
                    if (view.z > 0.0f)
                        script->tempS[0] = 2;
                    else
                        script->tempS[0] = 1;
                }
            }
            fn_800582EC(mp->camId, 1);
        }
        else
            return EVT_RET_CONTINUE;
        if (to3d)
            spsndSFXOn("SFX_SYS_3D1");
        else
            spsndSFXOn("SFX_SYS_2D1");
    }

    if (!wait || cam->unknown_0xe4 >= cam->unknown_0xe0)
    {
        if (script->tempS[0] == 1)
        {
            mp->dispDirectionTarget = 180.0f;
            mp->directionView = fn_8014FB94(mp->dispDirectionTarget);
            mp->directionWorld = mp->directionView;
        }
        else if (script->tempS[0] == 2)
        {
            mp->dispDirectionTarget = 0.0f;
            mp->directionView = fn_8014FB94(mp->dispDirectionTarget);
            mp->directionWorld = mp->directionView;
        }
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800e0720(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 axis = evtGetValue(script, args[0]);
    f32 threshold = evtGetFloat(script, args[1]);
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    if (axis == 0)
    {
        if (cam->unknown_0xec > threshold)
            return EVT_RET_CONTINUE;
    }
    else if (cam->unknown_0xe8 > threshold)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800e07bc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    CamEntry * cam = camGetPtr(marioGetPtr()->camId);
    Vec3 point;
    point.x = x;
    point.y = y;
    point.z = z;
    cam->flag |= 0x10;
    cam->unknown_0x100.x = point.x;
    cam->unknown_0x100.y = point.y;
    cam->unknown_0x100.z = point.z;
    cam->unknown_0x10c = y;
    return EVT_RET_CONTINUE;
}

s32 func_800e0890(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    Unk value = (Unk) evtGetValue(script, args[1]);
    camGetPtr(id)->unknown_0x25c = value;
    return EVT_RET_CONTINUE;
}

s32 fn_800E0AC8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    return fn_8005829C() ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 func_800e092c(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    CamEntry * cam = camGetPtr(mario->camId);
    fn_80053088();
    fn_80054688();
    cam->unknown_0x100.x = mario->position.x;
    cam->unknown_0x100.y = mario->position.y;
    cam->unknown_0x100.z = mario->position.z;
    cam->unknown_0x10c = cam->unknown_0x100.y;
    return EVT_RET_CONTINUE;
}

s32 evt_cam_check_dimension(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    if (evtGetValue(script, args[0]))
        evtSetValue(script, args[1], camCheck3d(CAM_ID_3D));
    else
        evtSetValue(script, args[1], !camCheck3d(CAM_ID_3D));
    return EVT_RET_CONTINUE;
}

s32 func_800e0a14(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
        evtSetValue(script, args[0], 1);
    else
        evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800E0C54

s32 fn_800E0D28(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    return fn_80058704() ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 fn_800E0D5C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    fn_80058728(evtGetFloat(script, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_800e0bbc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    if (name != NULL)
    {
        if (on)
            fn_800530FC(name);
        else
            fn_80053190(name);
    }
    else
    {
        if (on)
            fn_80053224();
        else
            fn_8005326C();
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e0c40(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    CamEntry * cam = camGetPtr(marioGetPtr()->camId);
    if (seqGetSeq() != SEQ_GAME)
        return EVT_RET_CONTINUE;
    return cam->projectionType != GX_ORTHOGRAPHIC ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

}
