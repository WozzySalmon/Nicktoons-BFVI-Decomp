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

    void Unk7F0A8118(TFLOAT a_fValue);
    void Unk7F0A8138(void *a_pValue);
    void Unk7F0A8120(TFLOAT a_fValue);
    void Unk7F0A8128(TFLOAT a_fValue);
    void Unk7F0A8130(TUINT8 a_uiValue);
    void Unk7F0A8154(TUINT8 a_uiValue);
    void Unk7F0A815C(TUINT8 a_uiValue);
    void Unk7F0A8164(TUINT8 a_uiValue);
    TUINT8 Unk7F0A816C();
    void Unk7F0A7F4C() __asm__("fn_7F0A7F4C");
    TBOOL Unk7F0A8074() __asm__("fn_7F0A8074");
    void Unk7F0A7FC4() __asm__("fn_7F0A7FC4");
};

class TUnk7F0A7938 {
public:
    TFLOAT m_fUnk0;
    TINT16 m_iUnk4;
    TINT16 m_iUnk6;
    TINT m_iUnk8;

    TUnk7F0A7938();
    void Unk7F0A7968();
    TBOOL Unk7F0A798C() __asm__("fn_7F0A798C");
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
    void Unk7F0A7A10();
    TBOOL Unk7F0A7A38();
};

// One game's progress.
class TUnk7F0A7A5C : public TUnk7F0A79E0 {
public:
    TUnk7F0A7A5C() __asm__("fn_7F0A7A5C");

    TINT m_aaiCounts[22][2]; // 0x1C: the pickups of each type that each player has
    TUINT16 m_au16UnkCC[4]; // 0xCC
    TINT m_iUnkD4;          // 0xD4
    TUINT8 m_auiUnkD8[13];  // 0xD8
    TUINT8 m_aUnkE5[3];     // 0xE5
    TUnk7F0A7938 m_aoUnkE8[9]; // 0xE8
    TUINT8 m_uiUnk154;      // 0x154

    void Unk7F0A7AB4() __asm__("fn_7F0A7AB4");
    TBOOL Unk7F0A7B44() __asm__("fn_7F0A7B44");
};

// A save slot: whether it is used, and its game.
class TUnk7F0A7C28Record {
public:
    TUnk7F0A7C28Record() { m_iUnk0 = 0; }

    TINT m_iUnk0;
    TUnk7F0A7A5C m_oUnk4;

    TBOOL Unk7F0A7C28() __asm__("fn_7F0A7C28");
};

// A save file: header, three slots, settings.
class TUnk7F0A7D38 {
public:
    TCHAR m_szMagic[4];
    TINT m_iUnk4;
    TINT m_iUnk8;
    TUnk7F0A7C28Record m_aoUnkC[3];
    TUnk7F0A7F4C m_oUnk420;

    void Unk7F0A7D38();
    TUnk7F0A7C28Record &GetSlot(TINT a_iIndex) { return m_aoUnkC[a_iIndex]; }
};

// A save file's image: the buffer at 0x8 (freed by the destructor) and the
// aligned pointer to its header.
class TUnk7F0A7C60 {
public:
    TUnk7F0A7C60() __asm__("fn_7F0A7C60");
    ~TUnk7F0A7C60();

    TUINT m_uiUnk0;
    TUINT m_uiUnk4;
    TUINT8 *m_pUnk8;
    TUnk7F0A7D38 *m_pUnkC;

    void Unk7F0A7D5C();
    void Unk7F0A7DE4();
    void Unk7F0A7F20(TUnk7F0A7C60 *a_pSrc);
    TINT Unk7F0A7ED4() __asm__("fn_7F0A7ED4");
    void Unk7F0A7D80() __asm__("fn_7F0A7D80");
    TBOOL Unk7F0A7E18() __asm__("fn_7F0A7E18");
};

#endif
