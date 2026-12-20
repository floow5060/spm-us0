#pragma once

#include <common.h>
#include <evt_cmd.h>
#include <spm/hitdrv.h>

CPP_WRAPPER(spm::evt_hit)

USING(spm::hitdrv::HitObj)

EVT_DECLARE_USER_FUNC(func_800eab1c, 4)
EVT_DECLARE_USER_FUNC(func_800eabb8, 4)

// evt_hitobj_onoff(const char * name, s32 group, bool on)
EVT_DECLARE_USER_FUNC(evt_hitobj_onoff, 3)

EVT_DECLARE_USER_FUNC(func_800ead20, 3)
EVT_DECLARE_USER_FUNC(func_800eadec, 2)
void func_800eaed0(HitObj * hit, s32 value);
EVT_DECLARE_USER_FUNC(func_800eb15c, 3)

// evt_hit_bind_mapobj(const char * hit_name, const char * map_name)
EVT_DECLARE_USER_FUNC(evt_hit_bind_mapobj, 2)

// evt_hit_bind_update(const char * hit_name)
EVT_DECLARE_USER_FUNC(evt_hit_bind_update, 1)

// evt_hitobj_get_pos(const char * hit_name, f32 x, f32 y, f32 z)
EVT_DECLARE_USER_FUNC(evt_hitobj_get_pos, 4)

EVT_DECLARE_USER_FUNC(func_800eb5dc, 4)
EVT_DECLARE_USER_FUNC(func_800eb654, 4)

// evt_hitobj_attr_onoff(s32 group, bool on, const char * name, u32 mask)
EVT_DECLARE_USER_FUNC(evt_hitobj_attr_onoff, 4)

EVT_DECLARE_USER_FUNC(func_800eb7f4, 4)
BOOL func_800eb8bc(const char * name, HitObj * hit);
EVT_DECLARE_USER_FUNC(func_800ebd74, 3)

CPP_WRAPPER_END()
