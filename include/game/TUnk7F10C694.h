#ifndef GAME_TUNK7F10C694_H
#define GAME_TUNK7F10C694_H

#include "toshi/TVector4.h"

class ABaseEntity;

class TUnk7F10C694Entry {
public:
    TUnk7F10C694Entry() __asm__("fn_7F10D290");

    void *m_pUnk0;          // 0x00
    TUINT8 m_aUnk04[0x0C];  // 0x04
    TVector4 m_vUnk10;      // 0x10
};

// Code in game/Unk7F10C694.cpp.
class TUnk7F10C694 {
public:
    TUnk7F10C694(ABaseEntity *a_pOwner);
    ~TUnk7F10C694();

    TINT GetCount() __asm__("fn_7F0050A0");
    TUnk7F10C694Entry *Unk7F10D024() __asm__("fn_7F10D024");
    void Unk7F10C718(void *a_pUnk);
    const TVector4 *Unk7F10C754(void *a_pUnk);
    void Unk7F10C860();
    TBOOL Unk7F10C8BC(void *a_pUnk);
    void Unk7F10C924() __asm__("fn_7F10C924");
    void Unk7F10C7C8(void *a_pUnk) __asm__("fn_7F10C7C8");
    void Unk7F10D020() __asm__("fn_7F10D020");
    void Unk7F10D19C() __asm__("fn_7F10D19C");

    TINT m_iCount;                      // 0x00
    TUINT8 m_aUnk04[0x0C];              // 0x04
    TUnk7F10C694Entry m_aEntries[3];    // 0x10
    void *m_pOwner;                     // 0x70
};

#endif
