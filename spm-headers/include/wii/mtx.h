/*
    Revolution SDK MTX library
*/

#pragma once

#include <common.h>

CPP_WRAPPER(wii::mtx)

#define DEG_TO_RAD(a) (a * 0.01745329238474369f)

typedef struct
{
    f32 x, y;
} Vec2;

typedef struct
{
    s32 x, y;
} Vec2i;

typedef struct
{
    f32 x, y, z;
} Vec3;

typedef struct
{
    s32 x, y, z;
} Vec3i;

typedef f32 Mtx[3][4];
typedef Mtx Mtx34;
typedef f32 Mtx44[4][4];

void PSMTXIdentity(Mtx34 dest);
void PSMTXCopy(const Mtx34 src, Mtx34 dest);
void PSMTXConcat(Mtx34 src1, Mtx34 src2, Mtx34 dest);
u32 PSMTXInverse(const Mtx34 src, Mtx34 dest);
u32 PSMTXInvXpose(const Mtx34 src, Mtx34 dest);
void PSMTXRotRad(f32 rad, Mtx34 dest, char axis);
UNKNOWN_FUNCTION(PSMTXRotTrig)
UNKNOWN_FUNCTION(__PSMTXRotAxisRadInternal)
void PSMTXRotAxisRad(Mtx34 mtx, const Vec3 * axis, f32 radians);
void PSMTXTrans(Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXTransApply(const Mtx34 src, Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXScaleApply(const Mtx34 src, Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXQuat(Mtx34 dest, const f32 * rotation);
void C_MTXLookAt(Mtx34 dest, const Vec3 * eye, const Vec3 * up, const Vec3 * target);
void C_MTXLightFrustum(Mtx34 mtx, f32 top, f32 bottom, f32 left, f32 right, f32 nearPlane,
                       f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightPerspective(Mtx34 mtx, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS,
                           f32 transT);
void C_MTXLightOrtho(Mtx34 mtx, f32 top, f32 bottom, f32 left, f32 right,
                     f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void PSMTXMultVec(Mtx34 srcM, Vec3 * srcV, Vec3 * destV);
UNKNOWN_FUNCTION(PSMTXMultVecArray)
void PSMTXMultVecSR(Mtx34 srcM, Vec3 * srcV, Vec3 * destV);
void C_MTXFrustum(Mtx44 dest, f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far);
void C_MTXPerspective(Mtx44 dest, f32 fovY, f32 aspect, f32 near, f32 far);
void C_MTXOrtho(Mtx44 dest, f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far);
void PSMTX44Copy(const Mtx44 src, Mtx44 dest);
void PSMTX44MultVec(const Mtx44 mtx, const Vec3 * src, Vec3 * dst);
UNKNOWN_FUNCTION(PSMTX44MultVecArray)
void PSVECAdd(const Vec3 * a, const Vec3 * b, Vec3 * dest);
void PSVECSubtract(const Vec3 * src1, const Vec3 * src2, Vec3 * dest);
void PSVECScale(const Vec3 * src, Vec3 * dest, f32 scale);
void PSVECNormalize(const Vec3 * src, Vec3 * dest);
f32 PSVecSquareMag(const Vec3 * src);
f32 PSVecMag(const Vec3 * src);
f32 PSVECDotProduct(const Vec3 * src1, const Vec3 * src2);
void PSVECCrossProduct(const Vec3 * src1, const Vec3 * src2, Vec3 * dest);
void VECHalfAngle(const Vec3 * a, const Vec3 * b, Vec3 * half);
UNKNOWN_FUNCTION(VECReflect)
f32 PSVECSquareDistance(Vec3 * src1, Vec3 * src2);
f32 PSVECDistance(const Vec3 * a, const Vec3 * b);
UNKNOWN_FUNCTION(QUATMtx)
void QUATSlerp(const f32 * start, const f32 * end, f32 * result, f32 t);

CPP_WRAPPER_END()
