#ifndef GAME_TUNK7F069934_H
#define GAME_TUNK7F069934_H

#include "game/TUnk7F0683D0.h"
#include "game/TUnk7F071B74.h"
#include "toshi/TString16.h"

// Two texts one of which is chosen (0x368 bytes). The constructor isn't left
// in the game. Code in game/Unk7F069934.cpp.
class TUnk7F069934 : public TUnk7F18BD34 {
public:
    virtual ~TUnk7F069934();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void SetActive(TBOOL a_bActive);
    void UpdateInput(TFLOAT a_fDeltaTime);
    void Choose(TINT a_iChoice);

    const TUnk7F0683D0Style *m_pStyle; // 0x54
    TUnk7F071B74 m_oText1;             // 0x58
    TUnk7F071B74 m_oText2;             // 0x1CC
    TINT m_iChoice;                    // 0x340
    TBOOL m_bActive;                   // 0x344
    TString16 m_strText1;              // 0x348
    TString16 m_strText2;              // 0x354
    TUINT8 m_aUnk360[4];
    TFLOAT m_fDelay;                   // 0x364: until the pad counts again
};

#endif
