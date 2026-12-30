#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/evt_map.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/os.h>
#include <evt_cmd.h>

extern "C" {

EffEntry * fn_8024B1E8(s32 type);
void fn_8024B2E4(EffEntry * effect, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
void fn_80090504(const char * name, Vec3 * minOut, Vec3 * maxOut);
s32 fn_80247EDC(EvtEntry * script, bool isFirstCall);
void fn_80247F8C(MapMaterialContext * context);
s32 fn_80248074(EvtEntry * script, bool isFirstCall);

struct MapMaterialContext
{
/* 0x00 */ MapObj * obj;
/* 0x04 */ u8 unknown_0x04[0xc];
/* 0x10 */ s32 stage;
/* 0x14 */ u8 unknown_0x14[0xc];
};
SIZE_ASSERT(MapMaterialContext, 0x20)

typedef struct
{
/* 0x00 */ u16 flags;
/* 0x02 */ u8 unknown_0x02[2];
/* 0x04 */ const char * groupName;
/* 0x08 */ u8 unknown_0x08[0x14];
} SearchRecordData;
SIZE_ASSERT(SearchRecordData, 0x1c)

void fn_80247098(const SearchRecordData * data);

typedef struct
{
/* 0x0 */ EffEntry * effects[3];
/* 0xC */ GXColor colour;
} MapFadeWork;
SIZE_ASSERT(MapFadeWork, 0x10)

BOOL fn_80247160();
void fn_80247E98();
void fn_80241358();
void fn_8024136C();
s32 fn_80247F58(EvtEntry * script, bool isFirstCall);
s32 fn_80248594(EvtEntry * script, bool isFirstCall);
s32 fn_802485B8(EvtEntry * script, bool isFirstCall);

s32 fn_80247EDC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const SearchRecordData * data = (const SearchRecordData *) evtGetValue(script, args[0]);
    s32 count = evtGetValue(script, args[1]);
    for (s32 i = 0; i < count; i++, data++)
        fn_80247098(data);
    return EVT_RET_CONTINUE;
}

s32 fn_80247F58(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    return fn_80247160() ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

void fn_80247F8C(MapMaterialContext * context)
{
    s32 stage = context->stage;
    GXSetTevOrder((GXTevStageID) stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorOp((GXTevStageID) stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true,
                    GX_TEVPREV);
    GXSetTevAlphaOp((GXTevStageID) stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true,
                    GX_TEVPREV);
    GXSetTevColorIn((GXTevStageID) stage, GX_CC_CPREV, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C1);
    GXSetTevAlphaIn((GXTevStageID) stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO,
                    GX_CA_APREV);
    GXSetTevColor(GX_TEVREG1, context->obj->colour);
    context->stage = stage + 1;
}

s32 fn_80248074(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    MapObj * obj = mapGetMapObj(name);
    if (obj == NULL)
        return EVT_RET_CONTINUE;

    MapFadeWork * work;
    if (isFirstCall)
    {
        work = (MapFadeWork *) __memAlloc(HEAP_MAP, sizeof(MapFadeWork));
        script->tempS[2] = (s32) work;
        memset(work, 0, sizeof(MapFadeWork));
        script->tempS[0] = 0;
        script->startTime = script->lifetime;
        work->colour = (GXColor) {255, 255, 255, 255};
        obj->materialCallback = fn_80247F8C;
        func_800ee290(obj->firstChild, fn_80247F8C);
        mapGrpFlagOff(false, name, 0x80);

        CamEntry * cam = camGetPtr(CAM_ID_3D);
        Vec3 min, max, centre;
        Vec3 view = *(const Vec3 *) cam->viewMtx[2];
        fn_80090504(name, &min, &max);
        Vec3 size;
        size.x = fabsf(min.x - max.x);
        size.y = fabsf(min.y - max.y);
        size.z = fabsf(min.z - max.z);
        for (s32 i = 0; i < 3; i++)
        {
            work->effects[i] = fn_8024B1E8(0);
            PSVECAdd(&min, &max, &centre);
            PSVECScale(&centre, &centre, 0.5f);
            // On this map, the effect takes the Z extent before the X extent.
            if (strcmp(gp->mapName, "he1_01") == 0)
                fn_8024B2E4(work->effects[i], centre.x + view.x * size.x / 2.0f,
                            min.y + view.y * size.y / 2.0f, centre.z + view.z * size.z / 2.0f,
                            size.z, size.y, size.x);
            else
                fn_8024B2E4(work->effects[i], centre.x + view.x * size.x / 2.0f,
                            min.y + view.y * size.y / 2.0f, centre.z + view.z * size.z / 2.0f,
                            size.x, size.y, size.z);
        }
    }

    work = (MapFadeWork *) script->tempS[2];
    camGetPtr(CAM_ID_2D)->flag |= 0x4000;
    switch (script->tempS[0])
    {
        case 0:
        {
            s32 elapsed = (s32) OSTicksToMilliseconds(script->lifetime - script->startTime);
            if (elapsed < 600)
            {
                work->colour.r = work->colour.g = work->colour.b =
                    (u8) intplGetValue(11, 0.0f, 255.0f, elapsed, 600);
                work->colour.a = 255;
            }
            else
            {
                work->colour = (GXColor) {255, 255, 255, 255};
                script->startTime = script->lifetime;
                script->tempS[0]++;
            }
            mapGrpSetColor(name, work->colour);
            mapGrpFlagOff(false, name, 0x2000);
            break;
        }
        case 1:
            script->startTime = script->lifetime;
            script->tempS[0]++;
            break;
        case 2:
        {
            s32 elapsed = (s32) OSTicksToMilliseconds(script->lifetime - script->startTime);
            if (elapsed < 1500)
            {
                work->colour.r = work->colour.g = work->colour.b =
                    (u8) intplGetValue(11, 255.0f, 0.0f, elapsed, 1500);
                work->colour.a = 255;
            }
            else
            {
                obj->materialCallback = NULL;
                func_800ee290(obj->firstChild, NULL);
                mapGrpFlagOn(false, name, 0x80);
                for (s32 i = 0; i < 3; i++)
                    effSoftDelete(work->effects[i]);
                mapGrpSetColor(name, (GXColor) {255, 255, 255, 255});
                mapGrpFlagOff(false, name, 0x2000);
                __memFree(HEAP_MAP, work);
                camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
                return EVT_RET_CONTINUE;
            }
            mapGrpSetColor(name, work->colour);
            mapGrpFlagOff(false, name, 0x2000);
            break;
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80248594(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_80247E98();
    return EVT_RET_CONTINUE;
}

s32 fn_802485B8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    if (evtGetValue(script, args[0]))
        fn_8024136C();
    else
        fn_80241358();
    return EVT_RET_CONTINUE;
}

}
