#ifndef GAME_TUNK7F0697A0_H
#define GAME_TUNK7F0697A0_H

#include "game/TUnkSingletonBase.h"

class TTRB;

// The button prompts' data. Code in game/Unk7F0697A0.cpp.
class TUnk7F0697A0 : public TUnkSingletonBase<TUnk7F0697A0> {
public:
    struct Prompt {
        TINT m_iMode;   // 0x0: the control mode,
        TINT m_iAction; // 0x4: the action (for its button)
        TINT m_iText;   // 0x8: and the text that says what it does
    };

    // The prompts of a screen.
    struct Set {
        const Prompt *m_pPrompts; // 0x0
        TINT m_iNumPrompts;       // 0x4
    };

    // Where the prompts are.
    struct Data {
        TUINT8 m_aUnk00[0x8];
        TFLOAT m_fUnk08; // 0x8: how far they are from the bottom of the screen
    };

    enum {
        NUM_SETS = 12,
        SET_None = 13
    };

    TUnk7F0697A0();
    virtual ~TUnk7F0697A0();

    void LoadTRB();
    void UnloadTRB();

    static TUnk7F0697A0 *ms_pSingleton __asm__("lbl_8013523C");

    TTRB *m_pTRB;  // 0x4
    Data *m_pData;// 0x8
};

const TUnk7F0697A0::Set *GetButtonPromptSet(TINT a_iSet);

#endif
