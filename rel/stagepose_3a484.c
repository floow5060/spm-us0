// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/extdrv.h>
#include <spm/system.h>

extern "C" {

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ u8 unknown_0x4[4];
/* 0x08 */ Vec3 position;
/* 0x14 */ Vec3 target;
/* 0x20 */ f32 baseY;
/* 0x24 */ u8 unknown_0x24[0x30 - 0x24];
/* 0x30 */ f32 speed;
/* 0x34 */ f32 angle;
/* 0x38 */ f32 gravity;
/* 0x3C */ s16 jumpFrames;
/* 0x3E */ u8 unknown_0x3e[2];
/* 0x40 */ f32 speedY;
/* 0x44 */ s32 poseIndex;
/* 0x48 */ u8 unknown_0x48[8];
/* 0x50 */ s32 delay;
/* 0x54 */ f32 rotation;
/* 0x58 */ f32 rotationSpeed;
/* 0x5C */ u8 unknown_0x5c[4];
} StageActor;
SIZE_ASSERT(StageActor, 0x60)

typedef struct
{
/* 0x000 */ s32 count;
/* 0x004 */ StageActor * actors;
/* 0x008 */ u8 unknown_0x8[0x588 - 0x8];
/* 0x588 */ s32 poseCount;
/* 0x58C */ ExtPoseDef * poses;
/* 0x590 */ u8 disableJump;
/* 0x591 */ u8 unknown_0x591[3];
} StageWork;
SIZE_ASSERT(StageWork, 0x594)
OFFSET_ASSERT(StageWork, disableJump, 0x590)

extern StageWork * lbl_1_bss_B38;
extern const f32 lbl_1_rodata_45678[];
extern const char lbl_1_rodata_455B0[];

// Indices in the aa2_02.c constants
enum
{
    ZERO = 0, TWO = 1, THREE = 2, Y_OFFSET = 6, CENTER_X = 14, ONE = 19,
    OUT_DISTANCE = 20, IN_DISTANCE = 21, Z_OFFSET = 22,
    MIN_ROTATION_SPEED = 23, ROTATION_RANGE = 24
};
enum { JIGEN = 193 };

s32 fn_1_3A484(EvtEntry * script, bool isFirstCall);
s32 fn_1_3A4CC(EvtEntry * script, bool isFirstCall);
s32 fn_1_3A5F8(EvtEntry * script, bool isFirstCall);
s32 fn_1_3A738(EvtEntry * script, bool isFirstCall);

s32 fn_1_3A484(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    StageActor * actor = lbl_1_bss_B38->actors;
    for (s32 i = 0; i < lbl_1_bss_B38->count; i++, actor++)
    {
        actor->position.y = actor->target.y = actor->baseY;
        actor->state = 8;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_1_3A4CC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    StageActor * actor = lbl_1_bss_B38->actors;
    for (s32 i = 0; i < lbl_1_bss_B38->count; i++, actor++)
    {
        if (actor->position.x > lbl_1_rodata_45678[CENTER_X])
        {
            actor->target = actor->position;
            actor->target.x += lbl_1_rodata_45678[OUT_DISTANCE];
        }
        else
        {
            actor->target = actor->position;
            actor->target.x -= lbl_1_rodata_45678[OUT_DISTANCE];
        }
        actor->position.y = actor->target.y = actor->baseY;
        actor->angle = angleABf(actor->position.x, actor->position.z, actor->target.x, actor->target.z);
        actor->speed = lbl_1_rodata_45678[THREE] + frand(lbl_1_rodata_45678[TWO]);
        actor->state = 1;
    }
    lbl_1_bss_B38->disableJump = 1;
    return EVT_RET_CONTINUE;
}

s32 fn_1_3A5F8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    StageActor * actor = lbl_1_bss_B38->actors;
    for (s32 i = 0; i < lbl_1_bss_B38->count; i++, actor++)
    {
        if (actor->position.x > lbl_1_rodata_45678[CENTER_X])
        {
            actor->target = actor->position;
            actor->target.x -= lbl_1_rodata_45678[IN_DISTANCE];
        }
        else
        {
            actor->target = actor->position;
            actor->target.x += lbl_1_rodata_45678[IN_DISTANCE];
        }
        actor->position.y = actor->target.y = actor->baseY;
        actor->angle = angleABf(actor->position.x, actor->position.z, actor->target.x, actor->target.z);
        actor->speed = lbl_1_rodata_45678[TWO] * (lbl_1_rodata_45678[TWO] + frand(lbl_1_rodata_45678[ONE])) /
                       lbl_1_rodata_45678[THREE];
        actor->state = 1;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_1_3A738(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    StageActor * actor = lbl_1_bss_B38->actors;
    ExtPose * pose = fn_80065724();
    for (s32 i = 0; i < lbl_1_bss_B38->count; i++, actor++, pose++)
    {
        NPCEntry * npc = npcNameToPtr(lbl_1_rodata_455B0 + JIGEN);
        actor->target.x = npc->position.x;
        actor->target.y = npc->position.y;
        actor->target.z = npc->position.z;
        actor->target.y += lbl_1_rodata_45678[Y_OFFSET];
        actor->target.z -= lbl_1_rodata_45678[Z_OFFSET];
        actor->delay = irand(120);
        actor->speed = lbl_1_rodata_45678[THREE] + frand(lbl_1_rodata_45678[TWO]);
        actor->rotation = lbl_1_rodata_45678[ZERO];
        actor->rotationSpeed = lbl_1_rodata_45678[MIN_ROTATION_SPEED] +
                               frand(lbl_1_rodata_45678[ROTATION_RANGE]);
        actor->state = 10;
        pose->flags &= ~2;
    }
    return EVT_RET_CONTINUE;
}

}
