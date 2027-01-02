// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mobjdrv.h>
#include <spm/hitdrv.h>

extern "C" {

void fn_1_7D68(const char * name, Vec3 * minOut, Vec3 * maxOut);

void fn_1_7D68(const char * name, Vec3 * minOut, Vec3 * maxOut)
{
    MobjEntry * obj = mobjNameToPtrNoAssert(name);
    Vec3 min, max;
    *minOut = (Vec3) {1000.0f, 1000.0f, 1000.0f};
    *maxOut = (Vec3) {-1000.0f, -1000.0f, -1000.0f};
    if (obj == NULL)
    {
        *minOut = (Vec3) {0.0f, 0.0f, 0.0f};
        *maxOut = (Vec3) {0.0f, 0.0f, 0.0f};
        return;
    }
    for (s32 i = 0; i < 3; i++)
    {
        if (obj->joints[i].hitObj && !(hitGetAttr(obj->joints[i].hitObj) & 0x40000000))
        {
            func_80070790(obj->joints[i].name, &min, &max);
            if (min.x < minOut->x)
                minOut->x = min.x;
            if (min.y < minOut->y)
                minOut->y = min.y;
            if (min.z < minOut->z)
                minOut->z = min.z;
            if (max.x > maxOut->x)
                maxOut->x = max.x;
            if (max.y > maxOut->y)
                maxOut->y = max.y;
            if (max.z > maxOut->z)
                maxOut->z = max.z;
        }
    }
}

}
