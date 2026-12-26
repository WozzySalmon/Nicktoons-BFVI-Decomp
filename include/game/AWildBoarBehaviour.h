#ifndef GAME_AWILDBOARBEHAVIOUR_H
#define GAME_AWILDBOARBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"

// The data of an AWildBoar.
struct AWildBoarData {
    const TCHAR *m_szName; // 0x0: the type's name, like "AWildBoar"; not read
    const TCHAR *m_szModelName;   // 0x4
    TINT m_iMaxLife;              // 0x8
    const TVector4 *m_pvHalfSize; // 0xC
    TFLOAT m_fVisualRange;        // 0x10
    TFLOAT m_fFleeRange;          // 0x14
    TFLOAT m_fMinSpeed;           // 0x18
    TFLOAT m_fMaxSpeed;           // 0x1C
    TFLOAT m_fWidthScale;         // 0x20
    TINT m_iNumPickups;           // 0x24
    TFLOAT m_fMinHiddenTime;      // 0x28: 0.2, not read; the name is a guess
    TFLOAT m_fMaxHiddenTime;      // 0x2C
    TFLOAT m_fUnused30;           // 0x30: 3
    TFLOAT m_fDropInterval;       // 0x34
    TFLOAT m_fDropSpeed;          // 0x38
    TFLOAT m_fDropSpeedUp;        // 0x3C
    TINT m_iDamage;               // 0x40
    TINT m_iRecoil;               // 0x44
    TFLOAT m_fHitMinDot;          // 0x48
    TFLOAT m_fHitRadius;          // 0x4C
    TFLOAT m_fAppearSpeed;        // 0x50
    TFLOAT m_fRecoilSpeed;        // 0x54
};

// Its behaviour (code in game/AWildBoarBehaviour.cpp).
class AWildBoarBehaviour : public AEnemyBehaviour {
public:
    AWildBoarBehaviour(ABaseEntity *a_pEntity);
    virtual ~AWildBoarBehaviour();
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual void SelectSchedule();
    virtual TBOOL IsEnemy(ABaseEntity *a_pEntity);
    virtual ABaseEntity *SelectEnemy();
    virtual TINT GetIdleType();
    virtual TINT GetAttackType();
    virtual TINT GetAttackedType();
};

// Its schedules (code in game/AWildBoarSchedule.cpp).
class AWildBoarSchedule : public AEnemySchedule {
public:
    AWildBoarSchedule(ABaseEntity *a_pEntity);
    virtual ~AWildBoarSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual void OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance);

    // Somewhere to run to, sideways from the camera.
    TBOOL GetFleePoint(TVector4 &a_rvOut);

    TINT m_iNumFailedPaths; // 0x4C
};

#endif
