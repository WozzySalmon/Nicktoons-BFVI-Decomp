// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFrontEndLoadGameLoad: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APreLoadGameMenuState;

class SaveLoadSKU : public TObject {
public:
    SaveLoadSKU(void *a_pSaveData, TBOOL a_bBackground) __asm__("fn_7F0A83C4");
    virtual ~SaveLoadSKU();

    virtual void Unk3() __asm__("Unk7F045AF8__10AGameState");
    virtual void Unk4() __asm__("Unk7F045AFC__10AGameState");
    virtual void Unk5() __asm__("fn_7F0A8AC0");
    virtual void Unk6() __asm__("fn_7F0A8688");
    virtual void OnRemoval() __asm__("fn_7F0A86A8");
    virtual void Unk8() __asm__("fn_7F045748");
    virtual void Unk9() __asm__("fn_7F04568C");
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
    virtual TINT Unk35() __asm__("fn_7F0A8F08");

    static TClass ms_oClass;
};

class APreLoadGameMenuState {
public:
    void Unk7F059228(TBOOL a_bResult) __asm__("fn_7F059228");
};

class AFrontEndLoadGameLoad : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    virtual ~AFrontEndLoadGameLoad() {};

    AFrontEndLoadGameLoad(APreLoadGameMenuState *a_pMenuState, void *a_pSaveData);
    virtual void OnRemoval();

    TUINT8 m_aUnk[0x2d0];
    APreLoadGameMenuState *m_pMenuState;
};

TDEFINE_CLASS_NORUNTIME(AFrontEndLoadGameLoad, SaveLoadSKU, 0x10000, 1);

AFrontEndLoadGameLoad::AFrontEndLoadGameLoad(APreLoadGameMenuState *a_pMenuState, void *a_pSaveData)
    : SaveLoadSKU(a_pSaveData, TTRUE)
{
    m_pMenuState = a_pMenuState;
}

void AFrontEndLoadGameLoad::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    m_pMenuState->Unk7F059228(Unk35() == 1);
}
