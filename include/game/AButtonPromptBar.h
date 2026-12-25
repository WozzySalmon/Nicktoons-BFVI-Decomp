#ifndef GAME_ABUTTONPROMPTBAR_H
#define GAME_ABUTTONPROMPTBAR_H

#include "game/AButtonPrompt.h"
#include "toshi/T2Array.h"

// The button prompts of a screen, in a row (0x130C bytes). Code in
// game/AButtonPromptBar.cpp.
class AButtonPromptBar : public T2GUIElement {
public:
    enum {
        MAX_PROMPTS = 5
    };

    AButtonPromptBar();
    virtual ~AButtonPromptBar();
    // Removes the prompts and itself.
    virtual void Dismiss();

    // Shows one of the sets of game/AButtonPromptManager.cpp.
    void ShowPrompts(TINT a_iSet);
    void RemovePrompts();

    T2Array<AButtonPrompt, MAX_PROMPTS> m_aPrompts; // 0x54
    TINT m_iSet;                          // 0x1300
    TINT m_iUnused1304;                      // 0x1304
    TINT m_iNumPrompts;                   // 0x1308
};

#endif
