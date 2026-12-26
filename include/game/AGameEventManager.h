#ifndef GAME_AGAMEEVENTMANAGER_H
#define GAME_AGAMEEVENTMANAGER_H

#include "game/ASaveFile.h"
#include "toshi/TStaticSingleton.h"
#include "toshi/T2Vector.h"
#include "toshi/THashTable.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

class ABaseEntity;
class ALoadingText;
class TVector4;

// The game's progress (0x498 bytes), kept in AGameEventManager::ms_pSingleton: the levels, which
// of them are done, and the events of the current one. The data comes from
// data/GEMData. Code in game/AGameEventManager.cpp.
class AGameEventManager : public TStaticSingleton<AGameEventManager> {
public:
    enum ACTION {
        ACTION_NotSet,
        ACTION_PlayMovie,
        ACTION_GreyboxFlythrough,
        ACTION_LoadLevel,
        ACTION_EndLevel,
        ACTION_SpawnEnemies,
        ACTION_PuzzleStart,
        ACTION_QuickSave,
        ACTION_HubLoad,
        ACTION_PopupScreen,
        ACTION_PlayVO
    };

    // Something that happens in a level.
    struct Event {
        TINT m_iId;                // 0x0: the number in "LEVEL-001"
        ABaseEntity *m_pEntity;    // 0x4: that starts it, or TNULL
        TINT m_iUnused8;              // 0x8
        TINT m_iAction;            // 0xC
        const TCHAR *m_szArgument; // 0x10: the level, the movie, ...
        TBOOL m_bDone;             // 0x14
        TBOOL m_bInOrder;          // 0x18: only after the event before it
    };

    struct LevelFlags {
        enum {
            FLAG_Current = 1,
            FLAG_Finished = 2, // since it was loaded
            FLAG_Done = 4
        };

        // Always inlined.
        void Set(TUINT32 a_uiFlags) TSTRIPPED;
        void Clear(TUINT32 a_uiFlags) TSTRIPPED;
        TBOOL IsSet(TUINT32 a_uiFlags) const TSTRIPPED;

        TUINT32 m_uiFlags; // 0x0
    };

    struct Level {
        TINT m_iNumRequired;        // 0x0
        LevelFlags m_oFlags;        // 0x4
        TINT m_iNumber;             // 0x8
        const TCHAR *m_szName;      // 0xC
        const TCHAR *m_szFile;      // 0x10
        const TCHAR **m_aszRequired; // 0x14: the levels that have to be done before
    };

    // "GameData" in LevelData.trb
    struct GameData {
        TINT m_iNumLevels; // 0x0
        TINT m_iUnused4;   // 0x4: 0; LevelData has its current event here
        Level *m_pLevels;  // 0x8
    };

    // "LevelData" in a level's file
    struct LevelData {
        TINT m_iNumEvents; // 0x0
        TINT m_iCurrent;   // 0x4
        Event *m_pEvents;  // 0x8
    };

    // The events that belong to no level.
    struct SubQuest {
        void Reset();
        void ClearEntities();

        TINT m_iNumEvents; // 0x0
        TINT m_iUnused4;   // 0x4: 0; LevelData has its current event here
        Level *m_pLevel;   // 0x8
        Event *m_pEvents;  // 0xC
    };

    // "GameSubQuestData" in SubQuestData.trb
    struct SubQuestData {
        void Reset();
        void ClearEntities();

        TINT m_iNumSubQuests;   // 0x0
        SubQuest *m_pSubQuests; // 0x4
    };

    // What opens a bonus level, by the names of the events: four of them.
    struct BonusLevel {
        TINT m_iLevel;                // 0x0
        TINT m_iTrophy;               // 0x4
        const TCHAR *m_aszItems[4];   // 0x8
        const TCHAR *m_aszPictures[4]; // 0x18
    };

    // "Main" in GEMBonusData.trb
    struct BonusData {
        enum {
            NUM_LEVELS = 8
        };

        const TCHAR *m_szName;            // 0x0: "GEMData"; not read
        BonusLevel m_aLevels[NUM_LEVELS]; // 0x4
    };

    enum {
        LEVEL_A1L1,
        LEVEL_A1L2,
        LEVEL_A1L3,
        LEVEL_A1L4,
        LEVEL_A1L5,
        LEVEL_A2L1,
        LEVEL_A2L2,
        LEVEL_A2L4,
        LEVEL_A3L2,
        LEVEL_A3L3,
        LEVEL_BaseCamp1,
        LEVEL_BaseCamp2,
        LEVEL_BaseCamp3,
        NUM_LEVELS_NOT_COUNTED = 12, // the base camps and the bonus levels
        MAX_NAME = 16
    };

