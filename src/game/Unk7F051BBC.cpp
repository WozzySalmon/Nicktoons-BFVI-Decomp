// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASaveLoadStartAppState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TUnk7F240314;

class SaveLoadSKU : public TObject {
public:
    SaveLoadSKU(TUnk7F240314 *a_pSaveData, TBOOL a_bBackground) __asm__("fn_7F0A83C4");
    virtual ~SaveLoadSKU();

    virtual void fn_7F045AF8() __asm__("Unk7F045AF8__10AGameState");
    virtual void fn_7F045AFC() __asm__("Unk7F045AFC__10AGameState");
    virtual void fn_7F0A8AC0() __asm__("fn_7F0A8AC0");
    virtual void fn_7F0A8688() __asm__("fn_7F0A8688");
    virtual void OnRemoval() __asm__("fn_7F0A86A8");
    virtual void fn_7F045748() __asm__("fn_7F045748");
    virtual void fn_7F04568C() __asm__("fn_7F04568C");
    virtual void fn_7F0A8D14() __asm__("fn_7F0A8D14");
    virtual void fn_7F0A8D6C() __asm__("fn_7F0A8D6C");
    virtual void fn_7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual void fn_7F045B0C() __asm__("Unk7F045B0C__10AGameState");
    virtual void fn_7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual void fn_7F0A874C() __asm__("fn_7F0A874C");
    virtual void fn_7F0A87B0() __asm__("fn_7F0A87B0");
    virtual void fn_7F0A8810() __asm__("fn_7F0A8810");
    virtual void fn_7F0A8870() __asm__("fn_7F0A8870");
    virtual void fn_7F0A88D0() __asm__("fn_7F0A88D0");
    virtual void fn_7F0A8930() __asm__("fn_7F0A8930");
    virtual void fn_7F0A89DC() __asm__("fn_7F0A89DC");
    virtual void fn_7F0A8A28() __asm__("fn_7F0A8A28");
    virtual void fn_7F0A897C() __asm__("fn_7F0A897C");
    virtual void fn_7F0A8A74() __asm__("fn_7F0A8A74");
    virtual void fn_7F0A8F08() __asm__("fn_7F0A8F08");

    static TClass ms_oClass;
};

class ASaveLoadStartAppState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ASaveLoadStartAppState(TUnk7F240314 *a_pSaveData, TBOOL a_bBackground);
    virtual ~ASaveLoadStartAppState() {};
    virtual void OnRemoval();

    TUINT8 m_aUnk[0x2d0];
};

TDEFINE_CLASS_NORUNTIME(ASaveLoadStartAppState, SaveLoadSKU, 0x10000, 1);

ASaveLoadStartAppState::ASaveLoadStartAppState(TUnk7F240314 *a_pSaveData, TBOOL a_bBackground)
    : SaveLoadSKU(a_pSaveData, a_bBackground)
{
}

void ASaveLoadStartAppState::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
}
