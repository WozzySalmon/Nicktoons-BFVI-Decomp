// Unit 0x7F15DDE0-0x7F15EB88: AProjectileManager, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TTRB.h"
#include "game/AProjectile.h"
#include "game/AProjectileManager.h"
#include "game/AProjectilePool.h"
#include "game/TUnk7F005200.h"
#include "game/TUnk80135080.h"

// The resource loader.
extern TUnk80135080 *lbl_80135080 __asm__("lbl_80135080");

// The projectile classes, only their sizes and constructors: each is written
// in its own file.
#define PROJECTILE_CLASS(CLASS, SIZE, CONSTRUCTOR)      \
    class CLASS : public AProjectile {                  \
    public:                                             \
        CLASS CONSTRUCTOR;                              \
        virtual ~CLASS();                               \
        virtual void Unk7F15CD84(TObject *a_pUnk);      \
        virtual void Unk7F15CF50(TFLOAT a_fDeltaTime);  \
        virtual void Unk7F15D2D4(TINT a_iUnk);          \
        TUINT8 m_aUnk08[SIZE - 0x8];                    \
    }

PROJECTILE_CLASS(TUnk7F168020, 0x2f0, ());
PROJECTILE_CLASS(AProjectileCoconutNuke, 0x2f0, ());
PROJECTILE_CLASS(AProjectileEctoBolt, 0x2e0, ());
PROJECTILE_CLASS(AProjectileCrustyBoomerang, 0x340, () __asm__("__26AProjectileCrustyBoomerang"));
PROJECTILE_CLASS(AProjectileBubble, 0x2e0, () __asm__("fn_7F156590"));
PROJECTILE_CLASS(AProjectileGroundEruption, 0x710, (const TCHAR *a_szEffect, TINT a_iUnk));
PROJECTILE_CLASS(AProjectileOozeSpit, 0x2e0, () __asm__("fn_7F167D98"));
PROJECTILE_CLASS(AProjectileDebris, 0x300, () __asm__("fn_7F157980"));
PROJECTILE_CLASS(AProjectileWandaStar, 0x2e0, ());
PROJECTILE_CLASS(AProjectilePeeler, 0x2e0, () __asm__("fn_7F1592D4"));
PROJECTILE_CLASS(AProjectileThrowingStar, 0x2e0, ());
PROJECTILE_CLASS(AProjectileSeedPod, 0x2f0, (TINT a_eType));
PROJECTILE_CLASS(TUnk7F168878, 0x2f0, ());
PROJECTILE_CLASS(AProjectileTurretFish, 0x2f0, ());
PROJECTILE_CLASS(AProjectileTurretOoze, 0x2f0, ());
PROJECTILE_CLASS(AProjectileTurretCrystal, 0x2f0, ());
PROJECTILE_CLASS(AProjectileGenOoze, 0x2f0, ());
PROJECTILE_CLASS(AProjectileSavageCabbage, 0x300, () __asm__("fn_7F1599C4"));
PROJECTILE_CLASS(TUnk7F167CB0, 0x2f0, () __asm__("fn_7F167CB0"));
PROJECTILE_CLASS(AProjectileOozeGroundEruption, 0x710, ());
PROJECTILE_CLASS(AProjectileVegieBruteSeedPod, 0x2f0, ());
PROJECTILE_CLASS(AProjectileVortexOozeBall, 0x2f0, () __asm__("fn_7F15BBDC"));
PROJECTILE_CLASS(AProjectileSavageCabbageOoze, 0x2f0, ());
PROJECTILE_CLASS(AProjectileRipZipper, 0x2e0, ());

template <>
AProjectileManager *TSingleton<AProjectileManager>::ms_pSingleton = TNULL;

AProjectileManager::AProjectileManager()
{
    m_pResource = TNULL;
    m_pData = TNULL;
    for (TUINT i = 0; i < PROJECTILETYPE_Count; i++)
        m_apPools[i] = TNULL;
}

AProjectileManager::~AProjectileManager()
{
    for (TUINT i = 0; i < PROJECTILETYPE_Count; i++) {
        if (m_apPools[i])
            delete m_apPools[i];
    }
    m_pData = TNULL;
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = TNULL;
}

void AProjectileManager::Unk7F15DEC8(const TCHAR *a_szFileName)
{
    m_pResource = lbl_80135080->Unk7F005464(3);
    m_pResource->Unk7F0063A0(new TTRB(), a_szFileName);
    lbl_80135080->Unk7F005838(m_pResource);
}

