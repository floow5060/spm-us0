/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mapdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>
#include <msl/math.h>
#include <msl/stdarg.h>
#include <msl/stdio.h>
#include <msl/string.h>

extern "C" {

#define SQUARE(x) ((x) * (x))
#define CUBE(x) ((x) * (x) * (x))
#define QUART(x) ((x) * (x) * (x) * (x))

#define MAX_ELEMENT 0xc00U
#define MAX_ELEMENT_SIZE 0x40U

// .bss
static OSMutex sysMutex;
static char * sortTable[MAX_ELEMENT];
static char sortBuffer[0x100];

// .sdata
static OSMutex * sysMutexP = &sysMutex;
static u32 randomSeed = 1;

// .sbss
static SortCompare * sortCompare;
static u32 token;

// .rodata
static f32 angleABTBL[] = {
    1.000000, 1.273187, 1.273030, 1.272768, 1.272402, 1.271932, 1.271358, 1.270681, 1.269902,
    1.269021, 1.268038, 1.266956, 1.265774, 1.264494, 1.263116, 1.261643, 1.260075, 1.258413,
    1.256659, 1.254815, 1.252881, 1.250859, 1.248752, 1.246560, 1.244285, 1.241929, 1.239494,
    1.236981, 1.234393, 1.231731, 1.228997, 1.226192, 1.223320, 1.220382, 1.217379, 1.214315,
    1.211189, 1.208006, 1.204766, 1.201471, 1.198124, 1.194727, 1.191281, 1.187787, 1.184250,
    1.180669, 1.177047, 1.173386, 1.169687, 1.165952, 1.162184, 1.158384, 1.154553, 1.150693,
    1.146806, 1.142893, 1.138957, 1.134998, 1.131018, 1.127019, 1.123002, 1.118969, 1.114920,
    1.110858, 1.106783, 1.102697, 1.098601, 1.094496, 1.090384, 1.086266, 1.082142, 1.078014,
    1.073883, 1.069750, 1.065616, 1.061482, 1.057348, 1.053216, 1.049087, 1.044960, 1.040838,
    1.036721, 1.032610, 1.028504, 1.024406, 1.020316, 1.016234, 1.012160, 1.008097, 1.004043,
    1.000000,
};

void sysInitMutex()
{
    OSInitMutex(sysMutexP);
}

const char * getSpmarioDVDRoot()
{
    return ".";
}

const char * getMapdataDvdRoot()
{
    return "./map";
}

s32 __assert(const char * filename, s32 line, const char * assertion)
{
    OSPanic(filename, line, assertion);

    return 1;
}

s32 __assert2(const char * filename, s32 line, const char * assertion, const char * message, ...)
{
    char buf[1024];
    va_list args;

    va_start(args, message);
    vsprintf(buf, message, args);
    va_end(args);

    OSPanic(filename, line, "assertion \"%s\" failed.\n \"%s\"\n", assertion, buf);

    return 1;
}

s32 roundi(f32 x)
{
    if (!(x >= 0.0f))
        return -(s32) (0.5 - x);
    else
        return (s32) (0.5 + x);
}

f32 reviseAngle(f32 angle)
{
    angle = fmodf(angle, 360.0);

    // NaN check
    if (angle != angle)
        angle = 0.0f;

    // Convert negative angles to positive
    if (angle < 0.0f)
    {
        angle += 360.0f;

        // Account for rounding errors?
        if (angle >= 360.0f)
            angle = 0.0f;
    }

    return angle;
}

f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2)
{
    return sqrtf(SQUARE(x2 - x1) + SQUARE(z2 - z1));
}

f32 compAngle(f32 a, f32 b)
{
    if (fabsf(b - a) >= 180.0f)
    {
        if (b < a)
            b += 360.0f;
        else
            b -= 360.0f;
    }
    return b - a;
}

