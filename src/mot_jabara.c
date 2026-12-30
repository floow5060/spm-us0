/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/hitdrv.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_sbr.h>
#include <spm/memory.h>
#include <spm/mario.h>

extern "C" {

void fn_80172CB4();
void fn_801712D8(BOOL enable);

typedef struct
{
    u32 flags;
    u8 unknown_0x4[0x24 - 4];
    s32 sfxIds[2];
} JabaraWork;
SIZE_ASSERT(JabaraWork, 0x2c)

static inline JabaraWork * getJabaraWork()
{
    return (JabaraWork *) marioGetPtr()->motTempPtr[3];
}

static inline void restoreJabaraDisplay()
{
    MarioWork * mp = marioGetPtr();
    mp->pivotPoint = (Vec3) {0};
    mp->modelTranslation = (Vec3) {0};
    mp->axisRotation = (Vec3) {0};
    mp->hitboxWidth = marioGetHitboxWidth();
    mp->hitboxHeight = fn_801311A8();
    marioAdjustMoveDir();
    mp->dispFlags &= ~4;
    mp->dispFlags &= ~0x100;
}

s32 fn_8017123C();
bool fn_80172C60();

s32 fn_8017123C()
{
    s32 state = 5;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_JABARA)
        state = 0;
    else if (mp->subMotionId == 20)
        state = 1;
    else if (mp->subMotionId >= 40 && mp->subMotionId <= 43)
        state = 2;
    else if (mp->subMotionId >= 50 && mp->subMotionId <= 52)
        state = 3;
    else if (mp->subMotionId >= 30 && mp->subMotionId <= 31)
        state = 4;
    return state;
}

void fn_801712D8(BOOL enable)
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_JABARA && !(mp->trigFlags & 1) && getJabaraWork() != NULL)
    {
        if (enable)
            getJabaraWork()->flags |= 4;
        else
            getJabaraWork()->flags &= ~4;
    }
}

// NOT_DECOMPILED fn_80171360

bool fn_80172C60()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_JABARA)
        return false;
    if (mp->subMotionId >= 40 && mp->subMotionId < 50)
        return true;
    return false;
}

void fn_80172CB4()
{
    MarioWork * mp = marioGetPtr();
    bool jabara = false;
    restoreJabaraDisplay();
    if (getJabaraWork() != NULL && (getJabaraWork()->flags & 2) &&
        mp->hitObjRide != NULL && !(hitGetAttr(mp->hitObjRide) & 0x2006))
        jabara = true;

    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
        marioChgMot(MOT_SPACE_SWIM);
    else if (jabara)
        marioChgMot(MOT_JABARA);
    else if (mp->xzSpeedFactor <= 0.0f)
        marioChgMotSub(MOT_STAY, 0);
    else
        marioChgMotSub(MOT_WALK, 0);

    if (getJabaraWork() != NULL)
    {
        mp = marioGetPtr();
        __memFree(HEAP_MAP, mp->motTempPtr[3]);
        marioGetPtr()->motTempPtr[3] = NULL;
    }
}

// NOT_DECOMPILED fn_80172E5C

}