    // The numbers of what is found in a level.
    typedef T2Vector<TINT, 11> Finds;

    AGameEventManager();
    ~AGameEventManager();

    void Update(TFLOAT a_fDeltaTime);
    // Loads the data of the whole game, and frees it.
    void Load();
    void Free();
    // The same for one level.
    void LoadLevel(const TString8 &a_rcLevel);
    void FreeLevel();
    // No level is the current one any more.
    void LeaveLevel();
    void ClearSaved();
    // Nothing is done any more.
    void Reset();
    // The entity that starts the event a_szEvent ("LEVEL-001").
    void SetEventEntity(const TCHAR *a_szEvent, ABaseEntity *a_pEntity);
    void WalkEvents();
    void DoNextEvent();
    // Loads the level's data, after the terrain is loaded.
    void GoToLevel(TString8 &a_rLevel, TBOOL a_bQuiet);
    // Does what comes after the level. TFALSE if there is nothing.
    TBOOL DoLastEvent();
    void StartLevel();
    // Does the next event with this action; those between count as done.
    void SkipToEvent(TINT a_iAction);
    void SkipToEndLevel();
    void SetFinished(LevelFlags &a_rFlags);
    // Tell the event's entity that it starts, that it is done, or that it
    // isn't any more.
    void OnEventStarted(Event *a_pEvent);
    void SetEventDone(Event *a_pEvent);
    void SetEventNotDone(Event *a_pEvent);
    // The index of the current level's event a_iId, or -1.
    TINT GetEventIndex(TINT a_iId);
    const TCHAR *GetCurrentLevelName();
    const TCHAR *GetLevelFile(TINT a_iLevel);
    // The name of a level in the player's language.
    const TWCHAR *GetLevelName(TINT a_iLevel);
    TBOOL IsSubQuest(const TString8 &a_rcName);
    TBOOL DoSubQuestEvent(const TString8 &a_rcSubQuest, TINT a_iEvent);
    // Whether one of these flags of a level or a sub quest is set.
    TBOOL HasLevelFlags(const TString8 &a_rcLevel, TUINT32 a_uiFlags);
    // Whether a level is done.
    TBOOL IsLevelDone(const TString8 &a_rcLevel) { return HasLevelFlags(a_rcLevel, LevelFlags::FLAG_Done); }
    // Whether the levels before it are done.
    TBOOL IsLevelOpen(const TString8 &a_rcLevel);
    // Moves the players to it.
    void MoveToEntity(ABaseEntity *a_pEntity);
    void MoveTo(const TVector4 &a_rcPosition);
    // A number of three digits.
    TString8 FormatEventId(TINT a_iId);
    // Takes the number off the end of an event's name and returns it.
    TINT SplitEventName(TString8 &a_rName);
    TBOOL GoToBaseCamp();
    // Does the event with this name. a_bQuiet: its entity isn't told.
    TBOOL DoEvent(const TString8 &a_rcEvent, TBOOL a_bQuiet);
    void EndInGame();
    void StartEvent(Event *a_pEvent);
    Event *GetCurrentEvent();
    void SetCurrentEvent(TINT a_iEvent);
    TString8 GetCurrentEventName();
    // Whether the current event is the one before the end of the level.
    TBOOL IsLastEvent();
    TBOOL PlayLastMovie();
    TBOOL IsInBaseCamp();
    void SetSecretBonus(TINT a_iSecretBonus);
    TBOOL IsInSpecialLevel();
    TINT GetSecretBonus();
    TBOOL IsInSecretBonusLevel();
    TBOOL IsInBonusLevel();
    TBOOL IsBaseCamp(const TCHAR *a_szLevel);
    TBOOL IsBaseCamp(TINT a_iLevel);
    void RestoreAfterRestart();
    // The number of the current level, or -1.
    TINT GetCurrentLevelNumber();
    TBOOL CanStartEvent(TINT a_iId);
    void RestoreAfterLoad();
    // Goes on with the saved game.
    void ContinueGame();
    void SaveNextLevel();
    // Puts what is done in a_pGame (TNULL: the current slot).
    void SaveLevel(TINT a_iLevel, ASavedGame *a_pGame, TBOOL a_bEvents, TBOOL a_bAlways);
    void SaveProgress(AGameProgress *a_pGame, TBOOL a_bEvents);
    void SaveSubQuests(AGameProgress *a_pGame);
    void QuickSave();
    void SaveAndAutosave();
    void RestoreSaved();
    void MoveToStart();
    // Where the players start.
    const TVector4 &GetStartPosition();
    void RestoreSubQuests();
    // Whether the event of a sub quest is done.
    TBOOL IsSubQuestDone(const TCHAR *a_szEvent);
    void CreateNameTables();
    // The numbers of a sub quest and of a level by the name, or -1.
    TINT GetSubQuestIndex(const TString8 &a_rcName);
    TINT GetLevelIndex(const TString8 &a_rcLevel);
    void SetBaseCampsDone(TINT a_iLevel);
    // The levels before it are done; and the level too.
    void SetRequiredDone(const TString8 &a_rcLevel);
    void SetLevelDone(const TString8 &a_rcLevel);
    TBOOL IsRequired(TINT a_iLevel, TINT a_iRequired, TBOOL a_bBaseCamp);
    // How much is done and found in a game.
    TINT GetNumDone(const ASavedGame &a_rcGame);
    TINT GetNumFound(const ASavedGame &a_rcGame);
    void UpdateBonusLevels();
    // Whether all four items of a bonus level are found.
    TBOOL IsBonusLevelOpen(TINT a_iLevel);
    // The bonus level that gives a trophy, or -1.
    TINT GetBonusLevel(TINT a_iTrophy);
    // What is found in a level, and whether that is found.
    void GetFinds(const TString8 &a_rcLevel, Finds &a_rFinds);
    TBOOL IsFound(TINT a_iFind);
    // The bonus level that an item belongs to, or -1, and which of its four it
    // is.
    TINT FindBonusItem(const TCHAR *a_szName, TINT *a_piItem);
    // The picture of that one, and whether it is found.
    const TCHAR *GetBonusPicture(TINT a_iTrophy, TINT a_iItem, TBOOL *a_pbFound);
    void OnLevelInputStart();
    void OnLevelInputStop();
    void ShowEndLevelSave();
    void EndLevel(Event *a_pEvent);
    void EnterLevel(const TCHAR *a_szLevel, TBOOL a_bQuiet);
    void LoadNextLevel(Event *a_pEvent, TBOOL a_bQuiet);
    // The last of the levels that are done.
    TINT GetLastDoneLevel();
    // The last base camp that is open, or -1.
    TINT GetLastBaseCamp();
    // "BASE" is the last base camp.
    void ReplaceBaseCampName(TString8 &a_rLevel);
    void CreateLoadingText();
    // Shows the "loading" text alone.
    void ShowLoading(TBOOL a_bShow);
    void ShowOnlyLoading();

