/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

void fn_8005AD8C();
void fn_8005ADDC();
void fn_8005AF70(s32 scissorNo);
DispEntry * fn_8005B40C();
DispCallback * fn_8005B414();

#define MAX_DISPOBJ 2048

static DispScissor dispScissors[MAX_SCISSOR_NO];
static DispEntry * pDispWork;
static DispEntry ** pSortWork;
static s32 entry_n;
static DispEntry * currentWorkPtr;
static DispCallback * currentCallbackPtr;
static s32 nextScissorId;

void fn_8005AD8C()
{
    pDispWork = (DispEntry *) __memAlloc(HEAP_MAIN, MAX_DISPOBJ * sizeof(DispEntry));
    pSortWork = (DispEntry **) __memAlloc(HEAP_MAIN, MAX_DISPOBJ * sizeof(DispEntry *));
    entry_n = 0;
    currentCallbackPtr = NULL;
    nextScissorId = 0;
}

void fn_8005ADDC()
{
    entry_n = 0;
    currentCallbackPtr = NULL;
}

void dispEntry(s32 cameraId, s32 renderMode, f32 z, DispCallback * callback, void * callbackParam)
{
    if (pDispWork == NULL)
        return;

    DispEntry * entry = &pDispWork[entry_n];
    s32 scissorId = nextScissorId;
    nextScissorId = 0;
    if (z != z) // Ignore NaN depth values.
        return;
    if (!((f32) fabs(z) <= (f32) DISP_ZOFFSET))
        __assert2(__FILE__, 63, "fabs(z) <= DISP_ZOFFSET",
                  "ソート用のＺ値がオーバーしています [ z = %f ]\n", z);

    entry->cameraId = (s8) cameraId;
    entry->renderMode = (s8) renderMode;
    entry->callback = callback;
    entry->callbackParam = callbackParam;
    entry->scissorId = (u8) scissorId;
    switch (renderMode)
    {
        case 2:
        case 9:
        case 10:
        case 11:
            entry->order = (f32) DISP_ZOFFSET * renderMode;
            entry->order += z;
            break;
        default:
            entry->order = (f32) DISP_ZOFFSET * renderMode;
            entry->order -= z;
            break;
    }
    pSortWork[entry_n] = entry;
    entry_n++;
    SPM_ASSERT_(86, entry_n < MAX_DISPOBJ, "dispdrv Entry Overflow");
}

void fn_8005AF70(s32 scissorNo)
{
    SPM_ASSERT_(95, scissorNo < MAX_SCISSOR_NO, "シザリング番号の上限を超えています");
    nextScissorId = scissorNo + 1;
}

void dispSetScissor(s32 scissorNo, u32 left, u32 top, u32 width, u32 height)
{
    SPM_ASSERT_(103, scissorNo < MAX_SCISSOR_NO, "シザリング番号の上限を超えています");
    dispScissors[scissorNo].left = left;
    dispScissors[scissorNo].top = top;
    dispScissors[scissorNo].width = width;
    dispScissors[scissorNo].height = height;
}

static s32 fn_8005B040(void * lhs, void * rhs)
{
    DispEntry * a = *(DispEntry **) lhs;
    DispEntry * b = *(DispEntry **) rhs;
    if (a->order > b->order)
        return 1;
    if (a->order < b->order)
        return -1;
    return 0;
}

void dispSort()
{
    qqsort((char *) pSortWork, (size_t) entry_n, sizeof(DispEntry *), fn_8005B040);
}

void dispDraw(s32 cameraId)
{
    currentCallbackPtr = NULL;
    for (s32 i = 0; i < entry_n; i++)
    {
        DispEntry * entry = pSortWork[i];
        if ((u8) entry->cameraId != cameraId)
            continue;

        if (entry->scissorId != 0)
        {
            GXSetScissor(dispScissors[entry->scissorId - 1].left,
                         dispScissors[entry->scissorId - 1].top,
                         dispScissors[entry->scissorId - 1].width,
                         dispScissors[entry->scissorId - 1].height);
        }

        GXSetColorUpdate(true);
        switch (cameraId)
        {
            case CAM_ID_3D:
            case CAM_ID_7:
            case CAM_ID_9:
                GXSetAlphaUpdate(false);
                break;
            default:
                GXSetAlphaUpdate(true);
                break;
        }
        GXSetZScaleOffset(1.0f, 0.0f);

        switch ((u8) entry->renderMode)
        {
            case 3:
            case 4:
            case 5:
                GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_OR);
                GXSetZCompLoc(true);
                GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
                GXSetZMode(true, GX_LEQUAL, true);
                break;
            case 0:
                GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
                GXSetZCompLoc(true);
                GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
                GXSetZMode(false, GX_LEQUAL, false);
                break;
            case 6:
            case 7:
            case 8:
                GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
                GXSetZCompLoc(false);
                GXSetAlphaCompare(GX_GEQUAL, 128, GX_AOP_OR, GX_NEVER, 0);
                GXSetZMode(true, GX_LEQUAL, true);
                break;
            case 1:
                GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
                GXSetZCompLoc(false);
                GXSetAlphaCompare(GX_GEQUAL, 128, GX_AOP_OR, GX_NEVER, 0);
                GXSetZMode(false, GX_LEQUAL, false);
                break;
            case 2:
            case 9:
            case 10:
            case 11:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                GXSetZCompLoc(true);
                GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
                GXSetZMode(true, GX_LEQUAL, false);
                break;
        }

        currentWorkPtr = entry;
        entry->callback(cameraId, entry->callbackParam);
        currentCallbackPtr = entry->callback;
        if (entry->scissorId != 0)
            GXSetScissor(0, 0, 608, 480);
    }
}

f32 dispCalcZ(Vec3 * position)
{
    CamEntry * camera = camGetPtr(CAM_ID_3D);
    f32 range = 10000.0f;
    f32 halfRange = range / 2.0f;
    Vec3 projected;
    PSMTXMultVec(camera->viewMtx, position, &projected);
    PSMTX44MultVec(camera->projMtx, &projected, &projected);
    f32 z = projected.z * halfRange + halfRange;
    if (z < 0.0f)
        z = 0.0f;
    else if (z > range)
        z = range;
    z *= -1.0f;
    return z;
}

DispEntry * fn_8005B40C()
{
    return currentWorkPtr;
}

DispCallback * fn_8005B414()
{
    return currentCallbackPtr;
}

}
