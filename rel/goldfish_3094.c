// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/math.h>
#include <spm/effdrv.h>
#include <spm/evt_npc.h>
#include <spm/npcdrv.h>
#include <spm/system.h>

extern "C" {

extern const char lbl_1_rodata_3EB8[];
extern const f32 lbl_1_rodata_3F30[];

enum { KINGYO = 3, MODEL_1 = 10, MODEL_2 = 19, MODEL_3 = 29, MODEL_4 = 39, MODEL_5 = 49 };

// Indices into the shared table of movement, effect and spawn constants.
enum
{
    ZERO, RIGHT, LEFT, HALF_TURN, HALF, RIGHT_EDGE, LEFT_EDGE,
    TURN_DISTANCE, TURN_SPEED, TURN_VARIATION, SHORT_STEP, SLOW_SPEED,
    STEP, NEAR_SPEED, VARIATION, WATER_Y, WATER_SCALE, SIZE_2, SIZE_3,
    SIZE_4, SIZE_5, START_X, START_Y, END_X,
    FAR_SPEED = SHORT_STEP, SIZE_1 = TURN_SPEED, SURFACE_Y = STEP, END_Y = SHORT_STEP
};

EffEntry * fn_800948B0(s32 type, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY, f32 scaleZ);

s32 fn_1_3094(EvtEntry * script, bool isFirstCall);
s32 fn_1_3330(EvtEntry * script, bool isFirstCall);
s32 fn_1_338C(EvtEntry * script, bool isFirstCall);

s32 fn_1_3094(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 side = evtGetValue(script, args[0]);
    NPCEntry * me = evtNpcNameToPtr_NoAssert(script, lbl_1_rodata_3EB8);
    NPCEntry * fish = evtNpcNameToPtr_NoAssert(script, lbl_1_rodata_3EB8 + KINGYO);
    bool turn = false;
    if (me == NULL || fish == NULL)
    {
        evtSetFloat(script, args[1], lbl_1_rodata_3F30[ZERO]);
        evtSetFloat(script, args[2], lbl_1_rodata_3F30[ZERO]);
        return EVT_RET_CONTINUE;
    }

    f32 dir = side == 0 ? lbl_1_rodata_3F30[RIGHT] : lbl_1_rodata_3F30[LEFT];
    f32 fishDir = fish->moveAngle < lbl_1_rodata_3F30[HALF_TURN] ? lbl_1_rodata_3F30[RIGHT] : lbl_1_rodata_3F30[LEFT];
    f32 halfWidth = lbl_1_rodata_3F30[HALF] * fish->tribeScaleX;
    f32 edge = fish->position.x - halfWidth * fishDir;
    f32 distance;
    if (dir > lbl_1_rodata_3F30[ZERO])
    {
        if (fishDir < lbl_1_rodata_3F30[ZERO])
        {
            turn = true;
            distance = fabsf(edge - lbl_1_rodata_3F30[RIGHT_EDGE]) + fabsf(lbl_1_rodata_3F30[RIGHT_EDGE] - me->position.x);
        }
        else
            distance = fabsf(edge - me->position.x);
    }
    else
    {
        if (fishDir > lbl_1_rodata_3F30[ZERO])
        {
            turn = true;
            distance = fabsf(edge - lbl_1_rodata_3F30[LEFT_EDGE]) + fabsf(lbl_1_rodata_3F30[LEFT_EDGE] - me->position.x);
        }
        else
            distance = fabsf(edge - me->position.x);
    }

    f32 x, speed;
    if (turn)
    {
        x = lbl_1_rodata_3F30[TURN_DISTANCE] * dir + me->position.x;
        speed = lbl_1_rodata_3F30[TURN_SPEED] + frand(lbl_1_rodata_3F30[TURN_VARIATION]);
    }
    else if (distance <= lbl_1_rodata_3F30[ZERO])
    {
        x = lbl_1_rodata_3F30[SHORT_STEP] * dir + me->position.x;
        speed = lbl_1_rodata_3F30[SLOW_SPEED];
    }
    else if (distance < lbl_1_rodata_3F30[STEP])
    {
        // frand scales its input, so this offset is negative for short distances.
        x = dir * (lbl_1_rodata_3F30[STEP] + frand(distance - lbl_1_rodata_3F30[STEP])) + me->position.x;
        speed = lbl_1_rodata_3F30[NEAR_SPEED] + frand(lbl_1_rodata_3F30[VARIATION]);
    }
    else
    {
        x = dir * (lbl_1_rodata_3F30[STEP] + frand(distance - lbl_1_rodata_3F30[STEP])) + me->position.x;
        speed = lbl_1_rodata_3F30[FAR_SPEED] + frand(lbl_1_rodata_3F30[VARIATION]);
    }
    evtSetFloat(script, args[1], x);
    evtSetFloat(script, args[2], speed);
    return EVT_RET_CONTINUE;
}

s32 fn_1_3330(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCEntry * fish = npcNameToPtr(lbl_1_rodata_3EB8 + KINGYO);
    f32 scale = lbl_1_rodata_3F30[WATER_SCALE];
    fn_800948B0(0, fish->position.x, lbl_1_rodata_3F30[WATER_Y], fish->position.z, scale, scale, scale);
    return EVT_RET_CONTINUE;
}

s32 fn_1_338C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 story = evtGetValue(NULL, GSW(0));
    const char * model;
    f32 size;
    if (story < 174)
    {
        model = lbl_1_rodata_3EB8 + MODEL_1;
        size = lbl_1_rodata_3F30[SIZE_1];
    }
    else if (story < 221)
    {
        model = lbl_1_rodata_3EB8 + MODEL_2;
        size = lbl_1_rodata_3F30[SIZE_2];
    }
    else if (story < 287)
    {
        model = lbl_1_rodata_3EB8 + MODEL_3;
        size = lbl_1_rodata_3F30[SIZE_3];
    }
    else if (story < 354)
    {
        model = lbl_1_rodata_3EB8 + MODEL_4;
        size = lbl_1_rodata_3F30[SIZE_4];
    }
    else
    {
        model = lbl_1_rodata_3EB8 + MODEL_5;
        size = lbl_1_rodata_3F30[SIZE_5];
    }

    f32 x, y;
    f32 z = lbl_1_rodata_3F30[ZERO];
    if (story < 174)
    {
        x = lbl_1_rodata_3F30[START_X];
        y = lbl_1_rodata_3F30[START_Y];
    }
    else if (story < 421)
    {
        x = lbl_1_rodata_3F30[START_X];
        y = lbl_1_rodata_3F30[SURFACE_Y] - lbl_1_rodata_3F30[HALF] * size;
    }
    else
    {
        x = lbl_1_rodata_3F30[END_X];
        y = lbl_1_rodata_3F30[END_Y];
    }

    evtSetValue(script, args[0], (s32) model);
    evtSetFloat(script, args[1], size);
    evtSetFloat(script, args[2], size);
    evtSetFloat(script, args[3], x);
    evtSetFloat(script, args[4], y);
    evtSetFloat(script, args[5], z);
    return EVT_RET_CONTINUE;
}

}
