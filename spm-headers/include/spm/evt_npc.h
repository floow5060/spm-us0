#pragma once

#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/npcdrv.h>

CPP_WRAPPER(spm::evt_npc)

USING(spm::npcdrv::NPCEntry)
USING(spm::npcdrv::NPCPart)
USING(spm::npcdrv::NPCAnim)
USING(spm::evtmgr::EvtEntry)

f32 _intplGetFloat(s32 mode, f32 t);

NPCEntry * evtNpcNameToPtr_NoAssert(EvtEntry* evtEntry, const char * name);
NPCEntry * evtNpcNameToPtr(EvtEntry * entry, const char * name);

// evt_npc_get_position(const char * name, f32& x, f32& y, f32& z)
EVT_DECLARE_USER_FUNC(evt_npc_get_position, 4)

// evt_npc_set_position(const char * instanceName, f32 x, f32 y, f32 z)
EVT_DECLARE_USER_FUNC(evt_npc_set_position, 4)

EVT_DECLARE_USER_FUNC(func_800fe338, 5)
EVT_DECLARE_USER_FUNC(func_800fe404, 5)
EVT_DECLARE_USER_FUNC(func_800fe4e8, 5)
EVT_DECLARE_USER_FUNC(evt_npc_get_rotation, 4)
EVT_DECLARE_USER_FUNC(evt_npc_rotate, 4)
EVT_DECLARE_USER_FUNC(func_800fe760, 5)
EVT_DECLARE_USER_FUNC(func_800fe82c, 5)
EVT_DECLARE_USER_FUNC(func_800fe92c, 4)
EVT_DECLARE_USER_FUNC(func_800fea70, 5)
EVT_DECLARE_USER_FUNC(func_800feb54, 4)
EVT_DECLARE_USER_FUNC(func_800fec04, 4)
EVT_DECLARE_USER_FUNC(func_800fecd0, 5)
EVT_DECLARE_USER_FUNC(func_800fed9c, 5)
EVT_DECLARE_USER_FUNC(func_800fee80, 4)

// evt_npc_set_scale(const char * instanceName, f32 x, f32 y, f32 z)
EVT_DECLARE_USER_FUNC(evt_npc_set_scale, 4)

EVT_DECLARE_USER_FUNC(func_800feffc, 4)
EVT_DECLARE_USER_FUNC(func_800ff100, 4)
EVT_DECLARE_USER_FUNC(func_800ff1cc, 5)
EVT_DECLARE_USER_FUNC(func_800ff2a8, 5)
EVT_DECLARE_USER_FUNC(func_800ff3ec, 3)

EVT_DECLARE_USER_FUNC(evt_npc_set_color, 5)
EVT_DECLARE_USER_FUNC(evt_npc_set_part_color, 6)
EVT_DECLARE_USER_FUNC(evt_npc_set_all_part_color, 5)
EVT_DECLARE_USER_FUNC(func_800ff86c, 4)
EVT_DECLARE_USER_FUNC(func_800ff8f8, 4)
UNKNOWN_FUNCTION(func_800ff9a4)
UNKNOWN_FUNCTION(func_800ffab4)
EVT_DECLARE_USER_FUNC(evt_npc_walk_to, 8)

// evt_npc_jump_to(const char * name, f32 destX, f32 destY, f32 destZ, f32 height, s32 length)
EVT_DECLARE_USER_FUNC(evt_npc_jump_to, 6)

EVT_DECLARE_USER_FUNC(evt_npc_arc_to, 10)

// As above for one part, with a part id after the name and no sound argument.
EVT_DECLARE_USER_FUNC(fn_8010044C, 10)

UNKNOWN_FUNCTION(func_80100df8)
UNKNOWN_FUNCTION(func_80101328)
UNKNOWN_FUNCTION(func_8010144c)
UNKNOWN_FUNCTION(func_8010159c)
UNKNOWN_FUNCTION(func_801017b8)
UNKNOWN_FUNCTION(func_80101e60)
UNKNOWN_FUNCTION(func_80101f48)
UNKNOWN_FUNCTION(func_80102424)
EVT_DECLARE_USER_FUNC(evt_npc_glide_to, 10)

