#pragma once

#include <common.h>
#include <spm/hitdrv.h>
#include <wii/gx.h>

CPP_WRAPPER(spm::shadowdrv)

USING(spm::hitdrv::HitCheckQuery)
USING(spm::hitdrv::HitObj)
USING(wii::gx::GXColor)

struct ShadowPass;

void shadowInit();
void shadowMain();
void shadowDisp(s32 cameraId, void * param);
UNKNOWN_FUNCTION(shadowCharShadowInit)
void polygonInit();
UNKNOWN_FUNCTION(textureInit)
BOOL _filter(HitCheckQuery * query, HitObj * hit);
UNKNOWN_FUNCTION(shadowCharShadowDisp_Collision)
void shadowCharShadowDisp_Projection(s32 cameraId, void * param);
void shadowCharShadowDisp_Polygon(s32 cameraId, void * param);
void shadowCharShadowDisp_Texture(s32 cameraId, void * param);
UNKNOWN_FUNCTION(cylinder)
UNKNOWN_FUNCTION(cylinderShadowDraw)
s32 shadowEntry(f32 x, f32 y, f32 z, f32 size);
s32 shadowEntryMode(f32 x, f32 y, f32 z, f32 size, u8 mode);
UNKNOWN_FUNCTION(shadowSetType)
UNKNOWN_FUNCTION(func_800375e4)
UNKNOWN_FUNCTION(func_800375fc)
UNKNOWN_FUNCTION(func_8003763c)
UNKNOWN_FUNCTION(func_8003765c)
UNKNOWN_FUNCTION(shadowSetVolumeDecay)
UNKNOWN_FUNCTION(shadowSetSize)
void shadowSetCollision(s32 id, BOOL enabled);
UNKNOWN_FUNCTION(shadowFlagOff)
UNKNOWN_FUNCTION(shadowGetCharShadowTexObj)
UNKNOWN_FUNCTION(shadowGetCharShadowProjTexMtx)
UNKNOWN_FUNCTION(shadowGetCharShadowColor)
UNKNOWN_FUNCTION(shadowGetCharShadowProjection)
UNKNOWN_FUNCTION(shadowGetRamp8TexObj)
UNKNOWN_FUNCTION(shadowGetRamp16TexObj)
UNKNOWN_FUNCTION(shadowDepthShadowDrawCountUp)
UNKNOWN_FUNCTION(shadowGetDepthShadowTexObj)
UNKNOWN_FUNCTION(shadowGetDepthShadowDepthMtx)
UNKNOWN_FUNCTION(shadowGetDepthShadowProjTexMtx)
GXColor shadowGetDepthShadowColor();
UNKNOWN_FUNCTION(shadowGetDepthShadowConfig)
UNKNOWN_FUNCTION(shadowProjShadowDrawCountUp)
UNKNOWN_FUNCTION(shadowGetProjShadowTexObj)
UNKNOWN_FUNCTION(shadowGetProjShadowProjTexMtx)
UNKNOWN_FUNCTION(shadowGetProjShadowColor)
UNKNOWN_FUNCTION(shadowGetProjShadowConfig)
UNKNOWN_FUNCTION(func_800378c8)
void projShadowEnd(s32 cameraId, struct ShadowPass * pass);
void depthShadowEnd(s32 cameraId, struct ShadowPass * pass);

CPP_WRAPPER_END()
