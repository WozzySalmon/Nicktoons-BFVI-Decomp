// Class ASyncAutosaveState: the TClass object, GetClass, the functions
// the TClass is built from, the constructor and the two virtual overrides.
#include <new>
#include "toshi/TObject.h"

extern void *lbl_800AD584[] __asm__("lbl_800AD584");
extern void *lbl_801354F0 __asm__("lbl_801354F0");

void fn_7F0ADED8(void *a_pUnk, TINT a_iUnk) __asm__("fn_7F0ADED8");

class SaveLoadSKU : public TObject {
public:
    SaveLoadSKU(void *a_pSaveData, TBOOL a_bBackground) __asm__("fn_7F0A83C4");
    virtual ~SaveLoadSKU();

    virtual void Unk7F045AF8() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk7F0AE82C() __asm__("Unk7F045AFC__10AGameState");
    virtual void Unk7F0A8AC0() __asm__("fn_7F0A8AC0");
    virtual void Unk7F0A8688() __asm__("fn_7F0A8688");
    virtual void Unk7F0AE710() __asm__("fn_7F0A86A8");
    virtual void Unk7F045748() __asm__("fn_7F045748");
    virtual void Unk7F04568C() __asm__("fn_7F04568C");
    virtual void Unk7F0A8D14() __asm__("fn_7F0A8D14");
    virtual void Unk7F0A8D6C() __asm__("fn_7F0A8D6C");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TBOOL Unk7F045B0C() __asm__("Unk7F045B0C__10AGameState");
    virtual TBOOL Unk7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual void Unk7F0A874C() __asm__("fn_7F0A874C");
    virtual void Unk7F0A87B0() __asm__("fn_7F0A87B0");
    virtual void Unk7F0A8810() __asm__("fn_7F0A8810");
    virtual void Unk7F0A8870() __asm__("fn_7F0A8870");
    virtual void Unk7F0A88D0() __asm__("fn_7F0A88D0");
    virtual void Unk7F0A8930() __asm__("fn_7F0A8930");
    virtual void Unk7F0A89DC() __asm__("fn_7F0A89DC");
    virtual void Unk7F0A8A28() __asm__("fn_7F0A8A28");
    virtual void Unk7F0A897C() __asm__("fn_7F0A897C");
    virtual void Unk7F0A8A74() __asm__("fn_7F0A8A74");
    virtual TINT Unk7F0A8F08() __asm__("fn_7F0A8F08");

    static TClass ms_oClass;
};

class ASyncAutosaveState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ASyncAutosaveState();
    virtual ~ASyncAutosaveState() {};
    virtual TBOOL Unk7F0AE82C() { return TTRUE; }
    virtual void Unk7F0AE710();

    TUINT8 m_aUnk[0x2d0];
};

TDEFINE_CLASS_NORUNTIME(ASyncAutosaveState, SaveLoadSKU, 0x10000, 1);

ASyncAutosaveState::ASyncAutosaveState() : SaveLoadSKU(lbl_800AD584[0], TTRUE)
{
}

void ASyncAutosaveState::Unk7F0AE710()
{
    SaveLoadSKU::Unk7F0AE710();
    fn_7F0ADED8(lbl_801354F0, Unk7F0A8F08());
}