// Mode, two pairs of name/part or coordinates, and a direction or angle output.
EVT_DECLARE_USER_FUNC(fn_801051FC, 6)
EVT_DECLARE_USER_FUNC(fn_80105050, 3)
EVT_DECLARE_USER_FUNC(fn_8010573C, 5)
EVT_DECLARE_USER_FUNC(fn_801068C4, 1)
EVT_DECLARE_USER_FUNC(fn_80106918, 2)
EVT_DECLARE_USER_FUNC(fn_80107364, 1)
EVT_DECLARE_USER_FUNC(fn_801073B0, 1)
EVT_DECLARE_USER_FUNC(fn_80107460, 2)
EVT_DECLARE_USER_FUNC(fn_80107910, 3)

// evt_npc_restart_evt_id(const char * name)
EVT_DECLARE_USER_FUNC(evt_npc_restart_evt_id, 1)

EVT_DECLARE_USER_FUNC(evt_npc_get_hp, 2)
EVT_DECLARE_USER_FUNC(evt_npc_get_max_hp, 2)
EVT_DECLARE_USER_FUNC(evt_npc_set_hp, 2)

// evt_npc_delete(const char * name)
EVT_DECLARE_USER_FUNC(evt_npc_delete, 1)

//(s32 tribeId, int)
EVT_DECLARE_USER_FUNC(evt_npc_stats_set_up, 2)

// evt_npc_entry(const char * instanceName, const char * animPoseName, s32 instanceId)
EVT_DECLARE_USER_FUNC(evt_npc_entry, 3)


UNKNOWN_FUNCTION(func_80102fe4)
EVT_DECLARE_USER_FUNC(evt_npc_add_flip_part, 1)
EVT_DECLARE_USER_FUNC(evt_npc_set_anim, 3)
EVT_DECLARE_USER_FUNC(func_801031a0, 4)
EVT_DECLARE_USER_FUNC(func_80103268, 4)

// evt_npc_get_cur_anim(const char * name, s32 ret)
EVT_DECLARE_USER_FUNC(evt_npc_get_cur_anim, 2)

EVT_DECLARE_USER_FUNC(evt_npc_search_anim_defs, 3)

// evt_npc_wait_anim_end(const char * npcName, s32 flags)
EVT_DECLARE_USER_FUNC(evt_npc_wait_anim_end, 2)

EVT_DECLARE_USER_FUNC(func_80103574, 2)

// evt_npc_flag8_onoff(const char * instanceName, bool on, u32 mask)
EVT_DECLARE_USER_FUNC(evt_npc_flag8_onoff, 3)

EVT_DECLARE_USER_FUNC(evt_npc_flagC_onoff, 3)
EVT_DECLARE_USER_FUNC(evt_npc_flag46C_onoff, 3)
EVT_DECLARE_USER_FUNC(evt_npc_flag10_onoff, 3)
EVT_DECLARE_USER_FUNC(evt_npc_part_flag_onoff, 4)

// evt_npc_animflag_onoff(const char * instanceName, bool on, u32 mask)
EVT_DECLARE_USER_FUNC(evt_npc_animflag_onoff, 3)

EVT_DECLARE_USER_FUNC(func_80103a44, 4)
EVT_DECLARE_USER_FUNC(func_80103b40, 3)
EVT_DECLARE_USER_FUNC(func_80103c24, 4)
EVT_DECLARE_USER_FUNC(func_80103d20, 4)

// evt_npc_set_unitwork(const char * name, s32 idx, s32 ret)
EVT_DECLARE_USER_FUNC(evt_npc_get_unitwork, 3)


// evt_npc_set_unitwork(const char * name, s32 idx, s32 val)
EVT_DECLARE_USER_FUNC(evt_npc_set_unitwork, 3)

UNKNOWN_FUNCTION(evt_npc_get_partswork)
EVT_UNKNOWN_USER_FUNC(evt_npc_set_partswork)
EVT_DECLARE_USER_FUNC(func_80104174, 4)
EVT_DECLARE_USER_FUNC(func_80104230, 4)
EVT_DECLARE_USER_FUNC(func_80104304, 4)
EVT_DECLARE_USER_FUNC(func_801043c0, 4)
UNKNOWN_FUNCTION(func_80104494)
UNKNOWN_FUNCTION(func_80104508)
UNKNOWN_FUNCTION(func_8010457c)
UNKNOWN_FUNCTION(func_801045ac)
EVT_DECLARE_USER_FUNC(func_801045dc, 2)
EVT_DECLARE_USER_FUNC(func_80104638, 2)

