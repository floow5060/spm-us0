// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/panel.h>
#include <spm/system.h>
#include <spm/camdrv.h>
#include <spm/spmario_snd.h>
#include <msl/math.h>

extern "C" {

EffEntry * fn_800B7874(s32 type, f32 x, f32 y, f32 z);
EffEntry * fn_800A67BC(s32 type, f32 x, f32 y, f32 z, f32 scale);

s32 fn_1_577B0(EvtEntry * script, bool isFirstCall);

s32 fn_1_577B0(EvtEntry * script, bool isFirstCall)
{
    PanelBonus * bonus = (PanelBonus *) script->tempU[0];
    if (lbl_1_bss_E8C == NULL)
        return EVT_RET_CONTINUE;

    if (isFirstCall)
    {
        script->tempF[1] = lbl_1_rodata_48BB8[PANEL_ZERO];
        script->tempF[2] = lbl_1_rodata_48BB8[PANEL_ZERO];
        bonus->position.z = lbl_1_rodata_48BB8[65];
        bonus->start.x = bonus->position.x;
        bonus->start.y = bonus->position.y;
        bonus->start.z = bonus->position.z;
        bonus->target.z = bonus->position.z;
        bonus->target.x = lbl_1_rodata_48BB8[PANEL_ZERO];
        bonus->target.y = lbl_1_rodata_48BB8[PANEL_HEIGHT];
    }

    if (lbl_1_bss_E8C->delta <= lbl_1_rodata_48BB8[PANEL_ZERO])
        return EVT_RET_BLOCK_WEAK;

    script->tempF[2] = script->tempF[1];
    script->tempF[1] += lbl_1_bss_E8C->delta;
    if (script->tempF[1] < lbl_1_rodata_48BB8[PANEL_SECOND])
    {
        bonus->position.x = intplGetValue(INTPL_MODE_LINEAR, bonus->start.x, bonus->target.x,
            (s32) (lbl_1_rodata_48BB8[PANEL_TICKS] * script->tempF[1]), 1024);
        bonus->position.y = intplGetValue(INTPL_MODE_LINEAR, bonus->start.y, bonus->target.y,
            (s32) (lbl_1_rodata_48BB8[PANEL_TICKS] * script->tempF[1]), 1024);
        bonus->position.y += lbl_1_rodata_48BB8[PANEL_ARC] * sinf(lbl_1_rodata_48BB8[PANEL_RADIANS] * (lbl_1_rodata_48BB8[PANEL_HALF_TURN] * script->tempF[1]));
    }
    else
    {
        bonus->position.x = bonus->target.x;
        bonus->position.y = bonus->target.y;
        bonus->position.z = bonus->target.z;
    }

    if (script->tempF[1] >= lbl_1_rodata_48BB8[PANEL_SECOND] && script->tempF[2] < lbl_1_rodata_48BB8[PANEL_SECOND])
    {
        fn_800B7874(102, bonus->position.x, bonus->position.y, bonus->position.z - lbl_1_rodata_48BB8[PANEL_HEIGHT]);
        fn_800A67BC(64, bonus->position.x, bonus->position.y, bonus->position.z - lbl_1_rodata_48BB8[PANEL_HEIGHT], lbl_1_rodata_48BB8[PANEL_SECOND]);
        spsndSFXOn(lbl_1_rodata_48920 + 649); // SFX_MINI_STAR1
        lbl_1_bss_E8C->score += 3000;
        fn_1_5E170(&lbl_1_bss_E8C->counter, lbl_1_bss_E8C->score);
        Vec3 position = bonus->position;
        position.y += lbl_1_rodata_48BB8[PANEL_SCORE_OFFSET];
        getScreenPoint(&position, &position);
        fn_1_60F14(&lbl_1_bss_E8C->effects, position, 3000);
    }
    if (script->tempF[1] >= lbl_1_rodata_48BB8[PANEL_END])
    {
        lbl_1_bss_E8C->unknown_0x1514 = 1;
        bonus->flags &= ~1;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
