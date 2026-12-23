#ifndef GAME_TUNK7F05023C_H
#define GAME_TUNK7F05023C_H

#include "toshi/TSingleton.h"
#include "toshi/TTRB.h"
#include "game/TUnk7F18DC14.h"

class TUnk7F05023C;

template <> class TSingleton<TUnk7F05023C> {
public:
    TSingleton();
    ~TSingleton();

    static TUnk7F05023C *ms_pSingleton __asm__("lbl_801351E8");
};

struct TUnk7F050228 {
    TUnk7F050228();

    TINT m_iUnk4; // 0x0
    TINT m_iUnk8; // 0x4
};

// Draws the menus' background: a movie, an effect or nothing.
class TUnk7F072E50 {
public:
    TUnk7F072E50() __asm__("fn_7F072E50");
    ~TUnk7F072E50();

    void Unk7F072EC0() __asm__("fn_7F072EC0");
    void Unk7F073054() __asm__("fn_7F073054");
    void Unk7F073294() __asm__("fn_7F073294");

    TUINT8 m_aUnk[0x20];
    TINT m_iUnk20; // 0x20
};

// The front end's data ("Main" in data/gui/frontendmenudata.trb).
struct TUnk7F05023CData {
    TUINT8 m_aUnk00[0x4C];
    TFLOAT m_afColour[3]; // 0x4C: red, green, blue
};

// Holds the front end's data and what is behind the menus (0xA0 bytes).
class TUnk7F05023C : public TSingleton<TUnk7F05023C> {
public:
    // m_iType: what is behind the menus
    enum {
        Type_None = 0,
        Type_Unk1 = 1,
        Type_Unk2 = 2,
        Type_Movie = 3
    };

    TUnk7F05023C();

    void Unk7F05030C();
    void LoadData();
    void FreeData();
    void Unk7F050D14(TINT a_iUnk4, TINT a_iUnk8);
    void Unk7F050D20(TINT a_iUnk4);
    void Unk7F050D28();
    void Unk7F050D40();
    void Unk7F050D58();
    void Unk7F050D6C();
    void Unk7F050D80();
    void Unk7F050E08();
    void Unk7F050E54();
    void Unk7F050EAC();
    void Unk7F050F04();
    void Unk7F05100C();
    void Unk7F051010(TINT a_iState);
    void Unk7F0510CC(TINT a_iType);
    void Unk7F051124(TFLOAT a_fDeltaTime);

    TUnk7F050228 m_oUnk04;     // 0x4
    TTRB *m_pTRB;              // 0xC
    TUnk7F05023CData *m_pData; // 0x10
    TUnk7F18DC14 m_oUnk14;     // 0x14
    TINT m_iType;              // 0x8C
    TBOOL m_bShown;            // 0x90
    TUnk7F072E50 *m_pUnk94;    // 0x94
    TINT m_iUnk98;             // 0x98

    virtual ~TUnk7F05023C();
};

#endif
