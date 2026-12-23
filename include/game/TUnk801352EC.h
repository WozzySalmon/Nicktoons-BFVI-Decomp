#ifndef GAME_TUNK801352EC_H
#define GAME_TUNK801352EC_H

#include "toshi/Defines.h"

class TTRB;

// The object at lbl_801352EC. Code in game/Unk7F08C1C8.cpp.
class TUnk801352EC {
public:
    virtual ~TUnk801352EC();

    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F08DBC0");
    TBOOL Unk7F08CDD8() __asm__("fn_7F08CDD8");
    void Unk7F08D3A4() __asm__("fn_7F08D3A4");
    TBOOL Unk7F08DA14() __asm__("fn_7F08DA14");
    void Unk7F08E2F4() __asm__("fn_7F08E2F4");
    TBOOL Unk7F08DA74() __asm__("fn_7F08DA74");

    // Loads the level's terrain (TFALSE: it has no collision).
    TTRB *LoadTerrain(const TCHAR *a_szPath, TBOOL a_bCollision) __asm__("fn_7F08CED8");
    void Unk7F08D334() __asm__("fn_7F08D334");

    TBOOL IsUnkC45C() const TSTRIPPED;

    TUINT8 m_aUnk0000[0xC45C];
    TINT m_iUnkC45C; // 0xC45C
    TUINT8 m_aUnkC460[8];
    TINT m_iUnkC468; // 0xC468
    TUINT8 m_aUnkC46C[0x10];
};

inline TBOOL TUnk801352EC::IsUnkC45C() const { return m_iUnkC45C != 0; }

extern TUnk801352EC *lbl_801352EC __asm__("lbl_801352EC");

#endif
