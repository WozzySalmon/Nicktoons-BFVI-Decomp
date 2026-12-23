#ifndef GAME_AROCKMONSTERBEHAVIOUR_H
#define GAME_AROCKMONSTERBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"

// The rock monster as its behaviour and schedule need it.
class ARockMonsterOwner : public AEnemyBehaviourOwner {
public:
    TUINT8 m_aUnk1A0[0x5C];
    TINT m_iUnk1FC; // 0x1FC
};

// The data of the ARockMonster.
struct ARockMonsterData {
    TUINT8 m_aUnk00[0x1C];
    TFLOAT m_fJumpSpeed; // 0x1C
    TUINT8 m_aUnk20[0x8];
    TINT m_iMaxRecoils; // 0x28
    TUINT8 m_aUnk2C[0x8];
    TFLOAT m_fLOSMemoryTime; // 0x34
    TFLOAT m_fAttackedTimeOut; // 0x38
    TFLOAT m_fBeenAttackedTime; // 0x3C
    TUINT8 m_aUnk40[0x8];
    TFLOAT m_fUnk48; // 0x48
    TINT m_iSelectEnemyType; // 0x4C
    TINT m_iMobBehaviourType; // 0x50
    TFLOAT m_afThreat[6]; // 0x54
    TINT m_iIdleType; // 0x6C
    TINT m_iAttackType; // 0x70
    TINT m_iAttackedType; // 0x74
    TUINT8 m_aUnk78[0x14];
    TFLOAT m_fChooseAttackRange0Min; // 0x8C
    TFLOAT m_fChooseAttackRange0Max; // 0x90
    TFLOAT m_fAttackRange0Min; // 0x94
    TFLOAT m_fAttackRange0Max; // 0x98
    TFLOAT m_fAttackRangeOptimal0; // 0x9C
    TUINT8 m_aUnkA0[0x14];
    TFLOAT m_fChooseAttackRange2Min; // 0xB4
    TFLOAT m_fChooseAttackRange2Max; // 0xB8
    TFLOAT m_fAttackRange2Min; // 0xBC
    TFLOAT m_fAttackRange2Max; // 0xC0
    TFLOAT m_fAttackRangeOptimal2; // 0xC4
};

// Its behaviour (code in game/Unk7F0DF6CC.cpp).
class ARockMonsterBehaviour : public AEnemyBehaviour {
public:
    ARockMonsterBehaviour(ABaseEntity *a_pEntity);
    virtual ~ARockMonsterBehaviour();
    virtual void Unk7F0C4B90();
    virtual void OnScheduleFinished(TINT a_eSchedule, TINT a_iResult);
    virtual TINT ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange);
    virtual void JustBeenAttacked(ABaseEntity *a_pAttacker);
    virtual void BeenAttackedTimedout();
    virtual TFLOAT GetLOSMemoryTime();
    virtual TFLOAT GetAttackedTimeOut();
    virtual TFLOAT GetBeenAttackedTime();
    virtual TBOOL GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TBOOL GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TFLOAT GetAttackRangeOptimal();
    virtual TINT GetSelectEnemyType();
    virtual TINT GetIdleType();
    virtual TINT GetAttackType();
    virtual TINT GetAttackedType();
    virtual void GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6);
    virtual TINT GetMobBehaviourType();

    TINT m_iNumRecoils; // 0xF0: since it was last left alone

    ARockMonsterData *GetData() const TSTRIPPED;
};

inline ARockMonsterData *ARockMonsterBehaviour::GetData() const { return (ARockMonsterData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/Unk7F0DFC54.cpp).
class ARockMonsterSchedule : public AEnemySchedule {
public:
    ARockMonsterSchedule(ABaseEntity *a_pEntity);
    virtual ~ARockMonsterSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual void OnTaskFailed(TINT a_eTask);
    virtual void OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance);

    TVector4 m_vVelocity; // 0x50: on its way to the next point, VEC_ZERO when it's there

    ARockMonsterData *GetData() const TSTRIPPED;
};

inline ARockMonsterData *ARockMonsterSchedule::GetData() const { return (ARockMonsterData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
