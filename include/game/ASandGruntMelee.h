#ifndef GAME_ASANDGRUNTMELEE_H
#define GAME_ASANDGRUNTMELEE_H

#include "game/ASandGrunt.h"

class AModelInstance;
struct ASandGruntMeleeData;

// A sand grunt that hits with its big fists, which are their own models
// (0x230 bytes). Code in game/Unk7F0DAEA4.cpp.
class ASandGruntMelee : public ASandGrunt {
    TDECLARE_CLASS();

public:
    enum {
        STATE_AttackStart = 23,
        STATE_Attack = 24,
        STATE_AttackEnd = 25
    };

    ASandGruntMelee();
    virtual ~ASandGruntMelee();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C211C();
    virtual void Unk7F0C27F8();
    virtual void Unk7F0C2808(TBOOL a_bVisible);
    virtual void Unk7F0C29C0(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual TINT GetMaxLife();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TFLOAT GetRecoilFactor();
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);
    virtual TINT GetSquad();
    virtual TINT GetMaxTasks();
    virtual TFLOAT GetLeaderRange();
    virtual TFLOAT GetWidthScale();
    virtual void SetAlpha(TFLOAT a_fAlpha);
    virtual void HitMelee();

    // Puts the fists on the hands.
    void UpdateFists();
    ASandGruntMeleeData *GetData() const TSTRIPPED;

    TINT m_iLeftFistNode;         // 0x220
    TINT m_iRightFistNode;        // 0x224
    AModelInstance *m_pLeftFist;  // 0x228
    AModelInstance *m_pRightFist; // 0x22C
};

inline ASandGruntMeleeData *ASandGruntMelee::GetData() const { return (ASandGruntMeleeData *)GetTypeData(); }

#endif
