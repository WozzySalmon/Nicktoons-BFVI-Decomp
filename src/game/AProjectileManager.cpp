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
#include "game/AAssetStreaming.h"
#include "game/AProjectileBubble.h"
#include "game/AProjectileCoconutNuke.h"
#include "game/AProjectileCrustyBoomerang.h"
#include "game/AProjectileDebris.h"
#include "game/AProjectileEctoBolt.h"
#include "game/AProjectileGenOoze.h"
#include "game/AProjectileGroundEruption.h"
#include "game/AProjectileOozeGroundEruption.h"
#include "game/AProjectileOozeSpit.h"
#include "game/AProjectilePeeler.h"
#include "game/AProjectileRipZipper.h"
#include "game/AProjectileSavageCabbage.h"
#include "game/AProjectileSavageCabbageOoze.h"
#include "game/AProjectileSeedPod.h"
#include "game/AProjectileThrowingStar.h"
#include "game/AProjectileTurretCrystal.h"
#include "game/AProjectileTurretFish.h"
#include "game/AProjectileTurretOoze.h"
#include "game/AProjectileVegieBruteSeedPod.h"
#include "game/AProjectileVolcanicGrunt.h"
#include "game/AProjectileVortexOozeBall.h"
#include "game/AProjectileWandaStar.h"
#include "game/ASandGruntBall.h"
#include "game/ASandGruntBall2.h"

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

void AProjectileManager::StartLoading(const TCHAR *a_szFileName)
{
    m_pResource = static_cast<ATRBLoaderJob *>(AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB));
    m_pResource->InitJob(new TTRB(), a_szFileName);
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pResource);
}

TBOOL AProjectileManager::UpdateLoading()
{
    if (m_pResource != TNULL && m_pResource->IsFinished()) {
        m_pTRB = m_pResource->GetTRB();
        m_pData = (Data *)m_pTRB->GetSymbolAddress("Main");
        if (m_pData != TNULL) {
            TParticleEffectManager *pEffectManager = TParticleSystem::GetSingleton()->GetEffectManager();
            for (TUINT i = 0; i < PROJECTILETYPE_Count; i++) {
                if (m_pData->m_aTypes[i].m_szParticleEffect != TNULL)
                    m_pData->m_aTypes[i].m_iParticleEffect =
                        pEffectManager->FindEffect(m_pData->m_aTypes[i].m_szParticleEffect);
            }
            AAssetStreaming::ms_pSingleton->FreeJob(m_pResource);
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
    case PROJECTILETYPE_SandGruntBall: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new ASandGruntBall();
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
    case PROJECTILETYPE_VolcanicGrunt: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new AProjectileVolcanicGrunt();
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
    case PROJECTILETYPE_SandGruntBall2: {
        ppProjectiles = new AProjectile *[a_uiSize];
        for (TUINT i = 0; i < a_uiSize; i++)
            ppProjectiles[i] = new ASandGruntBall2();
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