    TINT GetNumToDo() const { return m_pGameData->m_iNumLevels; }

    // Always inlined.
    void DeleteLoadingText() TSTRIPPED;

    static AGameEventManager *ms_pSingleton;

    TTRB m_oGameTRB;             // 0x4
    GameData *m_pGameData;       // 0x144
    TTRB m_oLevelTRB;            // 0x148
    LevelData *m_pLevelData;     // 0x288
    TTRB m_oSubQuestTRB;         // 0x28C
    SubQuestData *m_pSubQuestData; // 0x3CC
    TTRB *m_pBonusTRB;           // 0x3D0
    BonusData *m_pBonusData;     // 0x3D4
    TINT m_iLevel;               // 0x3D8: the current one, or -1
    TBOOL m_bQuiet;              // 0x3DC: the event is done without telling its entity
    TINT m_iUnused3E0;              // 0x3E0
    AGameProgress m_oSaved;       // 0x3E4
    TString8 m_strMovie1;        // 0x400
    TString8 m_strMovie2;        // 0x40C
    TString8 m_strNextEvent;     // 0x418: waits until the movie is over
    TINT m_iContinuing;              // 0x424: 1 when a saved game goes on
    TINT m_iSecretBonus;              // 0x428
    TINT m_iInLevel;              // 0x42C: 1 in a level
    THashTable m_oLevelNames;    // 0x430
    THashTable m_oSubQuestNames; // 0x45C
    ALoadingText *m_pLoadingText; // 0x488
    TBOOL m_bShowLoading;        // 0x48C: the buttons don't work
    TINT m_iOldGroups;           // 0x490: the GUI's groups before
    TINT m_iPaused;              // 0x494
};

#endif
