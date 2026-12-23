#ifndef GAME_TUNK7F28E5DC_H
#define GAME_TUNK7F28E5DC_H

#include "toshi/Defines.h"

// Calls a function while something slow is loading, so that the other threads
// and the loading screen get their turn (8 bytes; the class has Nicktoons
// Unite!'s name). Code in game/Unk7F18ED8C.cpp.
class TUnk7F28E5DC {
public:
    typedef void (*t_Callback)();

    TUnk7F28E5DC(t_Callback a_fnCallback);
    ~TUnk7F28E5DC();
    void Unk7F18EDCC() __asm__("fn_7F18EDCC");

    static TUnk7F28E5DC *ms_pInstance __asm__("lbl_80135778");

    // The empty first word (what it is for is unknown).
    TINT m_iUnk00;           // 0x0
    t_Callback m_fnCallback; // 0x4
};

#endif
