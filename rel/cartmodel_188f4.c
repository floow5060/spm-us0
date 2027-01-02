// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/cart.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/system.h>

extern "C" {

extern const char lbl_1_rodata_25E60[];
extern const f32 lbl_1_rodata_25F40[];

enum { BODY = 0, WHEEL_1 = 11, WHEEL_2 = 24 };
enum
{
    MAP_SCALE, ZERO, ONE, NEG_ONE, QUARTER_TURN, THREE_QUARTERS,
    RADIANS
};

void fn_1_188F4();
void fn_1_18A3C();

void fn_1_188F4()
{
    MapObj * body = mapGetMapObj(lbl_1_rodata_25E60 + BODY);
    body->runtimeWorldMtx[0][0] = lbl_1_bss_2C8->axisX.x;
    body->runtimeWorldMtx[1][0] = lbl_1_bss_2C8->axisX.y;
    body->runtimeWorldMtx[2][0] = lbl_1_bss_2C8->axisX.z;
    body->runtimeWorldMtx[0][1] = lbl_1_bss_2C8->axisY.x;
    body->runtimeWorldMtx[1][1] = lbl_1_bss_2C8->axisY.y;
    body->runtimeWorldMtx[2][1] = lbl_1_bss_2C8->axisY.z;
    body->runtimeWorldMtx[0][2] = lbl_1_bss_2C8->axisZ.x;
    body->runtimeWorldMtx[1][2] = lbl_1_bss_2C8->axisZ.y;
    body->runtimeWorldMtx[2][2] = lbl_1_bss_2C8->axisZ.z;
    body->runtimeWorldMtx[0][3] = (lbl_1_bss_2C8->position.x - lbl_1_bss_2C8->origin.x) / lbl_1_rodata_25F40[MAP_SCALE];
    body->runtimeWorldMtx[1][3] = (lbl_1_bss_2C8->position.y - lbl_1_bss_2C8->origin.y) / lbl_1_rodata_25F40[MAP_SCALE];
    body->runtimeWorldMtx[2][3] = (lbl_1_bss_2C8->position.z - lbl_1_bss_2C8->origin.z) / lbl_1_rodata_25F40[MAP_SCALE];
    body->flag0 |= 0x200100;

    mapObjRotate(lbl_1_rodata_25E60 + WHEEL_1, lbl_1_rodata_25F40[ZERO], lbl_1_rodata_25F40[ZERO], lbl_1_bss_2C8->wheelAngle);
    mapObjRotate(lbl_1_rodata_25E60 + WHEEL_2, lbl_1_rodata_25F40[ZERO], lbl_1_rodata_25F40[ZERO], lbl_1_bss_2C8->wheelAngle);
}

void fn_1_18A3C()
{
    MarioWork * mario = marioGetPtr();
    f32 scale = marioGetScale();
    Mtx34 rotation, transform, model;
    Vec3 pos, offset;

    model[0][0] = mario->gravUnitRight.x * scale;
    model[1][0] = mario->gravUnitRight.y * scale;
    model[2][0] = mario->gravUnitRight.z * scale;
    model[0][1] = mario->gravUnitUp.x * scale;
    model[1][1] = mario->gravUnitUp.y * scale;
    model[2][1] = mario->gravUnitUp.z * scale;
    model[0][2] = mario->gravUnitForward.x * scale;
    model[1][2] = mario->gravUnitForward.y * scale;
    model[2][2] = mario->gravUnitForward.z * scale;
    model[0][3] = lbl_1_rodata_25F40[ZERO];
    model[1][3] = lbl_1_rodata_25F40[ZERO];
    model[2][3] = lbl_1_rodata_25F40[ZERO];

    if (lbl_1_bss_2C8->axisY.y < lbl_1_rodata_25F40[ZERO])
    {
        PSMTXScale(transform, lbl_1_rodata_25F40[ONE], lbl_1_rodata_25F40[ONE], lbl_1_rodata_25F40[NEG_ONE]);
        PSMTXConcat(model, transform, model);
    }

    f32 angle = reviseAngle(mario->dispDirectionCurrent);
    if (angle >= lbl_1_rodata_25F40[QUARTER_TURN] && angle <= lbl_1_rodata_25F40[THREE_QUARTERS])
    {
        PSMTXScale(transform, lbl_1_rodata_25F40[ONE], lbl_1_rodata_25F40[ONE], lbl_1_rodata_25F40[NEG_ONE]);
        PSMTXConcat(model, transform, model);
    }

    f32 turn = reviseAngle(mario->dispDirectionCurrent - mario->unknown_0x170);
    PSMTXRotAxisRad(rotation, &mario->gravUnitUp, lbl_1_rodata_25F40[RADIANS] * turn);
    PSMTXConcat(rotation, model, model);

    pos = mario->position;
    PSVECScale(&lbl_1_bss_2C8->axisX, &offset, mario->modelTranslation.x);
    PSVECAdd(&pos, &offset, &pos);
    PSVECScale(&lbl_1_bss_2C8->axisY, &offset, mario->modelTranslation.y);
    PSVECAdd(&pos, &offset, &pos);
    PSVECScale(&lbl_1_bss_2C8->axisZ, &offset, mario->modelTranslation.z);
    PSVECAdd(&pos, &offset, &pos);
    PSMTXTrans(transform, pos.x, pos.y, pos.z);
    PSMTXConcat(transform, model, mario->unknown_0x130c);
}

}
