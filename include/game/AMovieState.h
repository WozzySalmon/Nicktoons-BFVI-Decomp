#ifndef GAME_AMOVIESTATE_H
#define GAME_AMOVIESTATE_H

#include "game/AGameState.h"

// Plays a movie, then enters the state a_pNext (0x48C bytes; code in
// game/Unk7F04229C.cpp).
class AMovieState : public AGameState {
    TDECLARE_CLASS();

public:
    AMovieState(const TCHAR *a_szName, TINT a_iArg1, TINT a_iArg2, AGameState *a_pNext) __asm__("fn_7F0427A4");
    virtual ~AMovieState();

    virtual TBOOL Unk7F045AFC() __asm__("fn_7F043378");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F042B58");
    virtual void OnInsertion() __asm__("fn_7F042A40");
    virtual void OnRemoval() __asm__("fn_7F043068");
    virtual void OnActivate() __asm__("fn_7F042A44");
    virtual void OnDeactivate() __asm__("fn_7F042FB0");
    virtual TINT Unk7F045B0C() __asm__("fn_7F0431B4");
    virtual void Unk7F042DC0(TINT a_iFlags) __asm__("fn_7F042DC0");

    TUINT8 m_aUnk2C[0x478 - 0x2C];
    TINT m_iUnk478; // 0x478
    TUINT8 m_aUnk47C[0x10];
};

#endif
