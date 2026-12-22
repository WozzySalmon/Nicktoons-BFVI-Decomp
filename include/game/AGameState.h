#ifndef GAME_AGAMESTATE_H
#define GAME_AGAMESTATE_H

#include "toshi/TObject.h"

class AGameState : public TObject {
    TDECLARE_CLASS();

public:
    AGameState() __asm__("fn_7F045304");
    virtual ~AGameState();
    virtual void Unk7F045AF8() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk7F045AFC() __asm__("Unk7F045AFC__10AGameState");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0453F4");
    virtual void OnInsertion() __asm__("fn_7F045518");
    virtual void OnRemoval() __asm__("fn_7F0455CC");
    virtual void Unk7F045748() __asm__("fn_7F045748");
    virtual void OnResume(AGameState *a_pPrev) __asm__("fn_7F04568C");
    virtual void OnActivate() __asm__("fn_7F045820");
    virtual void OnDeactivate() __asm__("fn_7F0458D4");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TINT Unk7F045B0C() __asm__("Unk7F045B0C__10AGameState");
    virtual TINT Unk7F045B14() __asm__("Unk7F045B14__10AGameState");

    TUINT8 m_aUnk[0x28];
};

#endif
