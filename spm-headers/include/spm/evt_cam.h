#pragma once

#include <common.h>
#include <evt_cmd.h>

CPP_WRAPPER(spm::evt_cam)

EVT_DECLARE_USER_FUNC(evt_cam_flag_onoff, 3)
EVT_DECLARE_USER_FUNC(evt_cam_get_target, 4)
EVT_DECLARE_USER_FUNC(evt_cam_get_pos, 4)
EVT_DECLARE_USER_FUNC(evt_cam_shake, 6)

// Projection type, cam pos x/y/z, cam target x/y/z, duration, dest cam id
// Leave XYZ coords as EVT_NULLPTR to not change them
EVT_DECLARE_USER_FUNC(evt_cam3d_evt_zoom_in, 9)
EVT_UNKNOWN_USER_FUNC(func_800e01f8)
EVT_DECLARE_USER_FUNC(func_800e02bc, 4)
EVT_DECLARE_USER_FUNC(evt_cam_zoom_to_coords, 2)
EVT_DECLARE_USER_FUNC(evt_cam_look_at_door, 2)
EVT_DECLARE_USER_FUNC(func_800e0720, 2)
EVT_DECLARE_USER_FUNC(func_800e07bc, 3)
EVT_DECLARE_USER_FUNC(func_800e0890, 2)
EVT_UNKNOWN_USER_FUNC(func_800e08f8)
EVT_DECLARE_USER_FUNC(func_800e092c, 0)
EVT_DECLARE_USER_FUNC(evt_cam_check_dimension, 2)
EVT_DECLARE_USER_FUNC(func_800e0a14, 1)
EVT_UNKNOWN_USER_FUNC(func_800e0a84)
EVT_UNKNOWN_USER_FUNC(func_800e0b58)
EVT_UNKNOWN_USER_FUNC(func_800e0b8c)
EVT_DECLARE_USER_FUNC(func_800e0bbc, 2)
EVT_DECLARE_USER_FUNC(func_800e0c40, 0)

EVT_DECLARE(lbl_80439f10)


EVT_DECLARE_USER_FUNC(evt_cam_get_at, 4)
EVT_DECLARE_USER_FUNC(fn_800E03C8, 0)
EVT_DECLARE_USER_FUNC(fn_800E0AC8, 0)
EVT_DECLARE_USER_FUNC(fn_800E0D28, 0)
EVT_DECLARE_USER_FUNC(fn_800E0D5C, 1)

CPP_WRAPPER_END()