// evt_npc_set_move_mode(const char * name, NPCMoveMode moveMode )
EVT_DECLARE_USER_FUNC(evt_npc_set_move_mode, 2)

EVT_DECLARE_USER_FUNC(evt_npc_get_damage_type, 2)

EVT_DECLARE_USER_FUNC(func_80104750, 2)
EVT_DECLARE_USER_FUNC(func_801047ac, 2)
EVT_DECLARE_USER_FUNC(func_8010480c, 2)
EVT_DECLARE_USER_FUNC(func_8010486c, 2)
EVT_DECLARE_USER_FUNC(func_801048cc, 3)
EVT_DECLARE_USER_FUNC(func_8010495c, 3)
EVT_DECLARE_USER_FUNC(func_801049ec, 1)
EVT_DECLARE_USER_FUNC(func_80104a3c, 1)
EVT_DECLARE_USER_FUNC(func_80104a94, 2)
EVT_DECLARE_USER_FUNC(func_80104af0, 2)
EVT_DECLARE_USER_FUNC(func_80104b4c, 2)
EVT_DECLARE_USER_FUNC(func_80104ba8, 2)
EVT_DECLARE_USER_FUNC(func_80104c10, 3)

// evt_npc_set_property(const char * instanceName, s32 propertyId, s32 value)
EVT_DECLARE_USER_FUNC(evt_npc_set_property, 3)

void modifyPartProperty(NPCPart * part, s32 propertyId, s32 value, f32 valueF);

// evt_npc_get_property(const char * instanceName, s32 propertyId, EvtVar ret)
EVT_DECLARE_USER_FUNC(evt_npc_get_property, 3)

/*
    partId -1 updates all parts
*/
// evt_npc_set_property(const char * instanceName, s32 partId, s32 propertyId, s32 value)
EVT_DECLARE_USER_FUNC(evt_npc_modify_part, 4)

EVT_DECLARE_USER_FUNC(func_80105248, 4)
UNKNOWN_FUNCTION(func_801053b4)
UNKNOWN_FUNCTION(func_80105548)
EVT_DECLARE_USER_FUNC(evt_npc_wait_flip_finished, 1)
EVT_DECLARE_USER_FUNC(evt_npc_finish_flip_instant, 1)
EVT_DECLARE_USER_FUNC(evt_npc_check_3d, 2)
EVT_DECLARE_USER_FUNC(evt_npc_flip_to, 2)
EVT_DECLARE_USER_FUNC(evt_npc_flip, 1)
EVT_DECLARE_USER_FUNC(func_801057cc, 2)
UNKNOWN_FUNCTION(func_80105828)
EVT_DECLARE_USER_FUNC(func_801058c8, 2)

// evt_npc_get_axis_movement_unit(const char * name, s32& ret)
EVT_DECLARE_USER_FUNC(evt_npc_get_axis_movement_unit, 2)

EVT_DECLARE_USER_FUNC(evt_npc_set_axis_movement_unit, 2)
UNKNOWN_FUNCTION(func_80105a30)
EVT_DECLARE_USER_FUNC(func_80105b00, 3)
EVT_UNKNOWN_USER_FUNC(func_80105b94)
UNKNOWN_FUNCTION(func_80105bdc)
UNKNOWN_FUNCTION(func_8010611c)
EVT_DECLARE_USER_FUNC(func_801061c8, 2)
EVT_DECLARE_USER_FUNC(func_80106260, 1)
EVT_DECLARE_USER_FUNC(func_801062b0, 1)
UNKNOWN_FUNCTION(func_80106300)
EVT_DECLARE_USER_FUNC(evt_read_setup_file, 0)

// evt_npc_entry_from_template(s32 instanceIdOverride, s32 templateId, s32 x, s32 y,
//                             s32 z, &s32 instanceId, &char * instanceName)
EVT_DECLARE_USER_FUNC(evt_npc_entry_from_template, 7)

UNKNOWN_FUNCTION(func_80106904)
UNKNOWN_FUNCTION(someEvtNpcTemplateSpawn2)

