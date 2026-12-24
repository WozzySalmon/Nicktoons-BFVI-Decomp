// Unit 0x7F0D7710-0x7F0D78AC: the classes of the enemies by their squad number.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACrustyArmoured.h"
#include "game/ADamnBird.h"
#include "game/AFuriousFlora.h"
#include "game/AOozeSandGrunt.h"
#include "game/AOozeTurfGrunt.h"
#include "game/ARockMonster.h"
#include "game/ASandGruntMelee.h"
#include "game/ASandGruntMissile.h"
#include "game/ASandMonster.h"
#include "game/ATurfGruntMelee.h"
#include "game/AVegieBrute.h"
#include "game/AVolcanicGruntMelee.h"
#include "game/AVolcanicGruntMissile.h"
#include "game/AWildBoar.h"

extern TClass g_oATurfMonsterClass __asm__("_12ATurfMonster.ms_oClass");
extern TClass g_oAInsectGuardClass __asm__("_12AInsectGuard.ms_oClass");
extern TClass g_oAGreatCarapaceClass __asm__("_14AGreatCarapace.ms_oClass");
extern TClass g_oASavageCabbageClass __asm__("_14ASavageCabbage.ms_oClass");
extern TClass g_oAVortexMonsterClass __asm__("_14AVortexMonster.ms_oClass");

TClass *GetEnemyClass(TINT a_iSquad)
{
    switch (a_iSquad) {
    case 0:
        return &ASandGruntMelee::ms_oClass;
    case 1:
        return &ASandGruntMissile::ms_oClass;
    case 2:
        return &ASandMonster::ms_oClass;
    case 3:
        return &ATurfGruntMelee::ms_oClass;
    case 5:
        return &g_oATurfMonsterClass;
    case 6:
        return &ARockMonster::ms_oClass;
    case 7:
        return &AVolcanicGruntMelee::ms_oClass;
    case 8:
        return &AVolcanicGruntMissile::ms_oClass;
    case 9:
        return &g_oAInsectGuardClass;
    case 10:
        return &AFuriousFlora::ms_oClass;
    case 11:
        return &ACrustyArmoured::ms_oClass;
    case 12:
        return &ADamnBird::ms_oClass;
    case 13:
        return &AOozeSandGrunt::ms_oClass;
    case 14:
        return &AOozeTurfGrunt::ms_oClass;
    case 19:
        return &g_oAGreatCarapaceClass;
    case 20:
        return &g_oASavageCabbageClass;
    case 21:
        return &g_oAVortexMonsterClass;
    case 22:
        return &AWildBoar::ms_oClass;
    case 23:
        return &AVegieBrute::ms_oClass;
    default:
        return TNULL;
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT Unk7F0D7710_Stripped()
{
    return -1.0f;
}