f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2)
{
    f32 xDiff;
    f32 zDiff;
    f32 absXDiff;
    f32 absZDiff;
    f32 tangent;
    f32 angle;

    xDiff = x2 - x1;
    zDiff = z2 - z1;
    absXDiff = fabsf(xDiff);
    absZDiff = fabsf(zDiff);
    if (absXDiff > absZDiff)
    {
        tangent = (absZDiff / absXDiff) * 45.0f;
        angle = tangent * angleABTBL[roundi(tangent * 2.0f)];
        if (xDiff >= 0.0f)
        {
            if (zDiff >= 0.0f)
                return angle + 90.0f;
            else
                return 90.0f - angle;
        }
        else
        {
            if (zDiff >= 0.0f)
                return 270.0f - angle;
            else
                return angle + 270.0f;
        }
    }
    else
    {
        if (absZDiff == 0.0f)
        {
            return 0.0f;
        }

        tangent = (absXDiff / absZDiff) * 45.0f;
        angle = tangent * angleABTBL[roundi(tangent * 2.0f)];
        if (zDiff >= 0.0f)
        {
            if (xDiff >= 0.0f)
                return 180.0f - angle;
            else
                return angle + 180.0f;
        }
        else
        {
            if (xDiff >= 0.0f)
                return angle;
            else
                return 360.0f - angle;
        }
    }
}

void sincosf(f32 x, f32 * sinx, f32 * cosx)
{
    *sinx = sinf((x * 3.141592741012573f) / 180.0f);
    *cosx = -cosf((x * 3.141592741012573f) / 180.0f);
}

void movePos(f32 distance, f32 angle, f32 * x, f32 * z)
{
    f32 c;
    f32 s;
    s = (f32) sin(DEG_TO_RAD(angle));
    c = (f32) cos(DEG_TO_RAD(angle));
    *x += distance * s;
    *z -= distance * c;
}