// evt_npc_spawn_sammer_guy(s32 instanceId, s32 sammerId, f32 x, f32 y, f32 z, EvtVar ret)
EVT_DECLARE_USER_FUNC(evt_npc_spawn_sammer_guy, 6)

EVT_DECLARE_USER_FUNC(func_80106f78, 1)
UNKNOWN_FUNCTION(func_80106ffc)
EVT_DECLARE_USER_FUNC(func_80107044, 2)
EVT_DECLARE_USER_FUNC(func_801070a4, 3)
EVT_DECLARE_USER_FUNC(func_8010712c, 2)
EVT_DECLARE_USER_FUNC(func_80107190, 2)
EVT_DECLARE_USER_FUNC(func_801071f4, 2)
EVT_UNKNOWN_USER_FUNC(func_801072a4)
UNKNOWN_FUNCTION(func_801072f8)
EVT_DECLARE_USER_FUNC(evt_npc_get_coin_drop_count, 2)
EVT_DECLARE_USER_FUNC(evt_npc_get_drop_item_type, 2)

EVT_DECLARE_USER_FUNC(evt_npc_id_to_name, 2)

UNKNOWN_FUNCTION(func_801075b8)
UNKNOWN_FUNCTION(func_80107600)
UNKNOWN_FUNCTION(func_80107648)
UNKNOWN_FUNCTION(evt_npc_get_timer_start)
UNKNOWN_FUNCTION(func_8010781c)
UNKNOWN_FUNCTION(func_80107910)
EVT_DECLARE_USER_FUNC(func_801079f0, 2)
EVT_DECLARE_USER_FUNC(func_80107a5c, 2)
EVT_DECLARE_USER_FUNC(func_80107ac8, 2)
EVT_DECLARE_USER_FUNC(func_80107b34, 1)
EVT_DECLARE_USER_FUNC(func_80107b80, 1)


// evt_npc_set_camid(const char * name, s32 camId)
EVT_DECLARE_USER_FUNC(evt_npc_set_camid, 2)

EVT_DECLARE_USER_FUNC(func_80107c38, 2)
EVT_DECLARE_USER_FUNC(evt_npc_freeze_all, 0)
EVT_DECLARE_USER_FUNC(evt_npc_unfreeze_all, 0)
UNKNOWN_FUNCTION(func_80107d44)
UNKNOWN_FUNCTION(func_80107d90)
EVT_DECLARE_USER_FUNC(func_80107ddc, 2)
UNKNOWN_FUNCTION(func_80107e40)
UNKNOWN_FUNCTION(func_80107ec0)
UNKNOWN_FUNCTION(func_80107f78)
UNKNOWN_FUNCTION(func_80108054)
EVT_DECLARE_USER_FUNC(func_80108194, 2)
UNKNOWN_FUNCTION(func_80108224)
UNKNOWN_FUNCTION(func_801082f0)
EVT_DECLARE_USER_FUNC(func_801083d8, 3)
EVT_DECLARE_USER_FUNC(func_80108440, 6)
UNKNOWN_FUNCTION(func_801084fc)
EVT_DECLARE_USER_FUNC(func_801085e4, 8)
EVT_DECLARE_USER_FUNC(evt_npc_get_active_count, 1)
UNKNOWN_FUNCTION(func_8010874c)
UNKNOWN_FUNCTION(func_801087d8)
UNKNOWN_FUNCTION(func_80108930)
UNKNOWN_FUNCTION(func_801089d0)
EVT_DECLARE_USER_FUNC(evt_npc_wait_axis_movement_unit_end, 1)
UNKNOWN_FUNCTION(func_80108a2c)
UNKNOWN_FUNCTION(func_80108ac0)
UNKNOWN_FUNCTION(func_80108b8c)
UNKNOWN_FUNCTION(func_80108bd4)
UNKNOWN_FUNCTION(func_80108cc0)

// evt_npc_set_part_attack_power(const char * name, npcPartIndex, attackPower)
EVT_DECLARE_USER_FUNC(evt_npc_set_part_attack_power, 3)

EVT_DECLARE_USER_FUNC(func_80108ebc, 4)
EVT_DECLARE_USER_FUNC(func_80108f50, 4)
EVT_DECLARE_USER_FUNC(func_80108fe4, 4)
EVT_DECLARE_USER_FUNC(func_80109078, 2)
EVT_DECLARE_USER_FUNC(func_801090f4, 4)
EVT_DECLARE_USER_FUNC(func_801091e0, 2)
EVT_DECLARE_USER_FUNC(func_80109250, 2)
EVT_DECLARE_USER_FUNC(func_801092c0, 2)
EVT_DECLARE_USER_FUNC(func_80109370, 2)

