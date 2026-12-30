#include <common.h>
#include <spm/camdrv.h>
#include <spm/eff_sub.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ s16 type; // set, but not used in the functions here
/* 0x0E */ s16 frame;
/* 0x10 */ Vec3 scale;
/* 0x1C */ f32 originX; // these four are only used if boundaryEnabled is set
/* 0x20 */ f32 originZ;
/* 0x24 */ f32 widthX;
/* 0x28 */ f32 widthZ;
} MapWaterWork;
SIZE_ASSERT(MapWaterWork, 0x2c)

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005F950(bool enable, f32 originX, f32 originZ, f32 widthX, f32 widthZ);
void fn_8005FA44(s32 param_1);
void fn_80060BDC(GXColor * color1, GXColor * color2, f32 y);
bool fn_800610E0(f32 * originX, f32 * originZ, f32 * widthX, f32 * widthZ, f32 x);

// All effects of this kind share these
static GXColor color1;
static GXColor color2;
static bool boundaryEnabled;
static s32 animA;
static s32 animB;
static s32 animC[8];
static s32 animD1;
static s32 animD2;
static s32 animE;
static s32 animF;
static s16 duration;
EffEntry * fn_800948B0(s32 type, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY, f32 scaleZ);
void fn_80094B88(EffEntry * entry);
void fn_80094C70(s32 cameraId, void * param);

static inline void drawWater(MapWaterWork * work, s32 animId, Mtx34 mtx)
{
    fn_8005F714(animId, mtx, (f32) (work->frame - 1));
}

EffEntry * fn_800948B0(s32 type, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY, f32 scaleZ)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "map_water";
    MapWaterWork * work = (MapWaterWork *) __memAlloc(HEAP_EFFECT, sizeof(MapWaterWork));
    entry->userWork = work;
    entry->mainFunc = fn_80094B88;
    entry->flags |= 2;
    work->type = (s16) type;
    work->scale.x = scaleX;
    work->scale.y = scaleY;
    work->scale.z = scaleZ;
    animA = fn_8005FB4C("map_water", "A");
    animB = fn_8005FB4C("map_water", "B");
    animC[0] = fn_8005FB4C("map_water", "C1");
    animC[1] = fn_8005FB4C("map_water", "C2");
    animC[2] = fn_8005FB4C("map_water", "C3");
    animC[3] = fn_8005FB4C("map_water", "C4");
    animC[4] = fn_8005FB4C("map_water", "C5");
    animC[5] = fn_8005FB4C("map_water", "C6");
    animC[6] = fn_8005FB4C("map_water", "C7");
    animC[7] = fn_8005FB4C("map_water", "C8");
    animD1 = fn_8005FB4C("map_water", "D1");
    animD2 = fn_8005FB4C("map_water", "D2");
    animE = fn_8005FB4C("map_water", "E");
    animF = fn_8005FB4C("map_water", "F");
    fn_80060BDC(&color1, &color2, y);
    boundaryEnabled =
        fn_800610E0(&work->originX, &work->originZ, &work->widthX, &work->widthZ, x);
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    duration = (s16) fn_8005FD6C((u32) animA | 0xffff);
    return entry;
}

// NOT_DECOMPILED fn_80094AA4

void fn_80094B88(EffEntry * entry)
{
    MapWaterWork * work = (MapWaterWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > duration)
    {
        effDelete(entry);
        return;
    }
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    s8 mode = (s8) ((gp->mapName[0] == 'm' && gp->mapName[1] == 'a') ? 10 : 13);
    dispEntry(CAM_ID_3D, mode, dispCalcZ(&pos), fn_80094C70, entry);
}

void fn_80094C70(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MapWaterWork * work = (MapWaterWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXScale(move, work->scale.x, work->scale.y, work->scale.z);
    PSMTXConcat(mtx, move, mtx);

    effSubSetColorOverride(true, color1, color2);
    if (boundaryEnabled)
        fn_8005F950(true, work->originX, work->originZ, work->widthX, work->widthZ);
    fn_8005FA44(1);
    drawWater(work, animA, mtx);
    drawWater(work, animB, mtx);
    fn_8005FA44(2);
    drawWater(work, animA, mtx);
    drawWater(work, animB, mtx);
    fn_8005FA44(0);
    drawWater(work, animC[1], mtx);
    drawWater(work, animC[2], mtx);
    drawWater(work, animC[3], mtx);
    fn_8005FA44(-1);
    drawWater(work, animE, mtx);
    fn_8005FA44(2);
    drawWater(work, animD2, mtx);
    drawWater(work, animD1, mtx);
    fn_8005FA44(0);
    drawWater(work, animF, mtx);
    drawWater(work, animC[0], mtx);
    drawWater(work, animC[4], mtx);
    fn_8005FA44(0);
    drawWater(work, animC[5], mtx);
    drawWater(work, animC[6], mtx);
    drawWater(work, animC[7], mtx);
    fn_8005FA44(-1);
    effSubSetColorOverride(false, (GXColor) {255, 255, 255, 255}, (GXColor) {255, 255, 255, 255});
    if (boundaryEnabled)
        fn_8005F950(false, 0.0f, 0.0f, 0.0f, 0.0f);
}

}
