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

extern const char lbl_1_rodata_25E60[];
extern const f32 lbl_1_rodata_25F40[];
void C_QUATMtx(f32 rotation[4], const Mtx34 mtx);

enum { ROPE = 212 }; // lct_rope
enum
{
    POSITIVE_TILT = 0, ZERO = 1, QUARTER_TURN = 4, THREE_QUARTERS = 5,
    RADIANS = 6, NEGATIVE_TILT = 22, REVERSE_STEP = 30, FORWARD_STEP = 31,
    AMPLITUDE = 32, HALF = 33, BLEND = 34
};

s32 fn_1_1A4F0(EvtEntry * script, bool isFirstCall);

s32 fn_1_1A4F0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    // US0 calls the player accessor here but does not use its return value.
    marioGetPtr();
    MapObj * rope = mapGetMapObj(lbl_1_rodata_25E60 + ROPE);
    f32 step, target;
    if (lbl_1_bss_2C8->route == 0)
    {
        step = lbl_1_rodata_25F40[REVERSE_STEP];
        target = lbl_1_rodata_25F40[NEGATIVE_TILT];
    }
    else
    {
        step = lbl_1_rodata_25F40[FORWARD_STEP];
        target = lbl_1_rodata_25F40[POSITIVE_TILT];
    }

    f32 previous = lbl_1_bss_2C8->phase;
    lbl_1_bss_2C8->phase = reviseAngle(previous + step);
    if (lbl_1_bss_2C8->flags & 1)
    {
        lbl_1_bss_2C8->amplitude = lbl_1_rodata_25F40[AMPLITUDE];
        if (target < lbl_1_rodata_25F40[ZERO])
        {
            lbl_1_bss_2C8->tilt -= lbl_1_rodata_25F40[HALF];
            if (lbl_1_bss_2C8->tilt < target)
                lbl_1_bss_2C8->tilt = target;
        }
        else
        {
            lbl_1_bss_2C8->tilt += lbl_1_rodata_25F40[HALF];
            if (lbl_1_bss_2C8->tilt > target)
                lbl_1_bss_2C8->tilt = target;
        }
    }
    else
    {
        // Reduce the swing each time the phase wraps in either direction.
        if ((previous < lbl_1_rodata_25F40[QUARTER_TURN] &&
             lbl_1_bss_2C8->phase > lbl_1_rodata_25F40[THREE_QUARTERS]) ||
            (previous > lbl_1_rodata_25F40[THREE_QUARTERS] &&
             lbl_1_bss_2C8->phase < lbl_1_rodata_25F40[QUARTER_TURN]))
        {
            lbl_1_bss_2C8->amplitude *= lbl_1_rodata_25F40[HALF];
            if (lbl_1_bss_2C8->amplitude < lbl_1_rodata_25F40[FORWARD_STEP])
            {
                lbl_1_bss_2C8->amplitude = lbl_1_rodata_25F40[ZERO];
                lbl_1_bss_2C8->phase = lbl_1_rodata_25F40[ZERO];
                lbl_1_bss_2C8->tilt = lbl_1_rodata_25F40[ZERO];
                PSMTXIdentity(lbl_1_bss_2C8->rotation);
                return EVT_RET_CONTINUE;
            }
        }
        lbl_1_bss_2C8->tilt = lbl_1_rodata_25F40[ZERO];
    }

    Mtx34 basis, swing, inverse;
    basis[0][0] = lbl_1_bss_2C8->axisX.x;
    basis[1][0] = lbl_1_bss_2C8->axisX.y;
    basis[2][0] = lbl_1_bss_2C8->axisX.z;
    basis[0][1] = lbl_1_bss_2C8->axisY.x;
    basis[1][1] = lbl_1_bss_2C8->axisY.y;
    basis[2][1] = lbl_1_bss_2C8->axisY.z;
    basis[0][2] = lbl_1_bss_2C8->axisZ.x;
    basis[1][2] = lbl_1_bss_2C8->axisZ.y;
    basis[2][2] = lbl_1_bss_2C8->axisZ.z;
    basis[0][3] = lbl_1_rodata_25F40[ZERO];
    basis[1][3] = lbl_1_rodata_25F40[ZERO];
    basis[2][3] = lbl_1_rodata_25F40[ZERO];
    // The cart starts with an orthonormal basis. The script assumes it stays invertible.
    PSMTXInverse(basis, inverse);

    f32 current[4], desired[4], result[4];
    C_QUATMtx(current, lbl_1_bss_2C8->rotation);
    C_QUATMtx(desired, inverse);
    QUATSlerp(current, desired, result, lbl_1_rodata_25F40[BLEND]);
    PSMTXQuat(lbl_1_bss_2C8->rotation, result);
    PSMTXCopy(lbl_1_bss_2C8->rotation, rope->runtimeWorldMtx);

    f32 wave = sinf(lbl_1_rodata_25F40[RADIANS] * lbl_1_bss_2C8->phase);
    f32 angle = lbl_1_bss_2C8->amplitude * wave + lbl_1_bss_2C8->tilt;
    PSMTXRotRad(lbl_1_rodata_25F40[RADIANS] * angle, swing, 'Z');
    PSMTXConcat(swing, rope->runtimeWorldMtx, rope->runtimeWorldMtx);
    rope->flag0 |= 0x200100;
    return EVT_RET_BLOCK_WEAK;
}

}
