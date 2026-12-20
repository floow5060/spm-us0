#pragma once

#include <common.h>
#include <evt_cmd.h>
#include <spm/mapdrv.h>

CPP_WRAPPER(spm::evt_map)

USING(spm::mapdrv::MapObj)
USING(spm::mapdrv::MapMaterialCallback)

// evt_mapobj_trans(const char * name, f32 x, f32 y, f32 z)
EVT_DECLARE_USER_FUNC(evt_mapobj_trans, 4)

EVT_DECLARE_USER_FUNC(evt_mapobj_rotate, 4)
EVT_DECLARE_USER_FUNC(evt_mapobj_scale, 4)
EVT_DECLARE_USER_FUNC(evt_map_set_fog, 7)
EVT_DECLARE_USER_FUNC(evt_map_fog_onoff, 1)
EVT_DECLARE_USER_FUNC(evt_map_set_blend, 5)
EVT_DECLARE_USER_FUNC(evt_map_blend_off, 1)
EVT_DECLARE_USER_FUNC(func_800edab4, 4)

// evt_mapobj_color(s32 group, const char * name, u8 r, u8 g, u8 b, u8 a)
EVT_DECLARE_USER_FUNC(evt_mapobj_color, 6)

EVT_DECLARE_USER_FUNC(evt_map_playanim, 3)

EVT_DECLARE_USER_FUNC(func_800edca8, 1)

// Outputs completion and remaining time truncated to an integer.
EVT_DECLARE_USER_FUNC(evt_map_checkanim, 3)

EVT_DECLARE_USER_FUNC(func_800edd50, 2)
EVT_DECLARE_USER_FUNC(func_800eddb4, 2)
EVT_DECLARE_USER_FUNC(evt_map_set_playrate, 2)
EVT_DECLARE_USER_FUNC(func_800ede70, 2)
EVT_DECLARE_USER_FUNC(func_800edec8, 2)

// evt_mapobj_flag_onoff(s32 group, bool on, const char * name, u32 mask)
EVT_DECLARE_USER_FUNC(evt_mapobj_flag_onoff, 4)

// evt_mapobj_flag4_onoff(s32 group, bool on, const char * name, u32 mask)
EVT_DECLARE_USER_FUNC(evt_mapobj_flag4_onoff, 4)

EVT_DECLARE_USER_FUNC(func_800ee0b4, 3)
EVT_DECLARE_USER_FUNC(func_800ee13c, 3)

// evt_mapobj_get_position(const char * name, f32& x, f32& y, f32& z)
EVT_DECLARE_USER_FUNC(evt_mapobj_get_position, 4)

void func_800ee290(MapObj * obj, MapMaterialCallback * callback);
EVT_DECLARE_USER_FUNC(func_800ee51c, 1)

EVT_DECLARE_USER_FUNC(evt_mapdisp_onoff, 1)

void func_800ee59c(MapObj * obj, s32 mode, bool isRoot);
EVT_DECLARE_USER_FUNC(evt_mapobj_blendmode, 3)
void func_800ee9f4(MapObj * obj, s32 value, bool isRoot);
EVT_DECLARE_USER_FUNC(func_800eec8c, 3)
UNKNOWN_FUNCTION(func_800eee68)
EVT_DECLARE_USER_FUNC(evt_map_spawn_ladder, 8)

CPP_WRAPPER_END()
