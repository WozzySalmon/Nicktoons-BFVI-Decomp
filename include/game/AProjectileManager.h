#ifndef GAME_APROJECTILEMANAGER_H
#define GAME_APROJECTILEMANAGER_H

#include "toshi/TSingleton.h"

class AProjectile;
class AProjectilePool;
class TTRB;
class ATRBLoaderJob;

// The projectile types, named after the classes AProjectileManager makes for
// them.
enum PROJECTILETYPE {
    PROJECTILETYPE_SandGruntBall,
    PROJECTILETYPE_CoconutNuke,
    PROJECTILETYPE_EctoBolt,
    PROJECTILETYPE_CrustyBoomerang,
    PROJECTILETYPE_Bubble,
    PROJECTILETYPE_GroundEruption,
    PROJECTILETYPE_OozeSpit,
    PROJECTILETYPE_Debris,
    PROJECTILETYPE_WandaStar,
    PROJECTILETYPE_Peeler,
    PROJECTILETYPE_ThrowingStar,
    PROJECTILETYPE_SeedPod,
    PROJECTILETYPE_VolcanicGrunt,
    PROJECTILETYPE_TurretFish,
    PROJECTILETYPE_TurretOoze,
    PROJECTILETYPE_TurretCrystal,
    PROJECTILETYPE_GenOoze,
    PROJECTILETYPE_SavageCabbage,
    PROJECTILETYPE_SandGruntBall2,
    PROJECTILETYPE_OozeGroundEruption,
    PROJECTILETYPE_VegieBruteSeedPod,
    PROJECTILETYPE_VortexOozeBall,
    PROJECTILETYPE_SavageCabbageOoze,
    PROJECTILETYPE_RipZipper,
    PROJECTILETYPE_Count
};

// Owns the pools of projectiles of all types (OpenToshi's, with the
// projectiles' data file here), 0x74 bytes. Code in game/AProjectileManager.cpp.
class AProjectileManager : public TSingleton<AProjectileManager> {
public:
    // The "Main" symbol of the data file.
    struct Data {
        // The data of one type (0x14 bytes); the names are TNULL if it has none.
        struct Type {
            const TCHAR *m_szFlyingFX;       // 0x00: compositions
            const TCHAR *m_szLaunchFX;       // 0x04
            const TCHAR *m_szParticleEffect; // 0x08
            const TCHAR *m_szHitFX;          // 0x0C
            TINT m_iParticleEffect;          // 0x10: its number, set after loading
        };

        TINT m_iNumTypes;                  // 0x0: 24, as PROJECTILETYPE_Count; not read
        Type m_aTypes[PROJECTILETYPE_Count]; // 0x04
    };

    AProjectileManager();
    virtual ~AProjectileManager();

    // Starts loading the data file.
    void StartLoading(const TCHAR *a_szFileName);
    // TTRUE once the data file is loaded.
    TBOOL UpdateLoading();
    void DeletePools();
    // Makes the pool of a_eType, if it has none yet.
    void InitPool(TINT a_eType, TUINT a_uiSize);
    // A free projectile of the type's pool, or TNULL.
    AProjectile *CreateProjectile(TINT a_eType);
    void Tick(TFLOAT a_fDeltaTime);

    AProjectilePool *m_apPools[PROJECTILETYPE_Count]; // 0x04
    ATRBLoaderJob *m_pResource;                        // 0x64: while loading
    TTRB *m_pTRB;                                     // 0x68
    Data *m_pData;                                    // 0x6C
    // 0x70: vtable
};

#endif
