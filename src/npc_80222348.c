/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <evt_cmd.h>

extern "C" {

extern const char * lbl_80481828[12];

s32 fn_80222348(void * param, s32 groupIdx, Mtx34 model);
s32 fn_802223C8(EvtEntry * script, bool isFirstCall);
void fn_80222408(NPCEntry * npc, Vec3 * min, Vec3 * max);

s32 fn_80222348(void * param, s32 groupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    for (u32 i = 0; i < sizeof(lbl_80481828) / sizeof(lbl_80481828[0]); i++)
    {
        if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_80481828[i]))
            return 1;
    }
    return 0;
}

s32 fn_802223C8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = evtNpcNameToPtr(script, "me");
    animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_80222348, npc);
    return EVT_RET_CONTINUE;
}

// Enlarges the bounding box
void fn_80222408(NPCEntry * npc, Vec3 * min, Vec3 * max)
{
    (void) npc;
    min->x -= 10.0f;
    max->x += 10.0f;
    min->y -= 5.0f;
    max->y += 15.0f;
    min->z -= 5.0f;
    max->z += 5.0f;
}

NPCTribeAnimDef lbl_80481518[26] = {
    { 0, "S_1"}, { 1, "W_1"}, { 2, "R_1"}, { 3, "T_1"}, { 4, "D_2"},
    { 6, "D_2"}, { 7, "D_2"}, { 8, "D_2"}, { 9, "D_2"}, {10, "D_2"},
    {11, "D_2"}, {12, "D_2"}, {13, "D_2"}, {14, "D_2"}, {15, "D_2"},
    {16, "D_2"}, {25, "J_1B"}, {26, "J_1C"}, {27, "J_2A"}, {28, "J_2B"},
    {29, "J_2C"}, {30, "J_2D"}, {31, "G_1"}, {32, "G_3"}, {33, "G_2"},
    {-1, "S_1"},
};

NPCTribeAnimDef guardAnims[14] = {
    { 0, "G_3"}, { 4, "D_2"}, { 6, "D_2"}, { 7, "D_2"},
    { 8, "D_2"}, { 9, "D_2"}, {10, "D_2"}, {11, "D_2"}, {12, "D_2"},
    {13, "D_2"}, {14, "D_2"}, {15, "D_2"}, {16, "D_2"}, {-1, "G_3"},
};

NPCTribeAnimDef lbl_80481658[25] = {
    { 0, "S_1"}, { 1, "W_1"}, { 2, "R_1"}, { 3, "T_1"}, { 4, "D_2"},
    { 6, "D_2"}, { 7, "D_2"}, { 8, "D_2"}, { 9, "D_2"}, {10, "D_2"},
    {11, "D_2"}, {12, "D_2"}, {13, "D_2"}, {14, "D_2"}, {15, "D_2"},
    {16, "D_2"}, {17, "T_8"}, {18, "H_1B"}, {19, "H_1C"}, {20, "H_1C"},
    {21, "E_3"}, {22, "AC_7"}, {23, "D_2"}, {24, "D_4"}, {-1, "S_1"},
};

f32 fn_80223234(NPCEntry * npc);
void fn_80223180(NPCEntry * npc);

typedef struct
{
    s32 id;
    void * func;
} PeachCallback;

PeachCallback lbl_80481720[] = {
    {11, (void *) fn_80223234},
    {12, (void *) fn_80223180},
    {0, NULL},
};

NPCDefense lbl_80481738[] = {
    {0, 0, 0}, {45, 0, 0}, {47, 60, 0}, {48, 0, 1}, {41, 100, 0}, {0, 0, 0},
};

s32 fn_80222460(EvtEntry * script, bool isFirstCall);

s32 fn_80222460(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 1);
    npc->unitWorkF[3] = 0.0f;
    npc->unitWorkF[4] = 0.0f;
    npc->unitWork[10] = 0;
    npc->gravity = 1.0f;
    npc->unitWork[5] = 0;
    part->unknown_0x4c = (Unk) lbl_80481738;
    npc->m_Anim.tribeAnims = lbl_80481518;
    return EVT_RET_CONTINUE;
}

