#ifndef GAME_TUNK7F05D300_H
#define GAME_TUNK7F05D300_H

#include "game/TUnk7F0703CC.h"

struct T2GUITextureSection;

// A trophy of the trophy viewer: a picture and its frame (0x348 bytes). Code
// in game/Unk7F05D300.cpp.
class TUnk7F05D300 : public TUnk7F18BD34 {
public:
    enum {
        STATE_Locked,
        STATE_Unlocked,
        STATE_Shown,            // its own picture
        STATE_SelectedLocked,
        STATE_SelectedUnlocked,
        STATE_SelectedShown
    };

    TUnk7F05D300();
    virtual ~TUnk7F05D300();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Init(const TCHAR *a_szLocked, const TCHAR *a_szBack, const TCHAR *a_szLockedBack, TINT a_iTrophy, TFLOAT a_fAngle);
    void SetState(TINT a_iState);
    void ShowPicture(TBOOL a_bShow);
    void ShowBack(TBOOL a_bShow);
    void ShowSelected(TBOOL a_bSelected);
    void SetLook(TFLOAT a_fAlpha, TFLOAT a_fScale);

    TUnk7F0703CC m_oBack;              // 0x54
    TUnk7F0703CC m_oPicture;           // 0x1C0
    TUINT m_uiState;                   // 0x32C
    T2GUITextureSection *m_pLocked;    // 0x330: the picture while it is locked,
    T2GUITextureSection *m_pBack;      // 0x334: what is behind it
    T2GUITextureSection *m_pLockedBack; // 0x338: and that while it is locked
    TINT m_iTrophy;                    // 0x33C
    TFLOAT m_fAngle;                   // 0x340
    TFLOAT m_fTime;                    // 0x344: the angle of its pulse
};

#endif
