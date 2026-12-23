#ifndef GAME_ABASEMENUSTATE_H
#define GAME_ABASEMENUSTATE_H

#include "game/AGameState.h"
#include "game/TUnk7F06B4D4.h"
#include "game/TUnk7F18BD34.h"

// The base of every menu screen's state (0x15CC bytes).
class ABaseMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();
    virtual void Unk7F045AF8() __asm__("fn_7F045094");
    virtual TBOOL Unk7F045AFC() __asm__("fn_7F04516C");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F044B78");
    virtual void OnInsertion() __asm__("fn_7F044C28");
    virtual void OnRemoval() __asm__("fn_7F044C90");
    virtual void OnActivate() __asm__("fn_7F044D04");
    virtual void OnDeactivate() __asm__("fn_7F044D98");
    virtual TINT Unk7F045B0C() __asm__("fn_7F045064");
    virtual TINT Unk7F045174() __asm__("fn_7F045174");

    void Unk7F044C88(TINT a_iState) __asm__("fn_7F044C88");
    void Unk7F044DEC() __asm__("fn_7F044DEC");
    void Unk7F044FA8(TINT a_iArg1, TINT a_iArg2, TFLOAT a_fArg3, TFLOAT a_fArg4) __asm__("fn_7F044FA8");
    void Unk7F050CE4(TINT a_iArg) __asm__("Unk7F050CE4__14ABaseMenuStatei");
    TBOOL Unk7F0453F4(TFLOAT a_fDeltaTime) __asm__("fn_7F0453F4");

    // The element at 0x290.
    TUnk7F18BD34 &GetUnk290() { return *(TUnk7F18BD34 *)m_aUnk290; }

    TUnk7F06B4D4 m_oUnk2C; // 0x2C
    TUINT8 m_aUnk290[0x159C - 0x290];
    TINT m_iUnk159C;       // 0x159C
    TUINT8 m_aUnk15A0[0x20];
    TINT m_iUnk15C0;       // 0x15C0
    TUINT8 m_aUnk15C4[0x4];
    TINT m_iUnk15C8;       // 0x15C8
};

#endif
