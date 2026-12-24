#ifndef GAME_AGUITOGGLE_H
#define GAME_AGUITOGGLE_H

#include "game/AGUIButton.h"
#include "game/AGUIText.h"
#include "toshi/TString16.h"

// Two texts one of which is chosen (0x368 bytes). The constructor isn't left
// in the game. Code in game/Unk7F069934.cpp.
class AGUIToggle : public T2GUIElement {
public:
    virtual ~AGUIToggle();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void SetActive(TBOOL a_bActive);
    void UpdateInput(TFLOAT a_fDeltaTime);
    void Choose(TINT a_iChoice);

    const AGUIButtonStyle *m_pStyle; // 0x54
    AGUIText m_oText1;             // 0x58
    AGUIText m_oText2;             // 0x1CC
    TINT m_iChoice;                    // 0x340
    TBOOL m_bActive;                   // 0x344
    TString16 m_strText1;              // 0x348
    TString16 m_strText2;              // 0x354
    TUINT8 m_aUnk360[4];
    TFLOAT m_fDelay;                   // 0x364: until the pad counts again
};

#endif
