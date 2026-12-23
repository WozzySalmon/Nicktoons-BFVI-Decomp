#ifndef GAME_TUNK7F119B44_H
#define GAME_TUNK7F119B44_H

#include "toshi/TVector4.h"

class ATurretBob;

// The bubbles that ATurretBob squirts (0x24 bytes). Code in
// game/Unk7F119B44.cpp.
struct TUnk7F119B44Frame {
    TVector4 m_oVec00;
    TVector4 m_oVec10;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TUINT8 m_aUnk28[0x18];
    TFLOAT Unk7F172698(const TVector4 &a_rcVec) __asm__("Unk7F299154__C8TVector4RC8TVector4");
};

class TUnk7F119B44 {
public:
    TUnk7F119B44(ATurretBob *a_pOwner, TFLOAT a_fUnk04, TFLOAT a_fUnk08, TINT a_iUnk0C, TINT a_iUnk10);
    ~TUnk7F119B44();
    void Unk7F11A31C();
    void Unk7F119C9C(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2);
    TINT Unk7F119C54() __asm__("fn_7F119C54");
    void Unk7F119D10(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2);
    void Unk7F11A328(TFLOAT a_fDeltaTime) __asm__("fn_7F11A328"); // its Tick
    void Unk7F119DE0(TUnk7F119B44Frame *a_pFrame) __asm__("fn_7F119DE0");

    void *m_pOwner;
    TFLOAT m_fUnk04;
    TFLOAT m_fUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TUnk7F119B44Frame *m_pFrames;
};

#endif