// US0 sort implementation adapted from pliplupp/spm-decomp (2246e739, CC0).
// The swap slot and cursors persist in small-data storage. Recurse on the shorter partition.
void fsort(void ** table, size_t size)
{
    static void ** lo;
    static void ** hi;
    static void ** gt;
    static void * swap;
    static void ** tail;

    void ** end;
    void ** mid;
    void ** start;
    void ** pivot;
    s32 bitCount;
    s32 sampleCount;
    s32 half;
    s32 order;
    u32 stride;
    u32 j;
    s32 i;
    s32 step;
    u32 mask;

    do
    {
        end = &table[size - 1];
        tail = end;

        if (size == 2)
        {
            if (sortCompare(*table, *tail) > 0)
            {
                swap = *table;
                *table = *tail;
                *tail = swap;
            }
            return;
        }

        if (size == 4)
        {
            lo = table;
            mid = tail;
            gt = tail;
            hi = tail - 1;
        }
        else if (size < 40)
        {
            mid = &table[size >> 1];

            if (sortCompare(table[0], *tail) > 0)
            {
                if (sortCompare(table[0], *mid) < 0)
                {
                    swap = *tail;
                    *tail = *mid;
                    *mid = table[0];
                    table[0] = swap;
                }
                else if (sortCompare(*mid, *tail) < 0)
                {
                    swap = table[0];
                    table[0] = *mid;
                    *mid = *tail;
                    *tail = swap;
                }
                else
                {
                    swap = table[0];
                    table[0] = *tail;
                    *tail = swap;
                }
            }
            else
            {
                if (sortCompare(table[0], *mid) > 0)
                {
                    swap = table[0];
                    table[0] = *mid;
                    *mid = swap;
                }
                else if (sortCompare(*mid, *tail) > 0)
                {
                    swap = *mid;
                    *mid = *tail;
                    *tail = swap;
                }
            }
            if (size == 3)
            {
                return;
            }
            lo = table + 1;
            gt = tail;
            hi = tail - 1;
        }
        else
        {
            // Select a pivot from an evenly spaced sample for larger partitions.
            mask = 0xffffffff;
            step = 32;
            i = 63;
            while (mask != 0)
            {
                half = step >> 1;
                j = mask & size;
                mask &= mask << ((half == 0) ? 1 : half);
                if (j != 0)
                {
                    i -= step;
                }
                else
                {
                    mask >>= step;
                }
                step = half;
            }
            bitCount = (i > 32) ? 0 : 32 - i;

            if (bitCount & 1)
            {
                sampleCount = 1 << (bitCount >> 1);
            }
            else
            {
                sampleCount = (s32) size >> (bitCount >> 1);
            }

            stride = size / sampleCount;
            mid = &table[(sampleCount / 2) * stride];
            tail = &table[(sampleCount - 1) * stride];
            start = table;

            for (;;)
            {
                lo = start;
                gt = tail;
                hi = tail;
                pivot = &start[(tail - start) / 2 / stride * stride];

            sel_scan:
                while (hi >= lo)
                {
                    order = sortCompare(*hi, *pivot);
                    if (order > 0)
                    {
                        gt = hi;
                    }
                    else if (order < 0)
                    {
                        goto sel_lscan;
                    }
                    hi -= stride;
                }
                goto sel_done;

            sel_lscan:
                while (lo < hi)
                {
                    order = sortCompare(*lo, *pivot);
                    if (order >= 0)
                    {
                        swap = *lo;
                        *lo = *hi;
                        *hi = swap;

                        if (order > 0)
                        {
                            gt = hi;
                        }
                        else
                        {
                            pivot = hi;
                        }

                        lo += stride;
                        hi -= stride;
                        goto sel_scan;
                    }
                    lo += stride;
                }
            sel_done:
                if (gt < pivot)
                {
                    swap = *gt;
                    *gt = *pivot;
                    *pivot = swap;
                    gt += stride;
                }

                if (gt <= mid)
                {
                    start = gt;
                }
                else if (hi >= mid)
                {
                    tail = hi;
                }
                else
                {
                    break;
                }

                if (start >= tail)
                {
                    break;
                }
            }
            lo = table;
            tail = end;
            gt = end;
            hi = end;
        }
    scan:
        while (hi >= lo)
        {
            order = sortCompare(*hi, *mid);
            if (order > 0)
            {
                gt = hi;
            }
            else if (order < 0)
            {
                goto lscan;
            }
            hi--;
        }
        goto done;

    lscan:
        while (lo < hi)
        {
            order = sortCompare(*lo, *mid);

            if (order >= 0)
            {
                swap = *lo;
                *lo = *hi;
                *hi = swap;
                if (order > 0)
                {
                    gt = hi;
                }
                else
                {
                    mid = hi;
                }
                lo++;
                hi--;
                goto scan;
            }

            lo++;
        }

    done:
        if (gt < mid)
        {
            swap = *gt;
            *gt++ = *mid;
            *mid = swap;
        }

        if (hi - table < tail - gt)
        {
            lo = hi;
            hi = table;
            table = gt;
        }
        else
        {
            lo = tail;
            tail = hi;
            hi = gt;
        }

        size = (size_t) (tail - table) + 1;

        if (lo > hi)
        {
            fsort(hi, (size_t) (lo - hi) + 1);
        }
    }
    while (size > 1);
}

