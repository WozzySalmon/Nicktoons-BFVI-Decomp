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
#include "game/AEnemyTypes.h"

extern TClass g_oATurfMonsterClass __asm__("_12ATurfMonster.ms_oClass");
extern TClass g_oAInsectGuardClass __asm__("_12AInsectGuard.ms_oClass");
extern TClass g_oAGreatCarapaceClass __asm__("_14AGreatCarapace.ms_oClass");
extern TClass g_oASavageCabbageClass __asm__("_14ASavageCabbage.ms_oClass");
extern TClass g_oAVortexMonsterClass __asm__("_14AVortexMonster.ms_oClass");

TClass *GetEnemyClass(TINT a_iSquad)
{
    switch (a_iSquad) {
    case ENEMYTYPE_SandGruntMelee:
        return &ASandGruntMelee::ms_oClass;
    case ENEMYTYPE_SandGruntMissile:
        return &ASandGruntMissile::ms_oClass;
    case ENEMYTYPE_SandMonster:
        return &ASandMonster::ms_oClass;
    case ENEMYTYPE_TurfGruntMelee:
        return &ATurfGruntMelee::ms_oClass;
    case ENEMYTYPE_TurfMonster:
        return &g_oATurfMonsterClass;
    case ENEMYTYPE_RockMonster:
        return &ARockMonster::ms_oClass;
    case ENEMYTYPE_VolcanicGruntMelee:
        return &AVolcanicGruntMelee::ms_oClass;
    case ENEMYTYPE_VolcanicGruntMissile:
        return &AVolcanicGruntMissile::ms_oClass;
    case ENEMYTYPE_InsectGuard:
        return &g_oAInsectGuardClass;
    case ENEMYTYPE_FuriousFlora:
        return &AFuriousFlora::ms_oClass;
    case ENEMYTYPE_CrustyArmoured:
        return &ACrustyArmoured::ms_oClass;
    case ENEMYTYPE_DamnBird:
        return &ADamnBird::ms_oClass;
    case ENEMYTYPE_OozeSandGrunt:
        return &AOozeSandGrunt::ms_oClass;
    case ENEMYTYPE_OozeTurfGrunt:
        return &AOozeTurfGrunt::ms_oClass;
    case ENEMYTYPE_GreatCarapace:
        return &g_oAGreatCarapaceClass;
    case ENEMYTYPE_SavageCabbage:
        return &g_oASavageCabbageClass;
    case ENEMYTYPE_VortexMonster:
        return &g_oAVortexMonsterClass;
    case ENEMYTYPE_WildBoar:
        return &AWildBoar::ms_oClass;
    case ENEMYTYPE_VegieBrute:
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
