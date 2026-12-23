// The kinds of ground (OpenToshi's CollisionSurfaces).
#include <new>
#include "game/TUnk7F0BE9A4.h"

TUnk7F0BE9A4::Surface g_aSurfaces[8] = {
    {0, 0, "surface_dust(default)"}, {1, 1, "surface_rock"},  {2, 2, "surface_sand"},  {3, 3, "surface_goo"},
    {4, 4, "surface_water"},         {5, 5, "surface_metal"}, {6, 6, "surface_grass"}, {7, 7, "surface_wood"},
};

const TUnk7F0BE9A4::Surface *Unk7F086C1C(TINT a_iSurface)
{
    for (TINT i = 0; i < 8; i++) {
        TINT iFlag = 1 << (i + 8);
        if (a_iSurface & iFlag)
            return &g_aSurfaces[i];
    }
    return &g_aSurfaces[0];
}

const TUnk7F0BE9A4::Surface *Unk7F086C60()
{
    return &g_aSurfaces[0];
}