// Adapted from doldecomp/ttyd via pliplupp. See LICENSE-ttyd.txt (MIT).
void qqsort(char * list, size_t nel, size_t size, SortCompare * compare)
{
    char * dst;
    char ** index;
    u32 i;
    char ** slot;
    char * current;
    u32 j;
    char ** ptr;
    char * src;
    char ** table = sortTable;
    char * buffer = sortBuffer;

    SPM_ASSERT_(534, nel < MAX_ELEMENT, "要素数が多すぎてバッファが足りません");
    SPM_ASSERT_(535, size < MAX_ELEMENT_SIZE, "１要素のサイズが大きくてバッファが足りません");

    sortCompare = compare;

    if (nel <= 1)
    {
        return;
    }

    src = list;
    ptr = table;
    j = 0;
    while (j++ < nel)
    {
        *ptr++ = src;
        src += size;
    }

    fsort((void **) table, nel);

    // Apply each permutation cycle using one element of scratch space.
    dst = list;
    index = table;
    i = 0;
    while (i++ < nel)
    {
        if (*index)
        {
            slot = index;
            if (*slot != dst)
            {
                memcpy(buffer, current = dst, size);
                do
                {
                    memcpy(current, *slot, size);
                    current = *slot;
                    *slot = NULL;
                    slot = &table[(u32) (current - list) / size];
                }
                while (*slot != dst);
                memcpy(current, buffer, size);
                *slot = NULL;
            }
        }
        dst += size;
        index++;
    }
}

static u32 _rand_advance()
{
    randomSeed = randomSeed * 0x5d588b65 + 1;
    return randomSeed;
}

static f32 _frand()
{
    return irand(SYSTEM_RAND_MAX) / (f32) SYSTEM_RAND_MAX;
}

static s32 _rand(s32 max) // always inlined
{
    u32 divisor;
    u32 res;

    divisor = 0xffffffff;
    divisor /= (max + 1);
    if (divisor < 1)
        divisor = 1;

    do
    {
        res = _rand_advance() / divisor;
    }
    while (res >= max + 1);

    return (s32) res;
}

s32 rand()
{
    return irand(SYSTEM_RAND_MAX);
}

s32 irand(s32 max)
{
    // This isn't converted back to being negative on return
    max = abs(max);

    if (max == 0)
    {
        // 0 will always result in zero
        return 0;
    }
    else if (max == 1)
    {
        // Special case for 1
        // 0-500 is 0, 501-1000 is 1
        if (_rand(1000) <= 500)
            return 0;
        else
            return 1;
    }
    else if (max == 100)
    {
        // Special case for 100
        // Selected from 0-1009 and divided by 10 (rounding down)
        return _rand(1009) / 10;
    }
    else
    {
        // Calculate value in requested range
        return _rand(max);
    }
}

f32 frand(f32 limit)
{
    return limit * _frand();
}

void sysRandInit()
{
    randomSeed = (u32) OSGetTime();
}

u16 sysGetToken()
{
    static u16 token = 0;

    if (++token >= 0xe000)
        token = 0;

    return token;
}

void sysWaitDrawSync()
{
    u16 curToken;
    OSTick startTick;

    curToken = sysGetToken();
    startTick = OSGetTick();

    if (__mapdrv_make_dl)
        return;

    GXSetDrawSync(curToken);
    while (GXReadDrawSync() != curToken)
    {
        if (OSTicksToMilliseconds(OSGetTick() - startTick) > 100)
            break;
    }
}

// The use of r11/12 and placement of the return 1 pretty much guarantee inline asm
asm s32 memcmp_as4(register const void * a, register const void * b, register u32 n)
{
    // clang-format off

    // Offset a & b for lwzu
    // Divide n by 4 and move to count register
    subi a, a, 4
    srwi n, n, 2
    subi b, b, 4
    mtctr n

    // Run n/4 times
top:
    // Compare a[i] to b[i]
    lwzu r11, 4 (a)
    lwzu r12, 4 (b)
    cmplw r11, r12
    bne diff

    bdnz top

    // Return 0
    li r3, 0
    blr

    // Return 1
diff:
    li r3, 1
    blr

    // clang-format on
}

// The use of r11/12 pretty much guarantees inline asm
asm void memcpy_as4(register void * dest, register const void * source, register u32 n)
{
    // clang-format off

    // Offset dest & source for stwu/lwzu
    // Divide n by 4 and move to count register
    subi dest, dest, 4
    srwi n, n, 2
    subi source, source, 4
    mtctr n

    // Run n/4 times
top:
    // Copy source[i] to dest[i]
    lwzu r11, 4 (source)
    stwu r11, 4 (dest)

    bdnz top

    blr

    // clang-format on
}

