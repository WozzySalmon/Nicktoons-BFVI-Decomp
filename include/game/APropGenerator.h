#ifndef GAME_APROPGENERATOR_H
#define GAME_APROPGENERATOR_H

#include "game/AFXCompositionInstance.h"
#include "game/AProp.h"

class APropTriggerConstantEnemy;
class AShakerComponent;

// A machine that fires the enemies of an APropTriggerConstantEnemy into the
// level (0x340 bytes). Code in game/Unk7F136790.cpp.
class APropGenerator : public AProp {
    TDECLARE_CLASS();

public:
    // m_eState
    enum {
        STATE_Spawning = 0,
        STATE_Idle = 1,
        STATE_Firing = 2,
        STATE_Dying = 3,
        STATE_Dead = 4, // until it comes back
        STATE_Hit = 5,
    };

    APropGenerator() __asm__("fn_7F136800");
    virtual ~APropGenerator();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F1370B0");
    virtual void Unk7F0C27F4() __asm__("fn_7F136B7C");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("Unk7F136998__14APropGeneratorPv");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F136CCC");
    virtual TINT Unk7F0C29AC() __asm__("fn_7F1374F8");
    virtual TINT Unk7F0C29B4() __asm__("fn_7F1374F0");
    virtual TBOOL IsIdle() __asm__("fn_7F13750C");

    void Fire(const TVector4 &a_rcTarget) __asm__("fn_7F136E4C");
    void SetState(TINT a_eState) __asm__("fn_7F137350");
    // Whether it works: idle, firing or hit.
    TBOOL IsWorking() const TSTRIPPED;
    TINT GetState() const TSTRIPPED;
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TBOOL m_bInvulnerable;                  // 0x140
    TBOOL m_bRespawn;                       // 0x144
    TINT m_eState;                          // 0x148
    TINT m_iSpawnAnim;                      // 0x14C
    TINT m_iIdleAnim;                       // 0x150
    TINT m_iFireAnim;                       // 0x154
    TINT m_iDestroyAnim;                    // 0x158
    TINT m_iHitAnim;                        // 0x15C
    TINT m_iMaxHitPoints;                   // 0x160
    TINT m_iHitPoints;                      // 0x164
    TFLOAT m_fRespawnDelay;                 // 0x168
    TFLOAT m_fRespawnTimer;                 // 0x16C
    TFLOAT m_fMissileVelocity;              // 0x170
    TFLOAT m_fMissileMass;                  // 0x174
    APropTriggerConstantEnemy *m_pTrigger;  // 0x178
    AFXCompositionInstance m_oExplosionFX;  // 0x180
    AFXCompositionInstance m_oImpactFX;     // 0x250
    TINT m_iExplosionSound;                 // 0x320
    TINT m_iImpactSound;                    // 0x324
    AShakerComponent *m_pShaker;            // 0x328
    TINT m_iUnk32C;                         // 0x32C: set by the trigger; counted when it dies
    const TCHAR *m_szLevelCompleteDependency; // 0x330
    const TCHAR *m_szLevelEndDependency;      // 0x334
};

inline TINT APropGenerator::GetState() const { return m_eState; }
inline TBOOL APropGenerator::IsWorking() const
{
    return GetState() == STATE_Idle || GetState() == STATE_Firing || GetState() == STATE_Hit;
}

#endif