TBOOL AProjectileManager::Unk7F15DF3C()
{
    if (m_pResource != TNULL && m_pResource->m_pUnk08 != TNULL) {
        m_pTRB = m_pResource->m_pUnk20;
        m_pData = (Data *)m_pTRB->GetSymbolAddress("Main");
        if (m_pData != TNULL) {
            TParticleEffectManager *pEffectManager = TParticleSystem::GetSingleton()->GetEffectManager();
            for (TUINT i = 0; i < PROJECTILETYPE_Count; i++) {
                if (m_pData->m_aTypes[i].m_szParticleEffect != TNULL)
                    m_pData->m_aTypes[i].m_iParticleEffect =
                        pEffectManager->FindEffect(m_pData->m_aTypes[i].m_szParticleEffect);
            }
            lbl_80135080->Unk7F005490(m_pResource);
            m_pResource = TNULL;
            return TTRUE;
        }
    }
    return TFALSE;
}

void AProjectileManager::DeletePools()
{
    for (TUINT i = 0; i < PROJECTILETYPE_Count; i++) {
        if (m_apPools[i]) {
            delete m_apPools[i];
            m_apPools[i] = TNULL;
        }
    }
}

void AProjectileManager::InitPool(TINT a_eType, TUINT a_uiSize)
{
    if (m_apPools[a_eType] != TNULL)
        return;

    AProjectile **ppProjectiles = TNULL;
    switch (a_eType) {
    case PROJECTILETYPE_Unk7F168020: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new TUnk7F168020();
        break;
    }
    case PROJECTILETYPE_CoconutNuke: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileCoconutNuke();
        break;
    }
    case PROJECTILETYPE_EctoBolt: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileEctoBolt();
        break;
    }
    case PROJECTILETYPE_CrustyBoomerang: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileCrustyBoomerang();
        break;
    }
    case PROJECTILETYPE_Bubble: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileBubble();
        break;
    }
    case PROJECTILETYPE_GroundEruption: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileGroundEruption("FXC_TurfGruntMelee", 5);
        break;
    }
    case PROJECTILETYPE_OozeSpit: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileOozeSpit();
        break;
    }
    case PROJECTILETYPE_Debris: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileDebris();
        break;
    }
    case PROJECTILETYPE_WandaStar: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileWandaStar();
        break;
    }
    case PROJECTILETYPE_Peeler: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectilePeeler();
        break;
    }
    case PROJECTILETYPE_ThrowingStar: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileThrowingStar();
        break;
    }
    case PROJECTILETYPE_Unk7F168878: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new TUnk7F168878();
        break;
    }
    case PROJECTILETYPE_SeedPod: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileSeedPod(PROJECTILETYPE_SeedPod);
        break;
    }
    case PROJECTILETYPE_TurretFish: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileTurretFish();
        break;
    }
    case PROJECTILETYPE_TurretOoze: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileTurretOoze();
        break;
    }
    case PROJECTILETYPE_TurretCrystal: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileTurretCrystal();
        break;
    }
    case PROJECTILETYPE_GenOoze: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileGenOoze();
        break;
    }
    case PROJECTILETYPE_SavageCabbage: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileSavageCabbage();
        break;
    }
    case PROJECTILETYPE_Unk7F167CB0: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new TUnk7F167CB0();
        break;
    }
    case PROJECTILETYPE_OozeGroundEruption: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileOozeGroundEruption();
        break;
    }
    case PROJECTILETYPE_VegieBruteSeedPod: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileVegieBruteSeedPod();
        break;
    }
    case PROJECTILETYPE_VortexOozeBall: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileVortexOozeBall();
        break;
    }
    case PROJECTILETYPE_SavageCabbageOoze: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileSavageCabbageOoze();
        break;
    }
    case PROJECTILETYPE_RipZipper: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileRipZipper();
        break;
    }
    }
    m_apPools[a_eType] = new AProjectilePool(ppProjectiles, a_uiSize);
}

AProjectile *AProjectileManager::CreateProjectile(TINT a_eType)
{
    return m_apPools[a_eType]->GetFreeProjectile();
}

void AProjectileManager::Tick(TFLOAT a_fDeltaTime)
{
    for (TUINT i = 0; i < PROJECTILETYPE_Count; i++) {
        if (m_apPools[i])
            m_apPools[i]->Tick(a_fDeltaTime);
    }
}

// A stand-in for a function the linker removed (TSTRIPPED). Only its
// constant, -1.0f, is left.
static TSTRIPPED TFLOAT AProjectileManager_Stripped()
{
    return -1.0f;
}
