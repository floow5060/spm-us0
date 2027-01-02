// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>
#include <spm/camdrv.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

extern "C" {

extern const f32 lbl_1_rodata_4AD24[];
EffEntry * fn_800BD574(s32 type, f32 x, f32 y, f32 z);
EffEntry * fn_8024CABC(s32 type, f32 x, f32 y, f32 z, f32 scale, s32 cameraId);

void fn_1_5D974(ArcadeLives * lives, ArcadeLifeIcon * icon, f32 delta);

void fn_1_5D974(ArcadeLives * lives, ArcadeLifeIcon * icon, f32 delta)
{
    switch (icon->state)
    {
        case 0:
            break;
        case 0x100:
            icon->state++;
            icon->elapsed = lbl_1_rodata_4AD24[1];
            icon->scale = (Vec3){0.0f, 0.0f, 0.0f};
            // fall through
        case 0x101:
            icon->elapsed += delta;
            if (icon->elapsed > lbl_1_rodata_4AD24[6] + lbl_1_rodata_4AD24[7] * icon->index)
            {
                icon->state++;
                icon->elapsed = lbl_1_rodata_4AD24[1];
                Vec3 position = icon->position;
                position.x += lives->position.x;
                position.y += lives->position.y;
                position.z += lives->position.z;
                fn_800BD574(1, position.x, position.y, position.z);
                if (lives->sound != NULL)
                    spsndSFXOn(lives->sound);
            }
            break;
        case 0x102:
            icon->elapsed += delta;
            if (icon->elapsed >= lbl_1_rodata_4AD24[8])
                icon->elapsed = lbl_1_rodata_4AD24[8];
            if (icon->elapsed <= lbl_1_rodata_4AD24[5])
                icon->scale.x = lbl_1_rodata_4AD24[1];
            else
                icon->scale.x = intplGetValue(INTPL_MODE_CUBIC_OUT, lbl_1_rodata_4AD24[1], lbl_1_rodata_4AD24[9],
                    (s32) (lbl_1_rodata_4AD24[10] * (icon->elapsed - lbl_1_rodata_4AD24[5])), 768);
            icon->scale.y = icon->scale.z = icon->scale.x;
            if (icon->elapsed >= lbl_1_rodata_4AD24[8])
                icon->state = 0x200;
            break;
        case 0x200:
            break;
        case 0x300:
            icon->state++;
            icon->elapsed = lbl_1_rodata_4AD24[1];
            fn_8024CABC(1, icon->position.x + lives->position.x,
                icon->position.y + lives->position.y, icon->position.z + lives->position.z,
                lbl_1_rodata_4AD24[9], CAM_ID_2D);
            // fall through
        case 0x301:
            icon->elapsed += delta;
            if (icon->elapsed >= lbl_1_rodata_4AD24[11])
                icon->elapsed = lbl_1_rodata_4AD24[11];
            icon->scale.x = intplGetValue(INTPL_MODE_CUBIC_OUT, lbl_1_rodata_4AD24[9], lbl_1_rodata_4AD24[1],
                (s32) (lbl_1_rodata_4AD24[10] * icon->elapsed), 768);
            icon->scale.y = icon->scale.z = icon->scale.x;
            if (icon->elapsed >= lbl_1_rodata_4AD24[11])
                icon->state = 0;
            break;
        case 0x400:
            icon->state++;
            icon->elapsed = lbl_1_rodata_4AD24[1];
            icon->scale = (Vec3){0.0f, 0.0f, 0.0f};
            // fall through
        case 0x401:
            break;
        case 0x500:
            icon->state++;
            icon->elapsed = lbl_1_rodata_4AD24[1];
            // fall through
        case 0x501:
            icon->elapsed += delta;
            if (icon->elapsed >= lbl_1_rodata_4AD24[11])
                icon->elapsed = lbl_1_rodata_4AD24[11];
            icon->scale.x = intplGetValue(INTPL_MODE_CUBIC_OUT, lbl_1_rodata_4AD24[1], lbl_1_rodata_4AD24[9],
                (s32) (lbl_1_rodata_4AD24[10] * icon->elapsed), 768);
            icon->scale.y = icon->scale.z = icon->scale.x;
            if (icon->elapsed >= lbl_1_rodata_4AD24[11])
                icon->state = 0x200;
            break;
    }
}

}