s32 fn_80222E64(NPCEntry * npc, f32 angle, f32 distance);
s32 fn_802224D0(EvtEntry * script, bool isFirstCall);
void fn_800CD750(s32 type, f32 x, f32 y, f32 z, f32 arg4, f32 arg5, f32 arg6, s32 arg7);
BOOL fn_801BF15C(NPCEntry * npc, NPCPart * part, u32 flags);
extern NPCDefense lbl_803F9F00[2];

static inline void resetJump(NPCEntry * npc)
{
    npc->unknown_0x3bc = 0.0f;
    npc->unknown_0x498 = 1.0f;
    npc->gravity = 1.0f;
    npc->unitWork[5] = 0;
}

static inline void startJump(NPCEntry * npc)
{
    npc->moveResult = 0;
    npc->elapsedTicks = 0;
    npc->unknown_0x418 = 0;
    npc->moveDuration = 0.0f;
}

static inline void accelerate(NPCEntry * npc)
{
    npc->unitWorkF[4] = npc->unitWorkF[2];
    npc->unitWorkF[3] += (120.0f / 0.45f) * npc->deltaSeconds;
    if (npc->unitWorkF[3] > 120.0f)
        npc->unitWorkF[3] = 120.0f;
}

static inline void reverseAtZero(NPCEntry * npc)
{
    if (npc->unitWorkF[3] <= 0.0f)
    {
        npc->unitWorkF[3] = -1.0f * npc->unitWorkF[3];
        npc->unitWorkF[4] = npc->unitWorkF[2];
    }
}

