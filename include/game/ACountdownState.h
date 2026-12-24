#ifndef GAME_ACOUNTDOWNSTATE_H
#define GAME_ACOUNTDOWNSTATE_H

#include "game/AGameState.h"
#include "game/AAnimatedValueSettings.h"
#include "game/AGUIText.h"

// Counts down before a round of a bonus level (0x1B4 bytes). Code in
// game/ACountdownState.cpp.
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

    void ShowCount();
    AAnimatedValueSettings Unk7F049744() __asm__("fn_7F049744");
    AAnimatedValueSettings Unk7F04981C() __asm__("fn_7F04981C");

    TFLOAT m_fTime;  // 0x2c
    TINT m_iCount;   // 0x30
    TINT m_iState;   // 0x34
    TWCHAR m_wszText[4]; // 0x38
    AGUIText &GetUnk40() TSTRIPPED;

    AGUIText m_oUnk40; // 0x40
};

inline AGUIText &ACountdownState::GetUnk40() { return m_oUnk40; }

#endif
