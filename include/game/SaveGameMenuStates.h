#ifndef GAME_SAVEGAMEMENUSTATES_H
#define GAME_SAVEGAMEMENUSTATES_H

#include "game/ABaseMenuState.h"

class ASaveFile;

// The front end menus for new, loaded and saved games. They pass the save file
// they read (m_pFile) from one to the next; each class has its own file.
// "Unk7F..." functions keep their address names.

// Reads the save file before a new game; m_iState is set from the result.
class APreNewGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iState
    enum {
        STATE_None,
        STATE_Start,
        STATE_Loading,
        STATE_NoFile,
        STATE_CardFormatted,
        STATE_Loaded,
        STATE_NoSave,
        STATE_Cancelled
    };

    APreNewGameMenuState();
    virtual ~APreNewGameMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    void OnResult(TINT a_iResult);
    void FreeSaveFile();
    void SetState(TINT a_iState);
    void CopyGameToSlot();

    TINT m_iState;         // 0x15CC
    ASaveFile *m_pFile; // 0x15D0
};

// Picks the slot for a new game.
class ANewGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ANewGameMenuState();
    virtual ~ANewGameMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    void PickSlot(TINT a_iSlot);
    void SetFile(ASaveFile *a_pFile);

    TWCHAR m_aawszUnused15CC[3][0x100]; // 0x15CC: never used; three texts by its size, one for each slot
    ASaveFile *m_pFile; // 0x1BCC
};

// Asks before saving to a slot (another text when the slot is in use).
class AConfirmSaveGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AConfirmSaveGameMenuState();
    virtual ~AConfirmSaveGameMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    void SetSlot(ASaveFile *a_pFile, TINT a_iSlot, TBOOL a_bUsed);

    ASaveFile *m_pFile; // 0x15CC
    TINT m_iSlot;          // 0x15D0
    TBOOL m_bUsed;         // 0x15D4
};

// Saves a new game to the picked slot.
class ANewGameSaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iResult
    enum {
        SAVE_Failed,
        SAVE_Done,
        SAVE_CardChanged
    };

    // m_iState
    enum {
        STATE_None,
        STATE_Start,
        STATE_Saving
    };

    ANewGameSaveMenuState();
    virtual ~ANewGameSaveMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    void CopyGameToSlot();
    void SetSlot(ASaveFile *a_pFile, TINT a_iSlot);

    ASaveFile *m_pFile; // 0x15CC
    TINT m_iSlot;          // 0x15D0
    TINT m_iState;         // 0x15D4
    TINT m_iResult;        // 0x15D8: written by AFrontEndNewGameSave
    TBOOL m_bWasUsed;      // 0x15DC
};

// Shown when saving a new game failed: try again or leave.
class ANewGameRestartMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ANewGameRestartMenuState();
    virtual ~ANewGameRestartMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

// Asks before a new save file is made.
class AConfirmCreateSaveGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AConfirmCreateSaveGameMenuState();
    virtual ~AConfirmCreateSaveGameMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    void FreeSaveFile();
    void SetFile(ASaveFile *a_pFile);

    ASaveFile *m_pFile; // 0x15CC
};

// Makes the save file, with the new game in the first slot.
class ACreateSaveGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iResult
    enum {
        SAVE_Failed,
        SAVE_Done,
        SAVE_CardChanged
    };

    // m_iState
    enum {
        STATE_None,
        STATE_Start,
        STATE_Saving
    };

    ACreateSaveGameMenuState();
    virtual ~ACreateSaveGameMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    void StartNewGame();
    void FreeSaveFile();
    void SetFile(ASaveFile *a_pFile);

    ASaveFile *m_pFile; // 0x15CC
    TINT m_iState;         // 0x15D0
    TINT m_iResult;        // 0x15D4: written by AFrontEndNewGameSave
};

// Reads the save file before a game is loaded.
class APreLoadGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iState
    enum {
        STATE_None,
        STATE_Start,
        STATE_Loading,
        STATE_HasGames,
        STATE_NoGames,
        STATE_Failed
    };

    APreLoadGameMenuState();
    virtual ~APreLoadGameMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    void FreeSaveFile();
    void OnLoadResult(TBOOL a_bResult);

    TINT m_iState;         // 0x15CC
    ASaveFile *m_pFile; // 0x15D0
};

// Picks the game to load.
class ALoadGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ALoadGameMenuState();
    virtual ~ALoadGameMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    void SetFile(ASaveFile *a_pFile);
    void LoadSlot(TINT a_iSlot);
    void FreeSaveFile();

    TWCHAR m_aawszUnused15CC[3][0x100]; // 0x15CC: never used; three texts by its size, one for each slot
    ASaveFile *m_pFile; // 0x1BCC
};

// Asks before saving when the memory card has changed.
class AChangedMemCardConfirmSaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AChangedMemCardConfirmSaveMenuState();
    virtual ~AChangedMemCardConfirmSaveMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

// Shown when an autosave failed (game/AFailedAutosaveMenuState.cpp).
class AFailedAutosaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen
    enum {
        CHOICE_Retry,
        CHOICE_ContinueWithoutSaving
    };

    AFailedAutosaveMenuState();
    virtual ~AFailedAutosaveMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

#endif
