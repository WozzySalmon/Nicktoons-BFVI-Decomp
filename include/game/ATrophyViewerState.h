#ifndef GAME_ATROPHYVIEWERSTATE_H
#define GAME_ATROPHYVIEWERSTATE_H

#include "game/AGameState.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F18BD34.h"

// The trophies that have been won (0x10C bytes). Code in game/Unk7F0526EC.cpp.
struct TUnk7F0526ECEntry {
    TINT m_iUnk0;
    TINT m_iUnk4;
    TUnk7F18BD34 *m_pUnk8;
};

class ATrophyViewerState : public AGameState {
    TDECLARE_CLASS();

public:
    ATrophyViewerState() __asm__("fn_7F05275C");
    virtual void OnRemoval();

    TUINT8 m_aUnk2C[8];
    TUnk7F18BD34 *m_pUnk34;
    TUnk7F18BD34 *m_pUnk38;
    TUnk7F18BD34 m_oUnk3C;
    TUnk7F18BD34 *m_pUnk90;
    TUnk7F18BD34 *m_pUnk94;
    TUnk7F18BD34 *m_pUnk98;
    TUnk7F18BD34 *m_pUnk9C;
    TUnk7F18BD34 *m_pUnkA0;
    TUnk7F18BD34 *m_pUnkA4;
    TUnk7F18BD34 *m_pUnkA8;
    TUnk7F18BD34 *m_pUnkAC;
    TUnk7F0526ECEntry m_aUnkB0[4];
    TINT m_iUnkE0;
    TINT m_iUnkE4;
    TUnk7F008A70 m_oUnkE8;
    TFLOAT m_fUnk108;
};

#endif
