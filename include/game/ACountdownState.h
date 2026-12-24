#ifndef GAME_ACOUNTDOWNSTATE_H
#define GAME_ACOUNTDOWNSTATE_H

#include "game/AGameState.h"
#include "game/TUnk7F0676F4.h"
#include "game/TUnk7F071B74.h"

// Counts down before a round of a bonus level (0x1B4 bytes). Code in
// game/Unk7F0492D8.cpp.
class ACountdownState : public AGameState {
    TDECLARE_CLASS();

public:
    ACountdownState(TFLOAT a_fTime);
    virtual ~ACountdownState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval();

    void Unk7F049644() __asm__("fn_7F049644");
    TUnk7F0676F4 Unk7F049744() __asm__("fn_7F049744");
    TUnk7F0676F4 Unk7F04981C() __asm__("fn_7F04981C");

    TFLOAT m_fTime;  // 0x2c
    TINT m_iCount;   // 0x30
    TINT m_iState;   // 0x34
    TWCHAR m_wszText[4]; // 0x38
    TUnk7F071B74 &GetUnk40() TSTRIPPED;

    TUnk7F071B74 m_oUnk40; // 0x40
};

inline TUnk7F071B74 &ACountdownState::GetUnk40() { return m_oUnk40; }

#endif
