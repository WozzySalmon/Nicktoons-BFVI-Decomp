#ifndef GAME_APROPHUNTING_H
#define GAME_APROPHUNTING_H

#include "game/AFXCompositionInstance.h"
#include "game/AProp.h"

class AShakerComponent;

// A bush that rustles now and then, and lets a wild boar out when it is hit
// (0x240 bytes).
class APropHunting : public AProp {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Idle,
        STATE_Rustle,
        STATE_Hit
    };

    APropHunting();
    virtual ~APropHunting();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TINT IsTargetable() { return TTRUE; }
    virtual void OnEnterState(TINT a_iState);

    void Hit(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);

    TBOOL m_bNoBoar;                 // 0x140: also once it is out
    TFLOAT m_fMinTime;               // 0x144: between two rustles
    TFLOAT m_fMaxTime;               // 0x148
    TFLOAT m_fTimer;                 // 0x14C: until it rustles again
    TINT m_iAnimIdle;                // 0x150
    TINT m_iAnimDestroy;             // 0x154
    TBOOL m_bCodedAnimation;         // 0x158: the shaker moves it, not an animation
    AShakerComponent *m_pShaker;     // 0x15C
    AFXCompositionInstance m_oEffect; // 0x160
    TINT m_iSoundID;                 // 0x230
};

#endif
