#ifndef GAME_TUNK7F10E30CENTRY_H
#define GAME_TUNK7F10E30CENTRY_H

#include "game/TUnk7F10C694.h"
#include "game/TUnk80135098.h"
#include "game/TUnk7F165750.h"
#include "toshi/T2DList.h"

class APlayerEntity;
class AVisibleEntity;

struct TUnk7F0FE0ACSub {
    TUINT8 m_aPad[0x78];
    TINT m_iUnk78;
};

// A player's entry in the score display (0x130 bytes). Code in
// game/Unk7F0FE0AC.cpp.
class TUnk7F10E30CEntry : public T2DList<TUnk7F10E30CEntry>::Node {
public:
    TUnk7F10E30CEntry() __asm__("fn_7F0FE0AC");
    ~TUnk7F10E30CEntry();

    // Forgets the player, and takes one.
    void Unk7F0FE1D8() __asm__("fn_7F0FE1D8");
    void Unk7F0FE270(APlayerEntity *a_pPlayer) __asm__("fn_7F0FE270");
    void Unk7F0FE5F4(TFLOAT a_fDeltaTime) __asm__("fn_7F0FE5F4");
    TUnk80135098Controller GetController() const { return m_oController; }

    // Whether it hits harder for a while.
    TBOOL HasUnk110() const { return m_fUnk110 > 0.0f; }

    void Unk7F0FE978() __asm__("fn_7F0FE978");
    void Unk7F0FE318() __asm__("fn_7F0FE318");
    void Unk7F0FE384(TINT a_iDelta) __asm__("fn_7F0FE384");
    void Unk7F0FE770(TFLOAT a_fDelta) __asm__("fn_7F0FE770");
    void Unk7F0FE990(TINT a_iDelta) __asm__("fn_7F0FE990");
    TFLOAT Unk7F0FED50() __asm__("fn_7F0FED50");
    TFLOAT Unk7F0FEB64() __asm__("fn_7F0FEB64");
    void Unk7F0FEB14(TFLOAT a_fA, TFLOAT a_fB) __asm__("fn_7F0FEB14");
    void Unk7F0FEC08(TFLOAT a_fUnk) __asm__("fn_7F0FEC08");
    // Gives it a controller.
    void Unk7F0FED1C(TUnk80135098Controller a_oController) __asm__("fn_7F0FED1C");
    void Unk7F0FE354() __asm__("fn_7F0FE354");
    void Unk7F0FEC44() __asm__("fn_7F0FEC44");
    void Unk7F0FEA50(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fC) __asm__("fn_7F0FEA50");
    void Unk7F0FED84() __asm__("fn_7F0FED84");
    void Unk7F0FEBB0(TFLOAT a_fUnk) __asm__("fn_7F0FEBB0");
    void Unk7F0FE470() __asm__("fn_7F0FE470");
    TFLOAT Unk7F0FEAA4() __asm__("fn_7F0FEAA4");
    void Unk7F0FE55C(TFLOAT a_fUnk) __asm__("fn_7F0FE55C");
    TFLOAT Unk7F0FE5D0() __asm__("fn_7F0FE5D0");
    void Unk7F0FECA8(TINT a_iValue) __asm__("fn_7F0FECA8");
    void Unk7F0FE4D8() __asm__("fn_7F0FE4D8");
    void Unk7F0FE9CC(TINT a_iValue) __asm__("fn_7F0FE9CC");

    TUnk80135098Controller m_oController; // 0x8
    APlayerEntity *m_pPlayer; // 0x10
    TINT m_iUnk14;
    TINT m_iUnk18;
    TFLOAT m_fUnk1C;
    TINT m_iUnk20;
    TUINT8 m_aUnk24[0x0C];
    TUnk7F10C694 m_oUnk30;
    TUnk7F0FE0ACSub *m_pUnkB0;
    TUINT8 m_aUnkB4[0x0C];
    TUnk7F165750 m_oUnkC0;
    TINT m_iUnk100;
    TFLOAT m_fUnk104;
    TFLOAT m_fUnk108;
    TFLOAT m_fUnk10C;
    TFLOAT m_fUnk110;
    TFLOAT m_fUnk114;
    TFLOAT m_fUnk118;
    TFLOAT m_fUnk11C;
    TINT m_iUnk120;
    TINT m_iUnk124;
    TINT m_iUnk128;
    TUINT8 m_aUnk12C[4];
};

#endif
