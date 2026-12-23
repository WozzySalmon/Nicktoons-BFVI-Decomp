#ifndef GAME_SAVELOADSKU_H
#define GAME_SAVELOADSKU_H

#include "toshi/TObject.h"

class SaveLoadSKU : public TObject {
public:
    SaveLoadSKU(void *a_pSaveData, TBOOL a_bBackground) __asm__("fn_7F0A83C4");
    virtual ~SaveLoadSKU();
    static TClass ms_oClass;

    virtual void Unk4() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk5() __asm__("Unk7F045AFC__10AGameState");
    virtual void Unk6() __asm__("fn_7F0A8AC0");
    virtual void Unk7() __asm__("fn_7F0A8688");
    virtual void OnRemoval() __asm__("fn_7F0A86A8");
    virtual void Unk9() __asm__("OnSuspend__10AGameState");
    virtual void Unk10() __asm__("OnResume__10AGameStateP10AGameState");
    virtual void Unk11() __asm__("fn_7F0A8D14");
    virtual void Unk12() __asm__("fn_7F0A8D6C");
    virtual void Unk13() __asm__("Unk7F045B04__10AGameState");
    virtual void Unk14() __asm__("Unk7F045B0C__10AGameState");
    virtual void Unk15() __asm__("Unk7F045B14__10AGameState");
    virtual void Unk16() __asm__("fn_7F0A874C");
    virtual void Unk17() __asm__("fn_7F0A87B0");
    virtual void Unk18() __asm__("fn_7F0A8810");
    virtual void Unk19() __asm__("fn_7F0A8870");
    virtual void Unk20() __asm__("fn_7F0A88D0");
    virtual void Unk21() __asm__("fn_7F0A8930");
    virtual void Unk22() __asm__("fn_7F0A89DC");
    virtual void Unk23() __asm__("fn_7F0A8A28");
    virtual void Unk24() __asm__("fn_7F0A897C");
    virtual void Unk25() __asm__("fn_7F0A8A74");
    virtual TINT Unk26() __asm__("fn_7F0A8F08");
};

#endif
