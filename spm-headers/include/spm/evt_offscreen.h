#pragma once

#include <common.h>
#include <evt_cmd.h>

CPP_WRAPPER(spm::evt_offscreen)

EVT_DECLARE_USER_FUNC(evt_offscreen_entry, 1)
EVT_DECLARE_USER_FUNC(evt_offscreen_delete, 1)
EVT_DECLARE_USER_FUNC(evt_offscreen_get_boundingbox2, 5)

CPP_WRAPPER_END()
