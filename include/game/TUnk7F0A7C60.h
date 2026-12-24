#ifndef GAME_TUNK7F0A7C60_H
#define GAME_TUNK7F0A7C60_H

#include "toshi/Defines.h"

// The settings part of a save file.
class TUnk7F0A7F4C {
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

class TUnk7F0A7938 {
public:
    TFLOAT m_fUnk0;
    TINT16 m_iUnk4;
    TINT16 m_iUnk6;
    TINT m_iUnk8;

    TUnk7F0A7938();
    void Reset();
    TBOOL IsValid() ;
};

class TUnk7F0A79E0 {
public:
    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TINT m_iUnk18;

    TUnk7F0A79E0();
    void Clear();
    TBOOL IsSet();
};

// One game's progress.
class TUnk7F0A7A5C : public TUnk7F0A79E0 {
public:
    TUnk7F0A7A5C() ;

    TINT m_aaiCounts[22][2]; // 0x1C: the pickups of each type that each player has
    TUINT16 m_au16UnkCC[4]; // 0xCC
    TINT m_iUnkD4;          // 0xD4
    TUINT8 m_auiUnkD8[13];  // 0xD8
    TUINT8 m_aUnkE5[3];     // 0xE5
    TUnk7F0A7938 m_aoUnkE8[9]; // 0xE8
    TUINT8 m_uiUnk154;      // 0x154

    void Reset() ;
    TBOOL IsValid() ;
};

// A save slot: whether it is used, and its game.
class TUnk7F0A7C28Record {
public:
    TUnk7F0A7C28Record() { m_iUnk0 = 0; }

    TINT m_iUnk0;
    TUnk7F0A7A5C m_oUnk4;

    TBOOL IsValid() ;
};

// A save file: header, three slots, settings.
class TUnk7F0A7D38 {
public:
    TCHAR m_szMagic[4];
    TINT m_iUnk4;
    TINT m_iUnk8;
    TUnk7F0A7C28Record m_aoUnkC[3];
    TUnk7F0A7F4C m_oUnk420;

    void ResetSettings();
    TUnk7F0A7C28Record &GetSlot(TINT a_iIndex) { return m_aoUnkC[a_iIndex]; }
};

// A save file's image: the buffer at 0x8 (freed by the destructor) and the
// aligned pointer to its header.
class TUnk7F0A7C60 {
public:
    TUnk7F0A7C60() ;
    ~TUnk7F0A7C60();

    TUINT m_uiUnk0;
    TUINT m_uiUnk4;
    TUINT8 *m_pUnk8;
    TUnk7F0A7D38 *m_pUnkC;

    void ResetSettings();
    void UpdateChecksum();
    void CopyFrom(TUnk7F0A7C60 *a_pSrc);
    TINT ComputeChecksum() ;
    void ResetHeader() ;
    TBOOL IsValid() ;
};

#endif
