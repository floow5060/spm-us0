// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/cart.h>
#include <spm/mario.h>
#include <spm/mapdrv.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <msl/math.h>

extern "C" {

extern const char lbl_1_rodata_266CC[];
extern const f32 lbl_1_rodata_26800[];
void C_QUATMtx(f32 rotation[4], const Mtx34 mtx);

enum { ROPE = 294 }; // lct_rope
enum
{
    POSITIVE_TILT = 0, ZERO = 1, QUARTER_TURN = 4, THREE_QUARTERS = 5,
    RADIANS = 8, NEGATIVE_TILT = 16, REVERSE_STEP = 30, FORWARD_STEP = 31,
    AMPLITUDE = 20, HALF = 12, BLEND = 32
};

s32 fn_1_1FCE8(EvtEntry * script, bool isFirstCall);

s32 fn_1_1FCE8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    // US0 calls the player accessor here but does not use its return value.
    marioGetPtr();
    MapObj * rope = mapGetMapObj(lbl_1_rodata_266CC + ROPE);
    f32 step, target;
    if (lbl_1_bss_2E0->route == 1)
    {
        step = lbl_1_rodata_26800[REVERSE_STEP];
        target = lbl_1_rodata_26800[NEGATIVE_TILT];
    }
    else
    {
        step = lbl_1_rodata_26800[FORWARD_STEP];
        target = lbl_1_rodata_26800[POSITIVE_TILT];
    }

    f32 previous = lbl_1_bss_2E0->phase;
    lbl_1_bss_2E0->phase = reviseAngle(previous + step);
    if (lbl_1_bss_2E0->flags & 1)
    {
        lbl_1_bss_2E0->amplitude = lbl_1_rodata_26800[AMPLITUDE];
        if (target < lbl_1_rodata_26800[ZERO])
        {
            lbl_1_bss_2E0->tilt -= lbl_1_rodata_26800[HALF];
            if (lbl_1_bss_2E0->tilt < target)
                lbl_1_bss_2E0->tilt = target;
        }
        else
        {
            lbl_1_bss_2E0->tilt += lbl_1_rodata_26800[HALF];
            if (lbl_1_bss_2E0->tilt > target)
                lbl_1_bss_2E0->tilt = target;
        }
    }
    else
    {
        // Reduce the swing each time the phase wraps in either direction.
        if ((previous < lbl_1_rodata_26800[QUARTER_TURN] &&
             lbl_1_bss_2E0->phase > lbl_1_rodata_26800[THREE_QUARTERS]) ||
            (previous > lbl_1_rodata_26800[THREE_QUARTERS] &&
             lbl_1_bss_2E0->phase < lbl_1_rodata_26800[QUARTER_TURN]))
        {
            lbl_1_bss_2E0->amplitude *= lbl_1_rodata_26800[HALF];
            if (lbl_1_bss_2E0->amplitude < lbl_1_rodata_26800[FORWARD_STEP])
            {
                lbl_1_bss_2E0->amplitude = lbl_1_rodata_26800[ZERO];
                lbl_1_bss_2E0->phase = lbl_1_rodata_26800[ZERO];
                lbl_1_bss_2E0->tilt = lbl_1_rodata_26800[ZERO];
                PSMTXIdentity(lbl_1_bss_2E0->rotation);
                return EVT_RET_CONTINUE;
            }
        }
        lbl_1_bss_2E0->tilt = lbl_1_rodata_26800[ZERO];
    }

    Mtx34 basis, swing, inverse;
    basis[0][0] = lbl_1_bss_2E0->axisX.x;
    basis[1][0] = lbl_1_bss_2E0->axisX.y;
    basis[2][0] = lbl_1_bss_2E0->axisX.z;
    basis[0][1] = lbl_1_bss_2E0->axisY.x;
    basis[1][1] = lbl_1_bss_2E0->axisY.y;
    basis[2][1] = lbl_1_bss_2E0->axisY.z;
    basis[0][2] = lbl_1_bss_2E0->axisZ.x;
    basis[1][2] = lbl_1_bss_2E0->axisZ.y;
    basis[2][2] = lbl_1_bss_2E0->axisZ.z;
    basis[0][3] = lbl_1_rodata_26800[ZERO];
    basis[1][3] = lbl_1_rodata_26800[ZERO];
    basis[2][3] = lbl_1_rodata_26800[ZERO];
    // The cart starts with an orthonormal basis. The script assumes it stays invertible.
    PSMTXInverse(basis, inverse);

    f32 current[4], desired[4], result[4];
    C_QUATMtx(current, lbl_1_bss_2E0->rotation);
    C_QUATMtx(desired, inverse);
    QUATSlerp(current, desired, result, lbl_1_rodata_26800[BLEND]);
    PSMTXQuat(lbl_1_bss_2E0->rotation, result);
    PSMTXCopy(lbl_1_bss_2E0->rotation, rope->runtimeWorldMtx);

    f32 wave = sinf(lbl_1_rodata_26800[RADIANS] * lbl_1_bss_2E0->phase);
    f32 angle = lbl_1_bss_2E0->amplitude * wave + lbl_1_bss_2E0->tilt;
    PSMTXRotRad(lbl_1_rodata_26800[RADIANS] * angle, swing, 'Z');
    PSMTXConcat(swing, rope->runtimeWorldMtx, rope->runtimeWorldMtx);
    rope->flag0 |= 0x200100;
    return EVT_RET_BLOCK_WEAK;
}

}
