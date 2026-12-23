#ifndef GAME_ACRUSTYARMOUREDBEHAVIOUR_H
#define GAME_ACRUSTYARMOUREDBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"

// A shell for an ACrustyArmoured as its behaviour and schedule need it.
class ACrustyShellTarget : public ABaseEntity {
public:
    TBOOL IsState6Or7() const TSTRIPPED;
    TBOOL IsState8Or9() const TSTRIPPED;
};

inline TBOOL ACrustyShellTarget::IsState6Or7() const { return GetState() == 6 || GetState() == 7; }
inline TBOOL ACrustyShellTarget::IsState8Or9() const { return GetState() == 8 || GetState() == 9; }

// The crusty as its behaviour and schedule need it.
class ACrustyArmouredOwner : public AEnemyBehaviourOwner {
public:
    void Unk7F0E5384() __asm__("fn_7F0E5384");
    void Unk7F0E53D0() __asm__("Unk7F0E53D0__15ACrustyArmoured");
    TBOOL HasShell() const TSTRIPPED;

    TUINT8 m_aUnk1A0[0x54];
    TINT m_iUnk1F4;               // 0x1F4: it's still hidden or on guard
    TUINT8 m_aUnk1F8[0x8];
    ACrustyShellTarget *m_pShell; // 0x200: the one it goes to
    TINT m_iUnk204;               // 0x204: it charges
    TUINT8 m_aUnk208[0x40];
    TINT m_iUnk248;               // 0x248
};

inline TBOOL ACrustyArmouredOwner::HasShell() const { return m_pShell != TNULL; }

// The data of an ACrustyArmoured.
struct ACrustyArmouredData {
    TUINT8 m_aUnk00[0x28];
    TFLOAT m_fLOSMemoryTime; // 0x28
    TFLOAT m_fAttackedTimeOut; // 0x2C
    TFLOAT m_fBeenAttackedTime; // 0x30
    TFLOAT m_fGotoAttackTimeLimit; // 0x34
    TFLOAT m_fGotoAttackTimeUpdate; // 0x38
    TFLOAT m_fUnk3C; // 0x3C
    TINT m_iSelectEnemyType; // 0x40
    TINT m_iMaxMobSquadSize; // 0x44
    TUINT8 m_aUnk48[0x4];
    TINT m_iMobBehaviourType; // 0x4C
    TFLOAT m_afThreat[6]; // 0x50
    TINT m_iIdleType; // 0x68
    TINT m_iAttackType; // 0x6C
    TINT m_iAttackedType; // 0x70
    TUINT8 m_aUnk74[0x8];
    TFLOAT m_fShellDistance; // 0x7C
    TFLOAT m_fThrowChance; // 0x80
    TUINT8 m_aUnk84[0x8];
    TFLOAT m_fChooseAttackRange0Min; // 0x8C
    TFLOAT m_fChooseAttackRange0Max; // 0x90
    TFLOAT m_fAttackRange0Min; // 0x94
    TFLOAT m_fAttackRange0Max; // 0x98
    TFLOAT m_fAttackRangeOptimal0; // 0x9C
    TFLOAT m_fAttackRecoverTime0; // 0xA0
    TUINT8 m_aUnkA4[0x1C];
    TFLOAT m_fChooseAttackRange1Min; // 0xC0
    TFLOAT m_fChooseAttackRange1Max; // 0xC4
    TFLOAT m_fAttackRange1Min; // 0xC8
    TFLOAT m_fAttackRange1Max; // 0xCC
    TFLOAT m_fAttackRangeOptimal1; // 0xD0
    TFLOAT m_fAttackRecoverTime1; // 0xD4
    TUINT8 m_aUnkD8[0x20];
    TINT m_iMaxCharges; // 0xF8
    TFLOAT m_fAttackRecoverTime2; // 0xFC
};

// Its behaviour (code in game/Unk7F0E5820.cpp).
class ACrustyArmouredBehaviour : public AEnemyBehaviour {
public:
    ACrustyArmouredBehaviour(ABaseEntity *a_pEntity);
    virtual ~ACrustyArmouredBehaviour();
    virtual void OnScheduleFinished(TINT a_eSchedule, TINT a_iResult);
    virtual void SelectSchedule();
    virtual TINT ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange);
    virtual TFLOAT GetLOSMemoryTime();
    virtual TFLOAT GetAttackedTimeOut();
    virtual TFLOAT GetBeenAttackedTime();
    virtual TBOOL GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TBOOL GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TFLOAT GetAttackRangeOptimal();
    virtual TINT GetAttackTypeForRanges(TINT a_iRanges);
    virtual TINT GetSelectEnemyType();
    virtual TINT GetIdleType();
    virtual TINT GetAttackType();
    virtual TINT GetAttackedType();
    virtual void GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6);
    virtual TINT GetMaxMobSquadSize();
    virtual TINT GetSituation();
    virtual TINT GetMobBehaviourType();

    TINT m_iNumCharges; // 0xF0

    ACrustyArmouredData *GetData() const TSTRIPPED;
};

inline ACrustyArmouredData *ACrustyArmouredBehaviour::GetData() const { return (ACrustyArmouredData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/Unk7F0E5E88.cpp).
class ACrustyArmouredSchedule : public AEnemySchedule {
public:
    enum {
        CRUSTYARMOUREDSCHEDULE_FindShell = 47
    };

    enum {
        TASK_GotoShell = 42,
        TASK_PickUpShell = 43
    };

    ACrustyArmouredSchedule(ABaseEntity *a_pEntity);
    virtual ~ACrustyArmouredSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    static void InitialiseStatic();

    static const TScheduleTask ms_aFindShell[];

    ACrustyArmouredData *GetData() const TSTRIPPED;
};

inline ACrustyArmouredData *ACrustyArmouredSchedule::GetData() const { return (ACrustyArmouredData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
