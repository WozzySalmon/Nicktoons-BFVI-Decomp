#ifndef GAME_TUNK7F0694B0_H
#define GAME_TUNK7F0694B0_H

#include "game/TUnk7F0691A0.h"
#include "toshi/T2Array.h"

// The button prompts of a screen, in a row (0x130C bytes). Code in
// game/Unk7F0694B0.cpp.
class TUnk7F0694B0 : public TUnk7F18BD34 {
public:
    enum {
        MAX_PROMPTS = 5
    };

    TUnk7F0694B0();
    virtual ~TUnk7F0694B0();
    // Removes the prompts and itself.
    virtual void Dismiss();

    // Shows one of the sets of game/Unk7F0697A0.cpp.
    void ShowPrompts(TINT a_iSet);
    void RemovePrompts();

    T2Array<TUnk7F0691A0, MAX_PROMPTS> m_aPrompts; // 0x54
    TINT m_iSet;                          // 0x1300
    TINT m_iUnk1304;                      // 0x1304
    TINT m_iNumPrompts;                   // 0x1308
};

#endif
