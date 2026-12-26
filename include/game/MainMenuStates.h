#ifndef GAME_MAINMENUSTATES_H
#define GAME_MAINMENUSTATES_H

#include "game/ABaseMenuState.h"

// The game's main menu (code in game/AMainMenuState.cpp).
class AMainMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen
    enum {
        CHOICE_NewGame,
        CHOICE_LoadGame,
        CHOICE_Options,
        CHOICE_Extras,
        CHOICE_Credits
    };

    AMainMenuState();
    virtual ~AMainMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
};

// The options menu (code in game/AMenuBackground.cpp).
class AOptionsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen
    enum {
        CHOICE_AudioSettings,
        CHOICE_ControllerHelp
    };

    AOptionsMenuState();
    virtual ~AOptionsMenuState();
    virtual void OnInsertion();
    virtual void OnRemoval();
};

// The extras menu (code in game/AExtrasMenuState.cpp).
class AExtrasMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen
    enum {
        CHOICE_Videos,
        CHOICE_Cheats
    };

    AExtrasMenuState();
    virtual ~AExtrasMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
