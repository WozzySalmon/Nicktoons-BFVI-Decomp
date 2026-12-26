#ifndef GAME_ABUTTONPROMPTMANAGER_H
#define GAME_ABUTTONPROMPTMANAGER_H

#include "toshi/TStaticSingleton.h"

class TTRB;

// The button prompts' data. Code in game/AButtonPromptManager.cpp.
class AButtonPromptManager : public TStaticSingleton<AButtonPromptManager> {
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
        const TCHAR *m_szName;  // 0x0: "PromptDisplay"; not read
        TFLOAT m_fUnused04;     // 0x4: 10, not read
        TFLOAT m_fBottomMargin; // 0x8: how far they are from the bottom of the screen
    };

    enum {
        NUM_SETS = 12,
        SET_None = 13
    };

    AButtonPromptManager();
    virtual ~AButtonPromptManager();

    void LoadTRB();
    void UnloadTRB();

    static AButtonPromptManager *ms_pSingleton;

    TTRB *m_pTRB;  // 0x4
    Data *m_pData;// 0x8
};

const AButtonPromptManager::Set *GetButtonPromptSet(TINT a_iSet);

#endif