s32 fn_802224D0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (npc->deltaSeconds <= 0.0f)
        return EVT_RET_CONTINUE;

    npc->unitWork[1] = npc->unitWork[0];
    npc->unitWork[0] = 0;
    s32 & state = npc->unitWork[5];
    if ((state == 8 || state == 6 || state == 10) && !(npc->flag46C & 1))
    {
        resetJump(npc);
    }

    Vec3 to, from;
    switch (state)
    {
        case 0:
            fn_801C9044(npc, &npc->m_Anim);
            npc->unitWorkF[7] = 0.001f * (irand(3000) + 200);
            npc->unitWorkF[6] = 0.001f * irand(500);
            state = 1;
            npc->unitWorkF[9] = 0.0f;
            npc->flag8 &= ~0x20000000;
            // fall through
        case 1:
        {
            f32 previous = npc->unitWorkF[9];
            npc->unitWorkF[9] += npc->deltaSeconds;
            if (previous < 1.0f / 6.0f && npc->unitWorkF[9] >= 1.0f / 6.0f)
                spsndSFXOn_3D("SFX_P_PEACH_MOVE1L", &npc->position);
            if (npc->unitWorkF[9] >= 1.0f / 3.0f)
            {
                npc->unitWorkF[9] -= 1.0f / 3.0f;
                spsndSFXOn_3D("SFX_P_PEACH_MOVE1R", &npc->position);
            }

            from = npc->position;
            to = mario->position;
            f32 angle, distance;
            if (!marioCheck3d())
            {
                angle = angleABf(from.x, 0.0f, to.x, 0.0f);
                distance = fabsf(from.x - to.x);
            }
            else
            {
                angle = angleABf(from.x, from.z, to.x, to.z);
                // US0 measures the distance in XY even though the angle is in XZ.
                distance = distABf(from.x, from.y, to.x, to.y);
            }
            npc->unitWorkF[2] = angle;
            if (mario->hitObjRide == NULL && npc->unknown_0x40c != NULL && distance < 125.0f)
            {
                NPCPart * part = npcGetPartById(npc, 1);
                state = 2;
                part->unknown_0x4c = (Unk) lbl_803F9F00;
                npc->m_Anim.tribeAnims = guardAnims;
                npc->flag8 &= ~0x20000000;
            }

            if (fabsf(compAngle(npc->unitWorkF[2], npc->unitWorkF[4])) <= 50.0f)
                accelerate(npc);
            else
            {
                npc->unitWorkF[3] -= 600.0f * npc->deltaSeconds;
                reverseAtZero(npc);
            }

            if (state == 1)
            {
                s32 jump = fn_80222E64(npc, angle, distance);
                if (jump > 0)
                {
                    startJump(npc);
                    switch (jump)
                    {
                        case 1:
                            npc->unknown_0x3bc = 450.0f;
                            break;
                        case 2:
                            npc->unknown_0x3bc = 600.0f;
                            break;
                        default:
                            npc->unknown_0x3bc = 750.0f;
                            break;
                    }
                    npc->unknown_0x498 = 0.6f;
                    state = 7;
                    npc->flag8 |= 0x20000000;
                }
            }
            break;
        }

        case 2:
            state = 3;
            fn_801C8FB0(npc, &npc->m_Anim);
            npcSetAnim(npc, 31, false);
            npc->timerDuration[0] = 2.5f;
            npc->timerElapsed[0] = 0.0f;
            spsndSFXOn_3D("SFX_P_PEACH_GUARD1", &npc->position);
            // fall through
        case 3:
            if (npc->unitWorkF[3] > 0.0f)
            {
                npc->unitWorkF[3] -= 600.0f * npc->deltaSeconds;
                if (npc->unitWorkF[3] <= 0.0f)
                    npc->unitWorkF[3] = 0.0f;
            }
            if (npc->timerElapsed[0] >= npc->timerDuration[0] || mario->hitObjRide != NULL)
            {
                npcSetAnim(npc, 33, false);
                state = 4;
            }
            break;
        case 4:
            if (fn_801BF15C(npc, NULL, 0))
            {
                NPCPart * part = npcGetPartById(npc, 1);
                fn_801C9044(npc, &npc->m_Anim);
                state = 0;
                part->unknown_0x4c = (Unk) lbl_80481738;
                npc->m_Anim.tribeAnims = lbl_80481518;
            }
            break;

        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        {
            from = npc->position;
            to = mario->position;
            f32 angle;
            if (marioCheck3d())
                angle = angleABf(from.x, from.z, to.x, to.z);
            else
                angle = angleABf(from.x, 0.0f, to.x, 0.0f);
            if (state == 5 || state == 6)
            {
                npc->unitWorkF[2] = angle;
                npc->unitWorkF[4] = reviseAngle(180.0f + angle);
                if (state == 5)
                    npc->unitWorkF[3] = 250.0f;
            }
            else
                npc->unitWorkF[2] = angle;
            if (fabsf(compAngle(npc->unitWorkF[2], npc->unitWorkF[4])) <= 50.0f)
                accelerate(npc);
            else
            {
                if (state == 6)
                {
                    if (npc->unitWorkF[3] > 120.0f)
                        npc->unitWorkF[3] -= 1000.0f * npc->deltaSeconds;
                    else
                        npc->unitWorkF[3] -= 240.0f * npc->deltaSeconds;
                }
                else
                    npc->unitWorkF[3] -= 600.0f * npc->deltaSeconds;
                reverseAtZero(npc);
            }

            if (state == 7)
            {
                fn_801C8FB0(npc, &npc->m_Anim);
                npcSetAnim(npc, 25, false);
                state = 8;
                spsndSFXOn_3D("SFX_P_PEACH_JUMP1", &npc->position);
            }
            else if (state == 8)
            {
                if (npc->position.y < npc->unknown_0x2c8.y)
                    state = 9;
            }
            else if (state == 9)
            {
                fn_801C8FB0(npc, &npc->m_Anim);
                npcSetAnim(npc, 26, false);
                state = 10;
                if (irand(99) < 50)
                {
                    npc->unitWork[10] = 1;
                    fn_801C8FB0(npc, &npc->m_Anim);
                    npcSetAnim(npc, 27, false);
                    npc->unknown_0x418 = 0;
                    npc->unknown_0x420 = 0.0f;
                    npc->unknown_0x3bc = 0.0f;
                    npc->unknown_0x498 = 1.0f;
                    npc->gravity = 0.05f;
                    npc->flag8 &= ~0x20000000;
                    spsndSFXOn_3D("SFX_P_PEACH_FLOAT1", &npc->position);
                }
            }
            else if (state == 10)
            {
                switch (npc->unitWork[10])
                {
                    case 1:
                        if (fn_801BF15C(npc, NULL, 0))
                        {
                            npc->unitWork[10] = 2;
                            npcSetAnim(npc, 28, false);
                            npc->unitWorkF[9] = 0.0f;
                        }
                        break;
                    case 2:
                    {
                        f32 previous = npc->unitWorkF[9];
                        npc->unitWorkF[9] += npc->deltaSeconds;
                        if (previous < 1.0f / 60.0f && npc->unitWorkF[9] >= 1.0f / 60.0f)
                            spsndSFXOn_3D("SFX_P_PEACH_FLOAT2", &npc->position);
                        else if (previous < 41.0f / 60.0f && npc->unitWorkF[9] >= 41.0f / 60.0f)
                            spsndSFXOn_3D("SFX_P_PEACH_FLOAT2", &npc->position);
                        if (npc->unitWorkF[9] >= 80.0f / 60.0f)
                            npc->unitWorkF[9] -= 80.0f / 60.0f;
                        break;
                    }
                }
            }
            else if (state == 5)
            {
                fn_801C8FB0(npc, &npc->m_Anim);
                npcSetAnim(npc, 25, false);
                state = 6;
                spsndSFXOn_3D("SFX_P_PEACH_JUMP1", &npc->position);
                npc->flag8 |= 0x20000000;
            }
            else if (!(npc->flag46C & 1))
            {
                resetJump(npc);
                spsndSFXOn_3D("SFX_P_PEACH_LAND1", &npc->position);
                if (npc->unitWork[10] > 0)
                    state = 11;
            }
            break;
        }

        case 11:
            // US0 updates the float substate here and leaves the movement state unchanged.
            npc->unitWork[10] = 4;
            fn_801C8FB0(npc, &npc->m_Anim);
            npcSetAnim(npc, 30, false);
            break;
        case 12:
            if (fn_801BF15C(npc, NULL, 0))
            {
                npc->unitWork[10] = 0;
                fn_801C9044(npc, &npc->m_Anim);
                state = 0;
            }
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80222E64(NPCEntry * npc, f32 angle, f32 distance)
{
    MarioWork * mario = marioGetPtr();
    npc->unitWorkF[7] -= npc->deltaSeconds;
    if (npc->unitWorkF[7] <= 0.0f || npc->unknown_0x408 != NULL)
        return irand(2) + 1;
    npc->unitWorkF[6] -= npc->deltaSeconds;
    if (npc->unitWorkF[6] > 0.0f)
        return 0;
    if (mario->hitObjRide != NULL && mario->position.y <= 100.0f + npc->position.y &&
        (fabsf(compAngle(mario->directionWorld, reviseAngle(180.0f + angle))) < 60.0f ||
         mario->xzSpeed < 10.0f) &&
        fabsf(compAngle(npc->unitWorkF[4], reviseAngle(angle))) < 60.0f)
    {
        if (distance <= 100.0f)
            return irand(1) + 2;
        else if (distance <= 200.0f)
            return 3;
    }
    return 0;
}

s32 fn_80222FDC(EvtEntry * script, bool isFirstCall);

// Moves the NPC with the speed in unitWorkF[3] in the direction of the angle in unitWorkF[4]
static inline void moveHorizontal(NPCEntry * npc)
{
    npc->moveDelta.x += npc->deltaSeconds *
        (npc->unitWorkF[3] * (f32) sin(DEG_TO_RAD(npc->unitWorkF[4])));
    npc->moveDelta.z += npc->deltaSeconds *
        (npc->unitWorkF[3] * -(f32) cos(DEG_TO_RAD(npc->unitWorkF[4])));
}

s32 fn_80222FDC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->deltaSeconds <= 0.0f)
        return EVT_RET_CONTINUE;
    switch (npc->unitWork[5])
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            moveHorizontal(npc);
            break;
        case 7:
            npc->unitWork[10] = 0;
            // fall through
        case 8:
            moveHorizontal(npc);
            break;
        case 5:
        case 6:
        case 9:
        case 10:
            moveHorizontal(npc);
            break;
    }
    return EVT_RET_CONTINUE;
}

void fn_80223180(NPCEntry * npc)
{
    if (npc->unitWork[5] == 8 || npc->unitWork[5] == 6 || npc->unitWork[5] == 10)
    {
        startJump(npc);
        npc->unknown_0x3bc = 450.0f;
        npc->unknown_0x498 = 1.0f;
        npc->gravity = 1.0f;
        npc->unitWork[5] = 5;
        fn_800CD750(2, npc->position.x, npc->position.y, npc->position.z, 0.0f, -1.0f, 0.0f, 5);
        spsndSFXOn_3D("SFX_E_SMASH_KOURA1", &npc->position);
    }
}

}
