// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/guide.h>
#include <spm/fairy.h>
#include <spm/hitdrv.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

extern const f32 lbl_1_rodata_1D548[];

// Indices in the shared stage constants.
enum
{
    QUARTER_TURN = 0, FULL_TURN = 3, ZERO = 4, RADIANS = 5, HALF = 7,
    GUIDE_DEPTH = 8, PIXL_PIVOT = 8, ORBIT_TURNS = 13, ONE = 14, CURVE_END = 15,
    BG_RADIUS = 16, RADIUS = 17, SPIN_TURNS = 18, HALF_TURN = 19,
    DEPTH_BIAS = 20, PIXL_DEPTH = 21
};
static inline f32 orbitSin(f32 angle)
{
    return sinf(lbl_1_rodata_1D548[RADIANS] * angle);
}

static inline f32 orbitCos(f32 angle)
{
    return cosf(lbl_1_rodata_1D548[RADIANS] * angle);
}

s32 fn_1_14BA8(EvtEntry * script, bool isFirstCall);

s32 fn_1_14BA8(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    s32 id = evtGetValue(script, args[1]);
    const char * name = (const char *) evtGetValue(script, args[2]);
    MarioWork * mario = marioGetPtr();
    GuideWork * guide = guideGetWork();
    // For type 2 the calling script passes an active Pixl index.
    FairyEntry * fairy = type != 2 ? NULL : fairyIdToPtr(id);
    if (isFirstCall)
        script->tempS[0] = 0;

    f32 t = intplGetValue(INTPL_MODE_COS_IN_OUT, lbl_1_rodata_1D548[ZERO],
                          lbl_1_rodata_1D548[CURVE_END], script->tempS[0], 300) / lbl_1_rodata_1D548[CURVE_END];
    f32 radius = (mario->flags & MARIO_FLAG_BG_MODE)
        ? lbl_1_rodata_1D548[BG_RADIUS] * t : lbl_1_rodata_1D548[RADIUS] * t;
    f32 degrees = lbl_1_rodata_1D548[FULL_TURN] * t;
    f32 angle = lbl_1_rodata_1D548[ORBIT_TURNS] * degrees + lbl_1_rodata_1D548[QUARTER_TURN];
    f32 rotation = lbl_1_rodata_1D548[SPIN_TURNS] * degrees;
    if (mario->directionView > lbl_1_rodata_1D548[HALF_TURN])
        angle = lbl_1_rodata_1D548[HALF_TURN] + angle;

    Vec3 center;
    hitObjGetPos(name, &center);
    if (!(mario->flags & MARIO_FLAG_BG_MODE))
        center.z = lbl_1_rodata_1D548[ZERO];
    switch (type)
    {
        case 0:
        {
            mario->scale.x = t;
            mario->scale.y = t;
            mario->scale.z = t;
            mario->axisRotation.z = rotation;
            f32 height = fn_80130E40();
            mario->pivotPoint.y = height * lbl_1_rodata_1D548[HALF];
            mario->position.x = radius * orbitSin(angle) + center.x;
            f32 cosine = orbitCos(angle);
            // US0 queries the height separately for the pivot and position.
            height = fn_80130E40();
            mario->position.y = radius * cosine + center.y - height * lbl_1_rodata_1D548[HALF];
            mario->position.z = lbl_1_rodata_1D548[DEPTH_BIAS] + center.z;
            break;
        }
        case 1:
            guide->scale.x = t;
            guide->scale.y = t;
            guide->scale.z = t;
            guide->pos.x = radius * orbitSin(angle) + center.x;
            guide->pos.y = radius * orbitCos(angle) + center.y;
            guide->pos.z = lbl_1_rodata_1D548[DEPTH_BIAS] + center.z
                         - lbl_1_rodata_1D548[GUIDE_DEPTH];
            break;
        case 2:
            fairy->unknown_0x80.x = t;
            fairy->unknown_0x80.y = t;
            fairy->unknown_0x80.z = t;
            fairy->unknown_0x8c.z = rotation;
            fairy->unknown_0x98.y = lbl_1_rodata_1D548[PIXL_PIVOT] * t;
            fairy->position.x = radius * orbitSin(angle) + center.x;
            fairy->position.y = radius * orbitCos(angle) + center.y;
            fairy->position.z = lbl_1_rodata_1D548[DEPTH_BIAS] + center.z
                         - lbl_1_rodata_1D548[PIXL_DEPTH];
            break;
    }

    if (++script->tempS[0] > 300)
    {
        switch (type)
        {
            case 0:
                mario->scale.x = lbl_1_rodata_1D548[ONE];
                mario->scale.y = lbl_1_rodata_1D548[ONE];
                mario->scale.z = lbl_1_rodata_1D548[ONE];
                mario->axisRotation.z = lbl_1_rodata_1D548[ZERO];
                mario->pivotPoint.y = lbl_1_rodata_1D548[ZERO];
                break;
            case 1:
                guide->scale.x = lbl_1_rodata_1D548[ONE];
                guide->scale.y = lbl_1_rodata_1D548[ONE];
                guide->scale.z = lbl_1_rodata_1D548[ONE];
                break;
            case 2:
                fairy->unknown_0x80.x = lbl_1_rodata_1D548[ONE];
                fairy->unknown_0x80.y = lbl_1_rodata_1D548[ONE];
                fairy->unknown_0x80.z = lbl_1_rodata_1D548[ONE];
                fairy->unknown_0x8c.z = lbl_1_rodata_1D548[ZERO];
                fairy->unknown_0x98.y = lbl_1_rodata_1D548[ZERO];
                break;
        }
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