void mtxGetRotationElement(Mtx34 src, Mtx34 dest, char axis1, char axis2)
{
    Vec3 vecX, vecY, vecZ;

    switch (axis1)
    {
        case 'x':
        case 'X':
            vecX.x = src[0][0];
            vecX.y = src[1][0];
            vecX.z = src[2][0];
            PSVECNormalize(&vecX, &vecX);

            switch (axis2)
            {
                case 'z':
                case 'Z':
                    vecZ.x = src[0][2];
                    vecZ.y = src[1][2];
                    vecZ.z = src[2][2];
                    PSVECNormalize(&vecZ, &vecZ);
                    PSVECCrossProduct(&vecZ, &vecX, &vecY);
                    PSVECCrossProduct(&vecX, &vecY, &vecZ);
                    break;

                default:
                    vecY.x = src[0][1];
                    vecY.y = src[1][1];
                    vecY.z = src[2][1];
                    PSVECNormalize(&vecY, &vecY);
                    PSVECCrossProduct(&vecX, &vecY, &vecZ);
                    PSVECCrossProduct(&vecZ, &vecX, &vecY);
                    break;
            }
            break;

        case 'y':
        case 'Y':
            vecY.x = src[0][1];
            vecY.y = src[1][1];
            vecY.z = src[2][1];
            PSVECNormalize(&vecY, &vecY);

            switch (axis2)
            {
                case 'x':
                case 'X':
                    vecX.x = src[0][0];
                    vecX.y = src[1][0];
                    vecX.z = src[2][0];
                    PSVECNormalize(&vecX, &vecX);
                    PSVECCrossProduct(&vecX, &vecY, &vecZ);
                    PSVECCrossProduct(&vecY, &vecZ, &vecX);
                    break;

                default:
                    vecZ.x = src[0][2];
                    vecZ.y = src[1][2];
                    vecZ.z = src[2][2];
                    PSVECNormalize(&vecZ, &vecZ);
                    PSVECCrossProduct(&vecY, &vecZ, &vecX);
                    PSVECCrossProduct(&vecX, &vecY, &vecZ);
                    break;
            }
            break;

        default:
            vecZ.x = src[0][2];
            vecZ.y = src[1][2];
            vecZ.z = src[2][2];
            PSVECNormalize(&vecZ, &vecZ);

            switch (axis2)
            {
                case 'y':
                case 'Y':
                    vecY.x = src[0][1];
                    vecY.y = src[1][1];
                    vecY.z = src[2][1];
                    PSVECNormalize(&vecY, &vecY);
                    PSVECCrossProduct(&vecY, &vecZ, &vecX);
                    PSVECCrossProduct(&vecZ, &vecX, &vecY);
                    break;

                default:
                    vecX.x = src[0][0];
                    vecX.y = src[1][0];
                    vecX.z = src[2][0];
                    PSVECNormalize(&vecX, &vecX);
                    PSVECCrossProduct(&vecZ, &vecX, &vecY);
                    PSVECCrossProduct(&vecY, &vecZ, &vecX);
                    break;
            }
            break;
    }

    dest[0][0] = vecX.x;
    dest[1][0] = vecX.y;
    dest[2][0] = vecX.z;
    dest[0][1] = vecY.x;
    dest[1][1] = vecY.y;
    dest[2][1] = vecY.z;
    dest[0][2] = vecZ.x;
    dest[1][2] = vecZ.y;
    dest[2][2] = vecZ.z;
    dest[0][3] = 0.0f;
    dest[1][3] = 0.0f;
    dest[2][3] = 0.0f;
}

