#ifndef GAME_ADAMNBIRD_H
#define GAME_ADAMNBIRD_H

#include "game/AEnemy.h"

class ADamnBirdEgg;
struct ADamnBirdData;

// A bird that hatches from an egg another enemy drops (0x200 bytes). Code in
// game/Unk7F0E6664.cpp.
class ADamnBird : public AEnemy {
    TDECLARE_CLASS();

public:
    enum {
        STATE_PeckStart = 19,
        STATE_Peck = 20,
        STATE_PeckEnd = 21,
        STATE_InEgg = 22,
        STATE_Hatch = 23,
        STATE_HatchLand = 24,
        STATE_Fidget2 = 25
    };

    ADamnBird();
    virtual ~ADamnBird();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C27F8();
    virtual void Unk7F0C29C0(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual TINT GetMaxLife();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TFLOAT GetRecoilFactor();
    virtual void InitFidgetState();
    virtual TBOOL UpdateFidgetState(TFLOAT a_fDeltaTime);
    virtual void InitAttackState();
    virtual TBOOL UpdateAttackState(TFLOAT a_fDeltaTime);
    virtual TINT GetSquad();
    virtual void SetActive(TBOOL a_bActive, TBOOL a_bUnk);
    virtual TINT GetMaxTasks();
    virtual TFLOAT GetLeaderRange();
    virtual TFLOAT GetFidgetFreq();
    virtual void InitTask28State();
    virtual TBOOL UpdateTask28State(TFLOAT a_fDeltaTime);
    virtual TFLOAT GetWidthScale();
    virtual TBOOL CanPlayFallSchedule();

    // How long it has been in its state.
    TFLOAT GetStateTime();
    ADamnBirdData *GetData() const TSTRIPPED;

    ADamnBirdEgg *m_pEgg; // 0x1F0
};

inline ADamnBirdData *ADamnBird::GetData() const { return (ADamnBirdData *)GetTypeData(); }

#endif
