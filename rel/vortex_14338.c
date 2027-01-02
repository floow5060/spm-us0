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
#include <spm/casedrv.h>
#include <spm/camdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_1D548[];

// Indices in the shared stage constants.
enum
{
    QUARTER_TURN = 0, PLAYER_PULL = 1, PLAYER_TURN = 2,
    FULL_TURN = 3, ZERO = 4, RADIANS = 5, SHRINK = 6, HALF = 7,
    SPIN_POS = 8, SPIN_NEG = 9, PIXL_PIVOT = 8,
    GUIDE_PULL = 10, GUIDE_TURN = 11, PIXL_PULL = 12, PIXL_TURN = 13
};

static inline void getOrbit(const Vec3 & pos, const Vec3 & center, f32 & radius, f32 & angle)
{
    if (!camCheck3d(CAM_ID_3D))
    {
        radius = distABf(center.x, center.y, pos.x, pos.y);
        angle = angleABf(center.x, center.y, pos.x, pos.y) - lbl_1_rodata_1D548[QUARTER_TURN];
    }
    else
    {
        radius = distABf(center.z, center.y, pos.z, pos.y);
        angle = angleABf(center.z, center.y, pos.z, pos.y) - lbl_1_rodata_1D548[QUARTER_TURN];
    }
}

static inline void wrapAngle(f32 & angle)
{
    if (angle > lbl_1_rodata_1D548[FULL_TURN])
        angle -= lbl_1_rodata_1D548[FULL_TURN];
    if (angle < lbl_1_rodata_1D548[ZERO])
        angle += lbl_1_rodata_1D548[FULL_TURN];
}

static inline void setOrbit(Vec3 & pos, Vec3 & scale, const Vec3 & center, f32 radius, f32 angle)
{
    if (!camCheck3d(CAM_ID_3D))
    {
        pos.x = radius * cosf(lbl_1_rodata_1D548[RADIANS] * angle) + center.x;
        pos.y = radius * sinf(lbl_1_rodata_1D548[RADIANS] * angle) + center.y;
        pos.z = center.z;
    }
    else
    {
        pos.x = center.x;
        pos.z = radius * cosf(lbl_1_rodata_1D548[RADIANS] * angle) + center.z;
        pos.y = radius * sinf(lbl_1_rodata_1D548[RADIANS] * angle) + center.y;
    }

    scale.x += lbl_1_rodata_1D548[SHRINK] * (lbl_1_rodata_1D548[SHRINK] - scale.x);
    scale.y += lbl_1_rodata_1D548[SHRINK] * (lbl_1_rodata_1D548[SHRINK] - scale.y);
    scale.z += lbl_1_rodata_1D548[SHRINK] * (lbl_1_rodata_1D548[SHRINK] - scale.z);
}

s32 fn_1_14338(EvtEntry * script, bool isFirstCall);

s32 fn_1_14338(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    MarioWork * mario = marioGetPtr();
    Vec3 center;
    if (mode == 0)
    {
        CaseEntry * entry = caseIdToPtr(script->casedrvId);
        hitObjGetPos(entry->names[0], &center);
    }
    else
    {
        const char * name = (const char *) evtGetValue(script, args[1]);
        hitObjGetPos(name, &center);
    }

    f32 radius, angle;
    getOrbit(mario->position, center, radius, angle);
    radius += lbl_1_rodata_1D548[PLAYER_PULL] * -radius;
    angle += lbl_1_rodata_1D548[PLAYER_TURN];
    wrapAngle(angle);
    setOrbit(mario->position, mario->scale, center, radius, angle);
    f32 height = fn_80130E40();
    mario->pivotPoint.y = height * lbl_1_rodata_1D548[HALF];
    mario->axisRotation.z += mario->dispDirectionCurrent < lbl_1_rodata_1D548[QUARTER_TURN]
        ? lbl_1_rodata_1D548[SPIN_POS] : lbl_1_rodata_1D548[SPIN_NEG];

    GuideWork * guide = guideGetWork();
    if (guide != NULL)
    {
        getOrbit(guide->pos, center, radius, angle);
        radius += lbl_1_rodata_1D548[GUIDE_PULL] * -radius;
        angle += lbl_1_rodata_1D548[GUIDE_TURN];
        wrapAngle(angle);
        setOrbit(guide->pos, guide->scale, center, radius, angle);
    }

    FairyEntry * fairy = fairyGetEntries();
    s32 count = fairyGetNum() + fairyGetNumExtra();
    for (s32 i = 0; i < count; i++, fairy++)
    {
        getOrbit(fairy->position, center, radius, angle);
        radius += lbl_1_rodata_1D548[PIXL_PULL] * -radius;
        angle += lbl_1_rodata_1D548[PIXL_TURN];
        wrapAngle(angle);
        setOrbit(fairy->position, fairy->unknown_0x80, center, radius, angle);
        fairy->unknown_0x98.y = lbl_1_rodata_1D548[PIXL_PIVOT];
        fairy->unknown_0x8c.z += fairy->angle < lbl_1_rodata_1D548[QUARTER_TURN]
            ? lbl_1_rodata_1D548[SPIN_POS] : lbl_1_rodata_1D548[SPIN_NEG];
    }
    return EVT_RET_BLOCK_WEAK;
}

}
