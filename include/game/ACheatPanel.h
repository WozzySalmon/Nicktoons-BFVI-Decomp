#ifndef GAME_ACHEATPANEL_H
#define GAME_ACHEATPANEL_H

#include "game/AInputHelper.h"
#include "game/ACheatCode.h"
#include "game/ACheatKey.h"
#include "game/AButtonPromptBar.h"
#include "game/AGUIText.h"
#include "game/AGUIFrame.h"
#include "toshi/T2Array.h"

// What is on the cheat screen (0x9C88 bytes). Code in game/ACheatPanel.cpp.
class ACheatPanel : public T2GUIElement {
public:
    enum {
        NUM_PROMPTS = 5,
        PROMPT_Accept = 3
    };

    ACheatPanel();
    virtual ~ACheatPanel();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Init();

    TBOOL IsAccepted() const TSTRIPPED;

    AGUIText m_oTitle;                        // 0x54
    AGUIFrame m_oBox;                          // 0x1C8
    ACheatKeypad m_oKeys;                         // 0x2A0
    ACheatCode m_oCode;                         // 0x2AD0
    AInputHelper m_oInput;                        // 0x3D28
    T2Array<AButtonPromptBar, NUM_PROMPTS> m_aPrompts; // 0x3D48
    TBOOL m_bAccepted;                            // 0x9C84
};

inline TBOOL ACheatPanel::IsAccepted() const { return m_bAccepted; }

#endif
