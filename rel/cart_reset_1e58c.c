// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/cart.h>
#include <spm/mario.h>

extern "C" {

void fn_1_1E58C(EvtEntry * script, s32 route);

void fn_1_1E58C(EvtEntry * script, s32 route)
{
    MarioWork * mario = marioGetPtr();
    mario->gravUnitRight = (Vec3){1.0f, 0.0f, 0.0f};
    mario->gravUnitUp = (Vec3){0.0f, 1.0f, 0.0f};
    mario->gravUnitForward = (Vec3){0.0f, 0.0f, 1.0f};
    PSVECAdd(&mario->position, &mario->modelTranslation, &mario->position);
    mario->modelTranslation = (Vec3){0.0f, 0.0f, 0.0f};

    lbl_1_bss_2E0->flags = 0;
    switch (route)
    {
        case 1:
            lbl_1_bss_2E0->route = 1;
            lbl_1_bss_2E0->routeDirection = (Vec3){1.0f, 0.0f, 0.0f};
            evtSetValue(script, GSW(357), 1);
            break;
        case 0:
            lbl_1_bss_2E0->route = 0;
            lbl_1_bss_2E0->routeDirection = (Vec3){-1.0f, 0.0f, 0.0f};
            evtSetValue(script, GSW(357), 0);
            break;
    }
}

}
