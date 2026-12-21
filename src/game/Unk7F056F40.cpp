// Class AFrontEndNewGameSave: the save state a new game opens.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class TUnk7F240314;

class TUnk7F02EB14 {
public:
    TUINT8 m_aUnk[0x74];
    TINT m_iUnk74;
};

class AAutosaveState {
public:
    TUINT8 m_aUnk[0x35c];
    TINT m_iUnk35C;
};

extern TUnk7F02EB14 *lbl_80135138 __asm__("lbl_80135138");
extern AAutosaveState *lbl_801354F0 __asm__("lbl_801354F0");

class SaveLoadSKU : public TObject {
public:
    SaveLoadSKU(TUnk7F240314 *a_pMemory, TBOOL a_bBackground) __asm__("fn_7F0A83C4");
    virtual ~SaveLoadSKU();

    virtual void Unk3() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk4();
    virtual void OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0A8AC0");
    virtual void OnInsertion() __asm__("fn_7F0A8688");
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

    TUINT8 m_aUnk[0x2d0];
};

class AFrontEndNewGameSave : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    AFrontEndNewGameSave(TINT *a_pAnswer, TUnk7F240314 *a_pMemory);
    virtual ~AFrontEndNewGameSave() {};
    virtual TBOOL Unk4();
    virtual void OnRemoval();

    TINT *m_pAnswer;              // 0x2d4
    TUnk7F240314 *m_pMemory;      // 0x2d8
};

TDEFINE_CLASS_NORUNTIME(AFrontEndNewGameSave, SaveLoadSKU, 0x10000, 1);

AFrontEndNewGameSave::AFrontEndNewGameSave(TINT *a_pAnswer, TUnk7F240314 *a_pMemory)
    : SaveLoadSKU(a_pMemory, 1)
{
    m_pAnswer = a_pAnswer;
    m_pMemory = a_pMemory;
}

void AFrontEndNewGameSave::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    lbl_80135138->m_iUnk74 = 1;

    switch (Unk35()) {
    case 1:
    case -1:
        *m_pAnswer = 1;
        break;
    case -7:
        *m_pAnswer = 2;
        break;
    default:
        *m_pAnswer = 0;
        break;
    }
}

TBOOL AFrontEndNewGameSave::Unk4()
{
    return lbl_801354F0->m_iUnk35C != 0;
}
