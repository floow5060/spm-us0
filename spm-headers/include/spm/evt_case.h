#pragma once

#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

CPP_WRAPPER(spm::evt_case)

USING(evtmgr::EvtScriptCode)

// evt_run_case_evt(int caseType, int unk, const char * a2Name, const char * a3Name, EvtScriptCode * script, unk)
EVT_DECLARE_USER_FUNC(evt_run_case_evt, 6)

s32 evtRunCaseEntry(s32 caseType, s32 setFlag, const char * name, const char * name2,
                    const EvtScriptCode * event, s32 * lw);

EVT_DECLARE_USER_FUNC(evt_exit_case_evt, 0)

EVT_DECLARE_USER_FUNC(evt_del_case_evt, 2)

EVT_DECLARE_USER_FUNC(evt_set_case_wrk, 3)
UNKNOWN_FUNCTION(func_800e0f30)
UNKNOWN_FUNCTION(func_800e0f70)


EVT_DECLARE_USER_FUNC(fn_800E10F8, 1)
EVT_DECLARE_USER_FUNC(fn_800E1138, 1)

CPP_WRAPPER_END()