EVT_DECLARE_USER_FUNC(func_80109434, 2)
UNKNOWN_FUNCTION(func_801094b4)

// evt_npc_set_thoreau_override(const char * name, void *func)
EVT_DECLARE_USER_FUNC(evt_npc_set_thoreau_override, 2)

EVT_DECLARE_USER_FUNC(func_801095b8, 2)
EVT_DECLARE_USER_FUNC(func_80109628, 2)
EVT_DECLARE_USER_FUNC(func_80109698, 4)
void func_801097b0(NPCAnim * anim, s32 type, s32 on, u32 mask);
EVT_DECLARE_USER_FUNC(func_8010982c, 5)
#if defined(SPM_US0)
USING(wii::mtx::Mtx34)
s32 marioLuigiNpcDispCb(void * param, s32 groupIdx, Mtx34 model);
s32 fn_80108FA0(void * param, s32 groupIdx, Mtx34 model);
s32 peachNpcDispCb(void * param, s32 groupIdx, Mtx34 model);
s32 fn_80109130(void * param, s32 groupIdx, Mtx34 model);
s32 fn_80109240(void * param, s32 groupIdx, Mtx34 model);
s32 fn_801092C0(void * param, s32 groupIdx, Mtx34 model);
s32 oChunksNpcDispCb(void * param, s32 groupIdx, Mtx34 model);
#else
UNKNOWN_FUNCTION(marioLuigiNpcDispCb)
UNKNOWN_FUNCTION(func_80109980)
UNKNOWN_FUNCTION(peachNpcDispCb)
UNKNOWN_FUNCTION(func_80109b10)
UNKNOWN_FUNCTION(bowserNpcDispCb)
UNKNOWN_FUNCTION(func_80109ca0)

s32 oChunksNpcDispCb(void *param_1, s32 param_2);
#endif

EVT_DECLARE_USER_FUNC(evt_npc_set_disp_callback, 2)

EVT_DECLARE_USER_FUNC(func_80109e18, 2)
EVT_DECLARE_USER_FUNC(func_80109e94, 2)
EVT_DECLARE_USER_FUNC(func_80109f18, 3)
UNKNOWN_FUNCTION(func_8010a008)
EVT_DECLARE_USER_FUNC(func_8010a060, 2)
EVT_DECLARE_USER_FUNC(func_8010a0e8, 1)
EVT_DECLARE_USER_FUNC(evt_npc_set_unk_shell_sfx, 2)
UNKNOWN_FUNCTION(func_8010a1c4)
UNKNOWN_FUNCTION(func_8010a1e8)
UNKNOWN_FUNCTION(func_8010a298)
EVT_DECLARE_USER_FUNC(evt_npc_try_catch_card, 3)

EVT_DECLARE_USER_FUNC(evt_npc_set_animpose_disp_callback, 3)

// evt_npc_wait_for(const char * name, s32 timeInMiliseconds)
EVT_DECLARE_USER_FUNC(evt_npc_wait_for, 2)

UNKNOWN_FUNCTION(func_8010a4ec)
UNKNOWN_FUNCTION(func_8010a5ec)
UNKNOWN_FUNCTION(func_8010a788)
UNKNOWN_FUNCTION(func_8010a808)

// evt_npc_teleport_effect(bool appearDisappear, const char * instanceName)
EVT_DECLARE_USER_FUNC(evt_npc_teleport_effect, 2)

EVT_DECLARE_USER_FUNC(func_8010aadc, 2)
EVT_DECLARE_USER_FUNC(func_8010ab58, 2)
EVT_DECLARE_USER_FUNC(func_8010abd4, 2)
UNKNOWN_FUNCTION(func_8010ac50)
UNKNOWN_FUNCTION(func_8010b550)
UNKNOWN_FUNCTION(func_8010bc44)
UNKNOWN_FUNCTION(func_8010bcf0)

// evt_npc_agb_async takes an animation pose name and a second argument of unknown type.
EVT_DECLARE_USER_FUNC(evt_npc_agb_async, 2)

