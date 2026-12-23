#ifndef GAME_AVEGIEBRUTE_H
#define GAME_AVEGIEBRUTE_H

#include "game/AFuriousFlora.h"

struct AVegieBruteData;

// A bigger AFuriousFlora that blocks and hits back (0x200 bytes). Code in
// game/Unk7F0FB9F4.cpp.
class AVegieBrute : public AFuriousFlora {
    TDECLARE_CLASS();

public:
    enum {
        STATE_BlockStart = 26,
        STATE_Block = 27,
        STATE_BlockEnd = 28,
        STATE_CounterStart = 29,
        STATE_Counter = 30,
        STATE_CounterEnd = 31
    };

    AVegieBrute();
    virtual ~AVegieBrute();

    virtual void Unk7F0C211C();
    virtual void Unk7F0C27F8();
    virtual void Unk7F0C29C0(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TINT GetMaxLife();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    virtual TFLOAT GetRecoilFactor();
    virtual void InitBlockState();
    virtual TBOOL UpdateBlockState(TFLOAT a_fDeltaTime);
    virtual TINT GetSquad();
    virtual TBOOL IsInvulnerable();
    virtual TINT GetMaxTasks();
    virtual TFLOAT GetLeaderRange();
    virtual TFLOAT GetWidthScale();
    virtual TFLOAT GetSeedPodRadius();
    virtual void HitMelee();
    virtual void ThrowProjectile();
    virtual TINT GetProjectileType();

    // It hits back after a block.
    void InitCounterState();
    TBOOL UpdateCounterState(TFLOAT a_fDeltaTime);
    void HitCounter();
    AVegieBruteData *GetData() const TSTRIPPED;
};

inline AVegieBruteData *AVegieBrute::GetData() const { return (AVegieBruteData *)GetTypeData(); }

#endif
