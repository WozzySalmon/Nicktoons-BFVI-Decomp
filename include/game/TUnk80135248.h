#ifndef GAME_TUNK80135248_H
#define GAME_TUNK80135248_H

#include "toshi/Defines.h"

// The object at lbl_80135248. Code in game/Unk7F074D34.cpp.
class TUnk80135248 {
public:
    TUnk80135248() __asm__("fn_7F076314");
    virtual ~TUnk80135248();

    void Unk7F0765B8(TINT a_iDescription, TFLOAT a_fUnk) __asm__("fn_7F0765B8");
    void Unk7F076694() __asm__("fn_7F076694");
    void Unk7F0766A8() __asm__("fn_7F0766A8");
    // How many more of a type something still costs.
    void Unk7F076604(TINT a_iLeft, TINT a_iType, TINT a_iEntry) __asm__("fn_7F076604");
    void Unk7F0766BC(const TWCHAR *a_wszText, TFLOAT a_fUnk) __asm__("fn_7F0766BC");
    void Unk7F0767AC(TFLOAT a_fDelta) __asm__("fn_7F0767AC");
    TFLOAT Unk7F076A70() __asm__("fn_7F076A70");

    TBOOL IsShown() const TSTRIPPED;

    TUINT8 m_aUnk000[0x26C];
    TFLOAT m_fUnk26C; // 0x26C
    TINT m_iUnk270;   // 0x270: 3 when it is hidden
    TUINT8 m_aUnk274[0xFB8 - 0x274];
};

inline TBOOL TUnk80135248::IsShown() const { return m_iUnk270 != 3; }

extern TUnk80135248 *lbl_80135248 __asm__("lbl_80135248");

#endif
