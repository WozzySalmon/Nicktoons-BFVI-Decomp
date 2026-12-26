#ifndef GAME_AARTMENUSTATE_H
#define GAME_AARTMENUSTATE_H

#include "game/ABaseMenuState.h"
#include "toshi/T2GUIRectangle.h"
#include "toshi/TString8.h"

// The menu with the drawings (0x167C bytes). Code in game/AArtMenuState.cpp.
class AArtMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    enum { NUM_PICTURES = 20 };

    AArtMenuState();
    virtual ~AArtMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

private:
    // TTRUE to leave.
    TBOOL UpdateInput(TFLOAT a_fDeltaTime);
    const TCHAR *GetPictureName();

    TINT m_iPicture;          // 0x15CC: from 1
    AInputHelper m_oInput;    // 0x15D0
    TString8 m_strPicture;    // 0x15F0
    TBOOL m_bFirst;           // 0x15FC: the first picture isn't shown yet
    TBOOL m_bPromptsHidden;   // 0x1600: while a picture loads
    T2GUIRectangle m_oBackground;  // 0x1604
};

#endif
