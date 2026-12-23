#ifndef GAME_TUNK7F0AF39C_H
#define GAME_TUNK7F0AF39C_H

#include "toshi/Defines.h"

class ABaseEntity;
class ABaseMenuState;
class TTRB;
class ATRBLoaderJob;

struct TUnk7F0AF39CRecord {
    TINT m_aiUnk[4];
};

struct TUnk7F0AF39CMain {
    TINT m_iUnk;
    TUnk7F0AF39CRecord m_aRecords[1];
};

// The bonus game that is played (0xB40 bytes): the players take turns, in
// three rounds. Code in game/Unk7F0AE88C.cpp.
class TUnk7F0AF39C {
public:
    TUnk7F0AF39C() __asm__("fn_7F0AF39C");
    ~TUnk7F0AF39C();

    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0AF998");
    // A player reaches the end (or falls).
    void Unk7F0AFD6C(ABaseEntity *a_pEntity, TINT a_iUnk) __asm__("fn_7F0AFD6C");
    void Unk7F0AFE6C() __asm__("fn_7F0AFE6C");
    void Unk7F0AF8CC(TFLOAT a_fValue) __asm__("fn_7F0AF8CC");
    // A player's time of a round, or -1.
    TFLOAT Unk7F0B0464(TINT a_iRow, TINT a_iCol) __asm__("fn_7F0B0464");
    // The best time of a bonus level, or -1.
    void Unk7F0B0260(TINT a_iLevel, TINT &a_riMinutes, TINT &a_riSeconds) __asm__("fn_7F0B0260");
    TBOOL Unk7F0B047C(TINT a_iRow, TINT a_iCol) __asm__("fn_7F0B047C");
    void Unk7F0AF748(TINT a_iValue) __asm__("fn_7F0AF748");
    void Unk7F0B0004() __asm__("fn_7F0B0004");
    void Unk7F0B0324(ABaseMenuState *a_pState, TINT a_iValue) __asm__("fn_7F0B0324");
    void Unk7F0B0604() __asm__("fn_7F0B0604");
    void Unk7F0AFF8C() __asm__("fn_7F0AFF8C");
    void Unk7F0AF5E8(const TCHAR *a_szPath) __asm__("fn_7F0AF5E8");
    // Whether the file has loaded.
    TBOOL Unk7F0AF65C() __asm__("fn_7F0AF65C");
    void Unk7F0AF8DC() __asm__("fn_7F0AF8DC");
    void Unk7F0AF6E4(TINT a_iIndex) __asm__("fn_7F0AF6E4");
    TBOOL Unk7F0B04AC(TINT a_iRow, TINT a_iCol) __asm__("fn_7F0B04AC");
    // The player who won a round, or -1.
    TINT Unk7F0B0518(TINT a_iCol) __asm__("fn_7F0B0518");
    TBOOL Unk7F0B0590() __asm__("fn_7F0B0590");
    void Unk7F0B036C() __asm__("fn_7F0B036C");

    TUINT8 m_aUnk00[4];
    ATRBLoaderJob *m_pUnk04;
    TTRB *m_pUnk08;
    void *m_pMain0C;
    TUnk7F0AF39CRecord *m_pUnk10;
    TINT m_iUnk14; // 0x14: the round?
    TUINT8 m_aUnk18[4];
    TINT m_iUnk1C; // 0x1C
    TUINT8 m_aUnk20[4];
    TINT m_iUnk24;
    TINT m_iUnk28;
    TFLOAT m_afUnk2C[2][3];
    TFLOAT m_fUnk44; // 0x44: the time
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[4];
    TINT m_iUnk50; // 0x50: what a player has picked up?
    TINT m_iUnk54;
    TUINT8 m_aUnk58[0xb40 - 0x58];
};

extern TUnk7F0AF39C *lbl_801354FC __asm__("lbl_801354FC");

#endif