void mtxGetScaleElement(Mtx34 mtx, Mtx34 out)
{
    Vec3 sp38;
    Vec3 vecX;
    Vec3 vecY;
    Vec3 vecZ;
    Vec3 sp8;

    f32 mag;
    f32 scale;

    vecX.x = mtx[0][0];
    vecX.y = mtx[1][0];
    vecX.z = mtx[2][0];

    mag = PSVecSquareMag(&vecX);
    if (mag > 1.0e-10f)
    {
        scale = sqrtf(1.0f / mag);
        out[0][0] = 1.0f / scale;
        PSVECScale(&vecX, &vecX, scale);

        vecY.x = mtx[0][1];
        vecY.y = mtx[1][1];
        vecY.z = mtx[2][1];
        sp38.x = PSVECDotProduct(&vecX, &vecY);
        PSVECScale(&vecX, &sp8, sp38.x);
        PSVECSubtract(&vecY, &sp8, &vecY);

        mag = PSVecSquareMag(&vecY);
        if (mag > 1.0e-10f)
        {
            scale = sqrtf(1.0f / mag);
            out[0][1] = 1.0f / scale;
            sp38.x *= scale;
            PSVECScale(&vecY, &vecY, scale);

            vecZ.x = mtx[0][2];
            vecZ.y = mtx[1][2];
            vecZ.z = mtx[2][2];
            sp38.z = PSVECDotProduct(&vecY, &vecZ);
            PSVECScale(&vecY, &sp8, sp38.z);
            PSVECSubtract(&vecZ, &sp8, &vecZ);

            sp38.y = PSVECDotProduct(&vecX, &vecZ);
            PSVECScale(&vecX, &sp8, sp38.y);
            PSVECSubtract(&vecZ, &sp8, &vecZ);

            mag = PSVecSquareMag(&vecZ);
            if (mag > 1.0e-10f)
            {
                out[0][2] = sqrtf(mag);
                PSVECCrossProduct(&vecY, &vecZ, &sp8);
                if (PSVECDotProduct(&vecX, &sp8) < 0.0f)
                {
                    out[0][0] *= -1.0f;
                    out[0][1] *= -1.0f;
                    out[0][2] *= -1.0f;
                }
            }
            else
            {
                out[0][2] = 0.0f;
            }
        }
        else
        {
            out[0][1] = 0.0f;
            vecZ.x = mtx[0][2];
            vecZ.y = mtx[1][2];
            vecZ.z = mtx[2][2];
            sp38.y = PSVECDotProduct(&vecX, &vecZ);
            PSVECScale(&vecX, &sp8, sp38.y);
            PSVECSubtract(&vecZ, &sp8, &vecZ);

            mag = PSVecSquareMag(&vecZ);
            if (mag > 1.0e-10f)
                out[0][2] = sqrtf(mag);
            else
                out[0][2] = 0.0f;
        }
    }
    else
    {
        out[0][0] = 0.0f;
        vecY.x = mtx[0][1];
        vecY.y = mtx[1][1];
        vecY.z = mtx[2][1];

        mag = PSVecSquareMag(&vecY);
        if (mag > 1.0e-10f)
        {
            scale = sqrtf(1.0f / mag);
            out[0][1] = 1.0f / scale;
            PSVECScale(&vecY, &vecY, scale);

            vecZ.x = mtx[0][2];
            vecZ.y = mtx[1][2];
            vecZ.z = mtx[2][2];
            sp38.z = PSVECDotProduct(&vecY, &vecZ);
            PSVECScale(&vecY, &sp8, sp38.z);
            PSVECSubtract(&vecZ, &sp8, &vecZ);

            out[0][2] = PSVecMag(&vecZ);
        }
        else
        {
            out[0][1] = 0.0f;
            vecZ.x = mtx[0][2];
            vecZ.y = mtx[1][2];
            vecZ.z = mtx[2][2];

            out[0][2] = PSVecMag(&vecZ);
        }
    }
}

s32 sysMsec2Frame(s32 msec)
{
    return (msec * gp->fps) / 1000;
}

