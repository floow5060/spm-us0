/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    US0 item selection and keypad commands. The original source filename is unknown.
*/

#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <spm/evt_sub.h>
#include <spm/mario.h>
#include <spm/mario_motion.h>
#include <spm/spmario_snd.h>
#include <spm/winmgr.h>

extern "C" {

char * fn_80181EF0();
void fn_80181EFC();
void fn_80181FD0();
s32 fn_80181FDC();
s32 fn_800D88D0(EvtEntry * script, bool isFirstCall);
void fn_800585B0(f32 value1, f32 value2, f32 value3, s32 id, Vec3 * position);

s32 evt_sub_item_select_menu(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 returnIndex = evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    if (isFirstCall)
    {
        script->tempS[0] = (s32) winMgrSelectEntry(type, 0, 1);
        script->tempF[1] = 0.0f;
        script->tempS[2] = 0;
        script->tempS[3] = mp->motionId;
        spsndSFXOn("SFX_SYS_MENU_OPEN1");
        marioKeyOff();
        if (!(mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM))
            marioChgPose("P_1");
        mp->dispFlags |= 2;
    }

    WinmgrSelect * select = (WinmgrSelect *) script->tempS[0];
    Vec3 pos;
    pos = mp->position;
    // US0 multiplies the camera angle by 180/pi before both calls.
    f32 angle = 57.29578f * camGetPtr(mp->camId)->targetAngle;
    pos.x += 50.0f * cosf(angle);
    angle = 57.29578f * camGetPtr(mp->camId)->targetAngle;
    pos.z += 50.0f * -sinf(angle);
    switch (script->tempS[2])
    {
        case 0:
            script->tempF[1] += 0.05f;
            if (script->tempF[1] > 1.0f)
                script->tempF[1] = 1.0f;
            fn_800585B0(2.0f, script->tempF[1], 0.2f, CAM_ID_3D, &pos);
            if (winMgrSelect(select))
                script->tempS[2]++;
            break;

        case 1:
            script->tempF[1] -= 0.05f;
            if (script->tempF[1] < 0.0f)
            {
                script->tempF[1] = 0.0f;
                script->tempS[2]++;
            }
            fn_800585B0(2.0f, script->tempF[1], 0.2f, CAM_ID_3D, &pos);
            break;

        case 2:
        {
            s32 result = winMgrSelect(select);
            s32 index = winMgrSelectGetIndex(select);
            winMgrSelectDelete(select);
            marioKeyOn();
            mp->dispFlags &= ~2;
            marioChgMot(script->tempS[3]);
            evtSetValue(script, args[2], result);
            if (returnIndex)
                evtSetValue(script, args[3], index);
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_800D7DC4
// NOT_DECOMPILED fn_800D8088
// NOT_DECOMPILED fn_800D8350
// NOT_DECOMPILED evt_sub_keypad
// Write the entered name or a null pointer to the script output.
s32 fn_800D88D0(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
    {
        fn_80181EFC();
        script->tempS[0] = 0;
    }

    switch (script->tempS[0])
    {
        case 0:
            switch (fn_80181FDC())
            {
                case 0:
                    break;
                case 1:
                    fn_80181FD0();
                    script->tempS[0] = 10;
                    break;
                case -1: // Cancelled
                default:
                    fn_80181FD0();
                    script->tempS[0] = 20;
                    break;
            }
            break;

        case 10:
            evtSetValue(script, args[0], (s32) fn_80181EF0());
            return EVT_RET_CONTINUE;

        case 20:
            evtSetValue(script, args[0], 0);
            return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
