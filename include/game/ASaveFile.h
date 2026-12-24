#ifndef GAME_ASAVEFILE_H
#define GAME_ASAVEFILE_H

#include "toshi/Defines.h"

// The settings part of a save file.
class AGameSettings {
public:
    TFLOAT m_fUnk0;   // 0x00
    TFLOAT m_fUnk4;   // 0x04
    TFLOAT m_fUnk8;   // 0x08
    TUINT8 m_uiUnkC;  // 0x0C
    TUINT8 m_uiUnkD;  // 0x0D
    TUINT8 m_uiUnkE;  // 0x0E
    TUINT8 m_uiUnkF;  // 0x0F
    TUINT8 m_uiUnk10; // 0x10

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
    TFLOAT m_fUnk0;
    TINT16 m_iUnk4;
    TINT16 m_iUnk6;
    TINT m_iUnk8;

    ABonusLevelRecord();
    void Reset();
    TBOOL IsValid() ;
};

class AGameProgress {
public:
    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TINT m_iUnk18;

    AGameProgress();
    void Clear();
    TBOOL IsSet();
};

// One game's progress.
class ASavedGame : public AGameProgress {
public:
    ASavedGame() ;

    TINT m_aaiCounts[22][2]; // 0x1C: the pickups of each type that each player has
    TUINT16 m_au16UnkCC[4]; // 0xCC
    TINT m_iUnkD4;          // 0xD4
    TUINT8 m_auiUnkD8[13];  // 0xD8
    TUINT8 m_aUnkE5[3];     // 0xE5
    ABonusLevelRecord m_aoUnkE8[9]; // 0xE8
    TUINT8 m_uiUnk154;      // 0x154

    void Reset() ;
    TBOOL IsValid() ;
};

// A save slot: whether it is used, and its game.
class ASaveSlot {
public:
    ASaveSlot() { m_iUnk0 = 0; }

    TINT m_iUnk0;
    ASavedGame m_oUnk4;

    TBOOL IsValid() ;
};

// A save file: header, three slots, settings.
class ASaveFileData {
public:
    TCHAR m_szMagic[4];
    TINT m_iUnk4;
    TINT m_iUnk8;
    ASaveSlot m_aoUnkC[3];
    AGameSettings m_oUnk420;

    void ResetSettings();
    ASaveSlot &GetSlot(TINT a_iIndex) { return m_aoUnkC[a_iIndex]; }
};

// A save file's image: the buffer at 0x8 (freed by the destructor) and the
// aligned pointer to its header.
class ASaveFile {
public:
    ASaveFile() ;
    ~ASaveFile();

    TUINT m_uiUnk0;
    TUINT m_uiUnk4;
    TUINT8 *m_pUnk8;
    ASaveFileData *m_pUnkC;

    void ResetSettings();
    void UpdateChecksum();
    void CopyFrom(ASaveFile *a_pSrc);
    TINT ComputeChecksum() ;
    void ResetHeader() ;
    TBOOL IsValid() ;
};

#endif
