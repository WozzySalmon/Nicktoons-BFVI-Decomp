#ifndef GAME_ASAVEFILE_H
#define GAME_ASAVEFILE_H

#include "toshi/Defines.h"

// The settings part of a save file.
class AGameSettings {
public:
    TFLOAT m_fEffectsVolume;   // 0x00
    TFLOAT m_fSpeechVolume;   // 0x04
    TFLOAT m_fMusicVolume;   // 0x08
    TUINT8 m_uiSpeakerMode;  // 0x0C
    TUINT8 m_uiVibration;  // 0x0D
    TUINT8 m_uiButtonConfig;  // 0x0E
    TUINT8 m_uiSubtitles;  // 0x0F
    TUINT8 m_uiFoundCheats; // 0x10

    void SetEffectsVolume(TFLOAT a_fValue);
    void SetVibration(void *a_pValue);
    void SetSpeechVolume(TFLOAT a_fValue);
    void SetMusicVolume(TFLOAT a_fValue);
    void SetSpeakerMode(TUINT8 a_uiValue);
    void SetButtonConfig(TUINT8 a_uiValue);
    void SetSubtitles(TUINT8 a_uiValue);
    void SetFoundCheats(TUINT8 a_uiValue);
    TUINT8 GetSpeakerMode();
    void Reset() ;
    TBOOL IsValid() ;
    void Apply() ;
};

class ABonusLevelRecord {
public:
    TFLOAT m_fBestTime;
    TINT16 m_iUnused4;
    TINT16 m_iUnused6;
    TINT m_iFound;

    ABonusLevelRecord();
    void Reset();
    TBOOL IsValid() ;
};

class AGameProgress {
public:
    TINT m_iLevel;
    TINT m_iEvent;
    TINT m_iLevelsDone;
    TINT m_iEventsDone1;
    TINT m_iEventsDone2;
    TINT m_iSubQuestEvents1;
    TINT m_iSubQuestEvents2;

    AGameProgress();
    void Clear();
    TBOOL IsSet();
};

// One game's progress.
class ASavedGame : public AGameProgress {
public:
    ASavedGame() ;

    TINT m_aaiCounts[22][2]; // 0x1C: the pickups of each type that each player has
    TUINT16 m_au16DemolitionCounts[4]; // 0xCC
    TINT m_iTerrainGroup;          // 0xD4
    TUINT8 m_auiUnkD8[13];  // 0xD8
    TUINT8 m_aUnkE5[3];     // 0xE5
    ABonusLevelRecord m_aoBonusRecords[9]; // 0xE8
    TUINT8 m_uiCostumes;      // 0x154

    void Reset() ;
    TBOOL IsValid() ;
};

// A save slot: whether it is used, and its game.
class ASaveSlot {
public:
    ASaveSlot() { m_iUsed = 0; }

    TINT m_iUsed;
    ASavedGame m_oGame;

    TBOOL IsValid() ;
};

// A save file: header, three slots, settings.
class ASaveFileData {
public:
    TCHAR m_szMagic[4];
    TINT m_iDataSize;
    TINT m_iChecksum;
    ASaveSlot m_aoSlots[3];
    AGameSettings m_oSettings;

    void ResetSettings();
    ASaveSlot &GetSlot(TINT a_iIndex) { return m_aoSlots[a_iIndex]; }
};

// A save file's image: the buffer at 0x8 (freed by the destructor) and the
// aligned pointer to its header.
class ASaveFile {
public:
    ASaveFile() ;
    ~ASaveFile();

    TUINT m_uiSize;
    TUINT m_uiBufferSize;
    TUINT8 *m_pBuffer;
    ASaveFileData *m_pData;

    void ResetSettings();
    void UpdateChecksum();
    void CopyFrom(ASaveFile *a_pSrc);
    TINT ComputeChecksum() ;
    void ResetHeader() ;
    TBOOL IsValid() ;
};

#endif