// Possible fake match. The original helper boundaries are uncertain.
static f32 unkInline1(f32 progress, f32 progressMax)
{
    return cosf((3.141592f * progress) / progressMax);
}
static f32 unkInline2(f32 progress, f32 progressMax)
{
    return cosf((1.570796f * progress) / progressMax);
}

f32 intplGetValue(s32 mode, f32 min, f32 max, s32 progress, s32 progressMax)
{
    f32 absMag;
    f32 progressf;
    f32 progressMaxf;
    f32 progressLeft;

    if (progressMax == 0)
        return max;

    progressf = progress;
    progressMaxf = progressMax;
    switch (mode)
    {
        case INTPL_MODE_LINEAR:
            return min + ((progressf * (max - min)) / progressMaxf);

        case INTPL_MODE_QUADRATIC_IN:
            return min + ((SQUARE(progressf) * (max - min)) / SQUARE(progressMaxf));

        case INTPL_MODE_CUBIC_IN:
            return min + ((CUBE(progressf) * (max - min)) / CUBE(progressMaxf));

        case INTPL_MODE_QUARTIC_IN:
            return min + ((QUART(progressf) * (max - min)) / QUART(progressMaxf));

        case INTPL_MODE_COS_SLOW_OVERSHOOT:
            return max -
                   (((progressMaxf - progressf) *
                     ((progressMaxf - progressf) *
                      ((max - min) * cosf(4.0f * (3.141592f * (progressf / progressMaxf)))))) /
                    SQUARE(progressMaxf));

        case INTPL_MODE_COS_FAST_OVERSHOOT:
            return max - (((progressMaxf - progressf) *
                           ((progressMaxf - progressf) *
                            ((max - min) *
                             cosf((4.0f * (3.141592f * (SQUARE(progressf) / progressMaxf))) /
                                  ((15.0f * progressMaxf) / 100.0f))))) /
                          (progressMaxf * progressMaxf));

        case INTPL_MODE_9:
            return max -
                   ((progressf *
                     (progressf * ((max - min) *
                                   cosf((4.0f * (3.141592f * (SQUARE(progressf) / progressMaxf))) /
                                        ((15.0f * progressMaxf) / 100.0f))))) /
                    (progressMaxf * progressMaxf));

        case INTPL_MODE_QUADRATIC_OUT:
            progressLeft = progressMaxf - progressf;
            return min + (max - min) -
                   ((SQUARE(progressLeft) * (max - min)) / SQUARE(progressMaxf));

        case INTPL_MODE_CUBIC_OUT:
            progressLeft = progressMaxf - progressf;
            return (min + (max - min)) - ((CUBE(progressLeft) * (max - min)) / CUBE(progressMaxf));

        case INTPL_MODE_QUARTIC_OUT:
            progressLeft = progressMaxf - progressf;
            return (min + (max - min)) -
                   ((QUART(progressLeft) * (max - min)) / QUART(progressMaxf));

        case INTPL_MODE_COS_BOUNCE:
            absMag = ((progressMaxf - progressf) *
                      ((progressMaxf - progressf) *
                       cosf((4.0f * (3.141592f * (SQUARE(progressf) / progressMaxf)) /
                             ((40.0f * progressMaxf) / 100.0f))))) /
                     SQUARE(progressMaxf);
            if (absMag < 0.0f)
                absMag = -absMag;
            return -((absMag * (max - min)) - max);

        case INTPL_MODE_COS_IN_OUT:
            return ((max - min) * (1.0f - unkInline1(progressf, progressMaxf)) / 2.0f) + min;

        case INTPL_MODE_SIN_OUT:
            return ((max - min) * sinf((1.570796f * progressf) / progressMaxf)) + min;

        case INTPL_MODE_COS_IN:
            return ((max - min) * (1.0f - unkInline2(progressf, progressMaxf))) + min;

        default:
            return ((IntplUserFunc *) mode)(progress, progressMax, min, max);
    }
}
}