// evt_npc_tribe_agb_async(s32 tribeId)
EVT_DECLARE_USER_FUNC(evt_npc_tribe_agb_async, 1)

UNKNOWN_FUNCTION(func_8010bf5c)
EVT_DECLARE_USER_FUNC(func_8010bfa8, 2)
UNKNOWN_FUNCTION(evt_npc_handle_hit_xp)
UNKNOWN_FUNCTION(func_8010c088)
UNKNOWN_FUNCTION(func_8010c110)
EVT_DECLARE_USER_FUNC(func_8010c16c, 2)
EVT_DECLARE_USER_FUNC(func_8010c1e8, 2)
EVT_DECLARE_USER_FUNC(func_8010c264, 2)
EVT_DECLARE_USER_FUNC(func_8010c2e0, 2)
UNKNOWN_FUNCTION(func_8010c35c)
UNKNOWN_FUNCTION(func_8010c3e8)
UNKNOWN_FUNCTION(func_8010c440)
UNKNOWN_FUNCTION(func_8010bf5c)
EVT_DECLARE_USER_FUNC(func_8010bfa8, 2)
UNKNOWN_FUNCTION(evt_npc_handle_hit_xp)
UNKNOWN_FUNCTION(func_8010c088)
UNKNOWN_FUNCTION(func_8010c110)
EVT_DECLARE_USER_FUNC(func_8010c16c, 2)
EVT_DECLARE_USER_FUNC(func_8010c1e8, 2)
EVT_DECLARE_USER_FUNC(func_8010c264, 2)
EVT_DECLARE_USER_FUNC(func_8010c2e0, 2)
UNKNOWN_FUNCTION(func_8010c35c)
UNKNOWN_FUNCTION(func_8010c3e8)
UNKNOWN_FUNCTION(func_8010c440)
EVT_UNKNOWN_USER_FUNC(func_801f0d30)
EVT_UNKNOWN_USER_FUNC(func_801f1880)
EVT_UNKNOWN_USER_FUNC(func_801f2344)
EVT_UNKNOWN_USER_FUNC(func_801f2af8)
EVT_UNKNOWN_USER_FUNC(func_801f2664)

// evt_npc_sammer_display_count(s32 count)
EVT_DECLARE_USER_FUNC(evt_npc_sammer_display_count, 1)

EVT_DECLARE_USER_FUNC(func_80109548, 2)
EVT_DECLARE_USER_FUNC(fn_801081AC, 1)

EVT_DECLARE_USER_FUNC(fn_801051B4, 1)
EVT_DECLARE_USER_FUNC(fn_80108A00, 1)

EVT_DECLARE_USER_FUNC(fn_801063D4, 6)

EVT_DECLARE_USER_FUNC(fn_800FEFF8, 3)
EVT_DECLARE_USER_FUNC(fn_800FF108, 4)
EVT_DECLARE_USER_FUNC(fn_80101A44, 5)
EVT_DECLARE_USER_FUNC(fn_80109E28, 4)
EVT_DECLARE_USER_FUNC(fn_8010B310, 2)

EVT_DECLARE_USER_FUNC(fn_801074E0, 2)
EVT_DECLARE_USER_FUNC(fn_80107598, 3)
EVT_DECLARE_USER_FUNC(fn_80107674, 4)
EVT_DECLARE_USER_FUNC(fn_80107844, 3)

EVT_DECLARE_USER_FUNC(fn_801080E0, 2)
EVT_DECLARE_USER_FUNC(fn_80109B0C, 2)

EVT_DECLARE_USER_FUNC(fn_80100E0C, 8)
EVT_DECLARE_USER_FUNC(fn_80101568, 8)
EVT_DECLARE_USER_FUNC(fn_801077B4, 2)
EVT_DECLARE_USER_FUNC(fn_80107D6C, 2)
EVT_DECLARE_USER_FUNC(fn_80107DF8, 6)
EVT_DECLARE_USER_FUNC(fn_80107F50, 3)
EVT_DECLARE_USER_FUNC(fn_80107FF0, 1)
EVT_DECLARE_USER_FUNC(fn_8010A270, 6)
EVT_DECLARE_USER_FUNC(fn_8010AB70, 10)

CPP_WRAPPER_END()
