#ifndef GAME_TUNKSTATEMGR_H
#define GAME_TUNKSTATEMGR_H

#include "toshi/Defines.h"

class AGameState;

// The stack of game states (0x64 bytes), kept in lbl_801351C8. Code in
// game/Unk7F045B74.cpp.
class TUnkStateMgr {
public:
    TUnkStateMgr() __asm__("fn_7F045B74");
    virtual ~TUnkStateMgr();

    void Create() __asm__("fn_7F045BEC");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F045EF4");
    void Unk7F045FF4() __asm__("fn_7F045FF4");
    void Unk7F046434() __asm__("fn_7F046434");
    void Unk7F04676C() __asm__("fn_7F04676C");
    void fn_7F0460C0(void *a_pState) __asm__("fn_7F0460C0");
    void Unk7F046234() __asm__("fn_7F046234");
    AGameState *Unk7F04640C() __asm__("fn_7F04640C");
    void Unk7F046518(TBOOL a_bUnk) __asm__("fn_7F046518");
    void Unk7F046638(TFLOAT a_fUnk) __asm__("fn_7F046638");
    void Unk7F04686C(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F04686C");
    void Unk7F0465E4(TFLOAT a_fValue) __asm__("fn_7F0465E4");
    TBOOL Unk7F046690() __asm__("fn_7F046690");

    TUINT8 m_aUnk00[0x60];
};

#endif
