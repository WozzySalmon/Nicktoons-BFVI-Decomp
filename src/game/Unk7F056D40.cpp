// AFrontEndNewGameLoad and SaveLoadSKU.
#include <new>
#include "toshi/TObject.h"
#include "game/TUnk7F0ADD3C.h"

class APreNewGameMenuState;

extern TUnk7F0ADD3C *lbl_801354F0;

void fn_7F058090(APreNewGameMenuState *a_pOwner, TINT a_iResult) __asm__("Unk7F058090__20APreNewGameMenuStatei");

class SaveLoadSKU : public TObject {
public:
    SaveLoadSKU(void *a_pData, TBOOL a_bFlag) __asm__("fn_7F0A83C4");
    virtual ~SaveLoadSKU();

    virtual void Unk3() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk4() __asm__("Unk7F045AFC__10AGameState");
    virtual void Unk5() __asm__("fn_7F0A8AC0");
    virtual void Unk6() __asm__("fn_7F0A8688");
    virtual void OnRemoval() __asm__("fn_7F0A86A8");
    virtual void Unk8() __asm__("OnSuspend__10AGameState");
    virtual void Unk9() __asm__("OnResume__10AGameStateP10AGameState");
    virtual void Unk10() __asm__("fn_7F0A8D14");
    virtual void Unk11() __asm__("fn_7F0A8D6C");
    virtual void Unk12() __asm__("Unk7F045B04__10AGameState");
    virtual void Unk13() __asm__("Unk7F045B0C__10AGameState");
    virtual void Unk14() __asm__("Unk7F045B14__10AGameState");
    virtual void Unk15() __asm__("fn_7F0A874C");
    virtual void Unk16() __asm__("fn_7F0A87B0");
    virtual void Unk17() __asm__("fn_7F0A8810");
    virtual void Unk18() __asm__("fn_7F0A8870");
    virtual void Unk19() __asm__("fn_7F0A88D0");
    virtual void Unk20() __asm__("fn_7F0A8930");
    virtual void Unk21() __asm__("fn_7F0A89DC");
    virtual void Unk22() __asm__("fn_7F0A8A28");
    virtual void Unk23() __asm__("fn_7F0A897C");
    virtual void Unk24() __asm__("fn_7F0A8A74");
    virtual TINT Unk25() __asm__("fn_7F0A8F08");

    static TClass ms_oClass;
};

class AFrontEndNewGameLoad : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    AFrontEndNewGameLoad(APreNewGameMenuState *a_pOwner, void *a_pData);
    virtual ~AFrontEndNewGameLoad() {};

    virtual TBOOL Unk4();
    virtual void OnRemoval();

    TUINT8 m_aUnk[0x2d0];
    APreNewGameMenuState *m_pOwner;
};

TDEFINE_CLASS_NORUNTIME(AFrontEndNewGameLoad, SaveLoadSKU, 0x10000, 1);

AFrontEndNewGameLoad::AFrontEndNewGameLoad(APreNewGameMenuState *a_pOwner, void *a_pData)
    : SaveLoadSKU(a_pData, TTRUE)
{
    m_pOwner = a_pOwner;
}

void AFrontEndNewGameLoad::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    fn_7F058090(m_pOwner, Unk25());
}

TBOOL AFrontEndNewGameLoad::Unk4()
{
    return lbl_801354F0->m_iUnk35C != 0;
}
