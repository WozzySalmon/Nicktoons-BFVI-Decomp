#ifndef GAME_APROPTRIGGERENEMYGROUP_H
#define GAME_APROPTRIGGERENEMYGROUP_H

#include "game/APropTrigger.h"
#include "toshi/T2Array.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TPString8.h"
#include "toshi/TQuaternion.h"

class AEnemy;
struct TUnk80135554Path;

// A trigger that brings in groups of enemies (0x230 bytes): those of the
// AEnemyWrappers linked to it. When all are gone the next wave comes. Names
// from OpenToshi's.
class APropTriggerEnemyGroup : public APropTrigger {
    TDECLARE_CLASS();

public:
    enum TRIGGERSTATE {
        TRIGGERSTATE_Idle = 0,     // waits for a trigger
        TRIGGERSTATE_Spawn = 1,    // brings in the enemies
        TRIGGERSTATE_Delay = 2,    // waits for the next wave
        TRIGGERSTATE_Spawned = 3,  // waits until every enemy is gone
        TRIGGERSTATE_Finished = 4, // the last wave is gone
    };

    enum {
        MAX_SPAWNED = 20,
        NUM_ENEMYTYPES = 24,
    };

    // An enemy of the group (0x50 bytes).
    struct EnemyInfo {
        enum STATE {
            STATE_None = 0,
            STATE_Spawned = 1,
            STATE_Dead = 2,
            STATE_Suicider = 3, // it left the group, and comes again
            STATE_Waiting = 4,  // there was no free enemy
            STATE_Fired = 6,    // a generator's missile brings it
        };

        EnemyInfo()
            : m_iTarget(-1), m_iEnemyType(-1), m_vPosition(TVector4::VEC_ZERO), m_qUnk20(TQuaternion::IDENTITY), m_uiUnk30(2), m_strUnk34((TPooledString8 *)TNULL),
              m_iUnk38(0), m_eState(STATE_None), m_pPath(TNULL)
        {
        }

        EnemyInfo(const EnemyInfo &a_rcOther);

        TINT m_iTarget;            // 0x00: the number of the wrapper's link
        TINT m_iEnemyType;         // 0x04
        TVector4 m_vPosition;      // 0x10
        TQuaternion m_qUnk20;      // 0x20
        TUINT8 m_uiUnk30;          // 0x30
        TPString8 m_strUnk34;      // 0x34
        TINT m_iUnk38;             // 0x38
        TINT m_eState;             // 0x3C
        TUnk80135554Path *m_pPath; // 0x40
    };

    // An enemy in the level.
    struct SpawnedEnemy {
        SpawnedEnemy() : m_pEnemy(TNULL), m_pInfo(TNULL) {}

        AEnemy *m_pEnemy;   // 0x0
        EnemyInfo *m_pInfo; // 0x4
    };

    APropTriggerEnemyGroup() __asm__("fn_7F1294F0");
    virtual ~APropTriggerEnemyGroup();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F12996C");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F129680");
    virtual void Unk7F0C27F4() __asm__("fn_7F1297A8");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F129F70");
    virtual TBOOL CanObjectTrigger(TObject *a_pObject) __asm__("fn_7F12A1C0");
    virtual void Trigger() __asm__("fn_7F12A174");
    // The enemy is gone; it doesn't belong to the group any more.
    virtual void ReleaseEnemy(AEnemy *a_pEnemy) __asm__("fn_7F129AD8");

    void AddEnemyInfo(TINT a_iTarget, TINT a_iEnemyType, const TVector4 &a_rcPosition) __asm__("fn_7F129850");
    void SpawnGroupAllDeadUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F129B50");
    // Counts the time down: does the next wave come?
    TBOOL AbleToSpawn(TFLOAT a_fDeltaTime) __asm__("fn_7F129C40");
    void SpawnEnemyGroup(TFLOAT a_fDeltaTime) __asm__("fn_7F129C78");
    void SpawnEnemy(SpawnedEnemy &a_rSpawned, EnemyInfo *a_pInfo) __asm__("fn_7F129DA0");
    // The enemy left the group: it comes again.
    void FlagEnemyAsSuicider(AEnemy *a_pEnemy) __asm__("fn_7F129E4C");
    // Tells the entity system how many enemies of each type it needs.
    void ReserveEnemies() __asm__("fn_7F129EC4");
    void GetPickupAttribs(TINT &a_riType, TINT &a_riCount) __asm__("fn_7F12A22C");
    void ReleaseAllEnemies() TSTRIPPED;
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_eState;                            // 0x130
    TINT m_iNumEnemies;                       // 0x134
    TINT m_iEnemyToSpawn;                     // 0x138
    TFLOAT m_fSpawnTimer;                     // 0x13C: until the next enemy of the wave
    TFLOAT m_fConstantDelayTime;              // 0x140
    T2DynamicVector<EnemyInfo> m_oEnemyInfos; // 0x144
    T2Array<SpawnedEnemy, MAX_SPAWNED> m_aSpawned; // 0x15C
    TINT m_iNumWaves;                         // 0x1FC: 0: they never end
    TINT m_iCurrentWave;                      // 0x200
    TBOOL m_bSpawnOnTriggerOnly;              // 0x204: the next wave waits for a trigger
    TINT m_iSpawnCount;                       // 0x208: how many came; the later ones come faster
    TFLOAT m_fWaveDelay;                      // 0x20C
    TFLOAT m_fWaveTimer;                      // 0x210
    TBOOL m_bNoSpawn;                         // 0x214
    TINT m_iPickupType;                       // 0x218
    TINT m_iPickupCount;                      // 0x21C
    TFLOAT m_fPickupChance;                   // 0x220
    TFLOAT m_fHealthChance;                   // 0x224
};

#endif
