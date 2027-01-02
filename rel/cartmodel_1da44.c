// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/cart.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/system.h>
#include <spm/mario_sbr.h>
#include <spm/camdrv.h>
#include <msl/math.h>

extern "C" {

extern const char lbl_1_rodata_266CC[];
extern const f32 lbl_1_rodata_26800[];

enum { BODY = 0, WHEEL_1 = 11, WHEEL_2 = 24 };
enum
{
    MAP_SCALE, ZERO, ONE, NEG_ONE, QUARTER_TURN, THREE_QUARTERS,
    DEPTH_FRONT, DEPTH_BACK, RADIANS
};

static inline void mirrorPlayer(Mtx34 model, Mtx34 transform, f32 & facing)
{
    PSMTXScale(transform, lbl_1_rodata_26800[ONE], lbl_1_rodata_26800[ONE], lbl_1_rodata_26800[NEG_ONE]);
    PSMTXConcat(model, transform, model);
    facing *= lbl_1_rodata_26800[NEG_ONE];
}

static inline void addModelTranslation(MarioWork * mario, Vec3 & pos, Vec3 & offset)
{
    PSVECScale(&lbl_1_bss_2E0->axisX, &offset, mario->modelTranslation.x);
    PSVECAdd(&pos, &offset, &pos);
    PSVECScale(&lbl_1_bss_2E0->axisY, &offset, mario->modelTranslation.y);
    PSVECAdd(&pos, &offset, &pos);
    PSVECScale(&lbl_1_bss_2E0->axisZ, &offset, mario->modelTranslation.z);
    PSVECAdd(&pos, &offset, &pos);
}

void fn_1_1DA44();
void fn_1_1DB8C();

void fn_1_1DA44()
{
    MapObj * body = mapGetMapObj(lbl_1_rodata_266CC + BODY);
    body->runtimeWorldMtx[0][0] = lbl_1_bss_2E0->axisX.x;
    body->runtimeWorldMtx[1][0] = lbl_1_bss_2E0->axisX.y;
    body->runtimeWorldMtx[2][0] = lbl_1_bss_2E0->axisX.z;
    body->runtimeWorldMtx[0][1] = lbl_1_bss_2E0->axisY.x;
    body->runtimeWorldMtx[1][1] = lbl_1_bss_2E0->axisY.y;
    body->runtimeWorldMtx[2][1] = lbl_1_bss_2E0->axisY.z;
    body->runtimeWorldMtx[0][2] = lbl_1_bss_2E0->axisZ.x;
    body->runtimeWorldMtx[1][2] = lbl_1_bss_2E0->axisZ.y;
    body->runtimeWorldMtx[2][2] = lbl_1_bss_2E0->axisZ.z;
    body->runtimeWorldMtx[0][3] = (lbl_1_bss_2E0->position.x - lbl_1_bss_2E0->origin.x) / lbl_1_rodata_26800[MAP_SCALE];
    body->runtimeWorldMtx[1][3] = (lbl_1_bss_2E0->position.y - lbl_1_bss_2E0->origin.y) / lbl_1_rodata_26800[MAP_SCALE];
    body->runtimeWorldMtx[2][3] = (lbl_1_bss_2E0->position.z - lbl_1_bss_2E0->origin.z) / lbl_1_rodata_26800[MAP_SCALE];
    body->flag0 |= 0x200100;

    mapObjRotate(lbl_1_rodata_266CC + WHEEL_1, lbl_1_rodata_26800[ZERO], lbl_1_rodata_26800[ZERO], lbl_1_bss_2E0->wheelAngle);
    mapObjRotate(lbl_1_rodata_266CC + WHEEL_2, lbl_1_rodata_26800[ZERO], lbl_1_rodata_26800[ZERO], lbl_1_bss_2E0->wheelAngle);
}

void fn_1_1DB8C()
{
    MarioWork * mario = marioGetPtr();
    f32 scale = marioGetScale();
    f32 facing = lbl_1_rodata_26800[ONE];
    f32 depth = lbl_1_rodata_26800[ZERO];
    Mtx34 rotation, transform, model;
    Vec3 pos, offset, toCamera, cross, up;
    f32 sine, cosine;

    model[0][0] = mario->gravUnitRight.x * scale;
    model[1][0] = mario->gravUnitRight.y * scale;
    model[2][0] = mario->gravUnitRight.z * scale;
    model[0][1] = mario->gravUnitUp.x * scale;
    model[1][1] = mario->gravUnitUp.y * scale;
    model[2][1] = mario->gravUnitUp.z * scale;
    model[0][2] = mario->gravUnitForward.x * scale;
    model[1][2] = mario->gravUnitForward.y * scale;
    model[2][2] = mario->gravUnitForward.z * scale;
    model[0][3] = lbl_1_rodata_26800[ZERO];
    model[1][3] = lbl_1_rodata_26800[ZERO];
    model[2][3] = lbl_1_rodata_26800[ZERO];

    if (marioCheck3d() == 1)
    {
        if (lbl_1_bss_2E0->axisY.y < lbl_1_rodata_26800[ZERO])
        {
            mirrorPlayer(model, transform, facing);
        }

        pos = mario->position;
        addModelTranslation(mario, pos, offset);

        // Compare the camera and the player's up direction in the plane of the track.
        PSVECSubtract(&camGetPtr(CAM_ID_3D)->pos, &pos, &toCamera);
        toCamera.z = lbl_1_rodata_26800[ZERO];
        PSVECNormalize(&toCamera, &toCamera);
        up.x = mario->gravUnitUp.x;
        up.y = mario->gravUnitUp.y;
        up.z = lbl_1_rodata_26800[ZERO];
        PSVECNormalize(&up, &up);
        PSVECCrossProduct(&toCamera, &up, &cross);
        if ((lbl_1_bss_2E0->route == 0 && facing > lbl_1_rodata_26800[ZERO] && cross.z > lbl_1_rodata_26800[ZERO]) ||
            (lbl_1_bss_2E0->route == 1 && facing < lbl_1_rodata_26800[ZERO] && cross.z < lbl_1_rodata_26800[ZERO]))
        {
            mirrorPlayer(model, transform, facing);
        }

        if (lbl_1_bss_2E0->route == 1)
        {
            if (facing > lbl_1_rodata_26800[ZERO])
            {
                marioAdjustMoveDir();
                mario->directionView = lbl_1_rodata_26800[QUARTER_TURN];
                mario->directionWorld = lbl_1_rodata_26800[QUARTER_TURN];
            }
            else
                marioAdjustMoveDir();
        }
        else
        {
            if (facing > lbl_1_rodata_26800[ZERO])
                marioAdjustMoveDir();
            else
            {
                marioAdjustMoveDir();
                mario->directionView = lbl_1_rodata_26800[QUARTER_TURN];
                mario->directionWorld = lbl_1_rodata_26800[QUARTER_TURN];
            }
        }
    }

    f32 angle = reviseAngle(mario->dispDirectionCurrent);
    if (angle >= lbl_1_rodata_26800[QUARTER_TURN] && angle <= lbl_1_rodata_26800[THREE_QUARTERS])
    {
        mirrorPlayer(model, transform, facing);
    }

    if (marioCheck3d() == 1)
    {
        depth = facing < lbl_1_rodata_26800[ZERO] ? lbl_1_rodata_26800[DEPTH_FRONT] : lbl_1_rodata_26800[DEPTH_BACK];
        PSMTXTrans(transform, lbl_1_rodata_26800[ZERO], lbl_1_rodata_26800[ZERO], depth);
        PSMTXConcat(transform, model, model);
    }

    f32 turn = reviseAngle(mario->dispDirectionCurrent - mario->unknown_0x170);
    PSMTXRotAxisRad(rotation, &mario->gravUnitUp, lbl_1_rodata_26800[RADIANS] * turn);
    PSMTXConcat(rotation, model, model);

    if (marioCheck3d() == 1)
    {
        sincosf(mario->unknown_0x170, &sine, &cosine);
        PSMTXTrans(transform, sine * -fabsf(depth), lbl_1_rodata_26800[ZERO], cosine * -fabsf(depth));
        PSMTXConcat(transform, model, model);
    }

    pos = lbl_1_bss_2E0->position;
    addModelTranslation(mario, pos, offset);
    PSMTXTrans(transform, pos.x, pos.y, pos.z);
    PSMTXConcat(transform, model, mario->unknown_0x130c);
}

}
