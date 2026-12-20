#pragma once

#include <common.h>
#include <evt_cmd.h>

CPP_WRAPPER(spm::evt_guide)

EVT_DECLARE_USER_FUNC(evt_guide_set_pos, 3)
EVT_DECLARE_USER_FUNC(evt_guide_get_pos, 3)
UNKNOWN_FUNCTION(func_800e9ce8)
UNKNOWN_FUNCTION(func_800e9da4)
UNKNOWN_FUNCTION(func_800e9ddc)
UNKNOWN_FUNCTION(func_800e9e14)
UNKNOWN_FUNCTION(func_800e9ff8)
UNKNOWN_FUNCTION(func_800ea05c)
UNKNOWN_FUNCTION(func_800ea0a8)
UNKNOWN_FUNCTION(func_800ea25c)
UNKNOWN_FUNCTION(func_800ea3ec)
UNKNOWN_FUNCTION(func_800ea584)
UNKNOWN_FUNCTION(func_800ea718)
UNKNOWN_FUNCTION(func_800ea748)
EVT_DECLARE_USER_FUNC(evt_guide_enter_run_mode_1, 0)
EVT_DECLARE_USER_FUNC(evt_guide_enter_runmode_2, 0)
UNKNOWN_FUNCTION(func_800ea7e8)
UNKNOWN_FUNCTION(func_800ea858)

// evt_guide_flag2_onoff(bool onoff, u32 flags)
EVT_DECLARE_USER_FUNC(evt_guide_flag2_onoff, 2)

// evt_guide_flag0_onoff(bool onoff, u32 flags)
EVT_DECLARE_USER_FUNC(evt_guide_flag0_onoff, 2)

// evt_guide_check_flag0(u32 flags, bool &ret)
EVT_DECLARE_USER_FUNC(evt_guide_check_flag0, 2)

UNKNOWN_FUNCTION(func_800ea9f4)
EVT_DECLARE_USER_FUNC(evt_guide_get_can_search, 1)
UNKNOWN_FUNCTION(func_800eaadc)

EVT_DECLARE_USER_FUNC(fn_800E9B7C, 3)
EVT_DECLARE_USER_FUNC(fn_800E9C38, 0)
EVT_DECLARE_USER_FUNC(fn_800E9C70, 0)
EVT_DECLARE_USER_FUNC(fn_800E9CA8, 2)
EVT_DECLARE_USER_FUNC(fn_800E9E8C, 1)
EVT_DECLARE_USER_FUNC(fn_800E9EF0, 1)
EVT_DECLARE_USER_FUNC(fn_800EA5AC, 1)
EVT_DECLARE_USER_FUNC(fn_800EA5DC, 0)
EVT_DECLARE_USER_FUNC(fn_800EA67C, 3)
EVT_DECLARE_USER_FUNC(fn_800EA6EC, 0)
EVT_DECLARE_USER_FUNC(fn_800EA888, 1)
EVT_DECLARE_USER_FUNC(fn_800EA970, 1)

// The move commands use X and Z. Fly also accepts Y.
// The final argument is milliseconds for the first form and speed for the second.
EVT_DECLARE_USER_FUNC(evt_guide_move_pos, 3)
EVT_DECLARE_USER_FUNC(evt_guide_move_pos2, 3)
EVT_DECLARE_USER_FUNC(evt_guide_fly_pos, 4)
EVT_DECLARE_USER_FUNC(evt_guide_fly_pos2, 4)

CPP_WRAPPER_END()
