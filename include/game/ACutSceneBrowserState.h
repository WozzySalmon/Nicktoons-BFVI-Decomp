#ifndef GAME_ACUTSCENEBROWSERSTATE_H
#define GAME_ACUTSCENEBROWSERSTATE_H

#include "game/ABaseMenuState.h"

// The menu that shows the films again (0x15D4 bytes). Code in
// game/Unk7F04A278.cpp.
class ACutSceneBrowserState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ACutSceneBrowserState();
    virtual ~ACutSceneBrowserState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TBOOL Unk7F04A7F8(const TCHAR *a_szName);

    TINT Unk7F04A930(TINT a_iValue);
    TCHAR *Unk7F04AB4C(TINT a_iIndex);

    TUnk7F06E174 *m_pUnk15CC; // 0x15CC
    TINT m_iUnk15D0;          // 0x15D0
};

#endif
