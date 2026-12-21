// Registers class AGameState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/T2DList.h"

extern void *lbl_801351C8 __asm__("lbl_801351C8");
extern void fn_7F046234(void *a_pUnk) __asm__("fn_7F046234");

class AGameState : public TObject, public T2DList<AGameState>::Node {
    TDECLARE_CLASS();

public:
    AGameState() __asm__("fn_7F045304");

    virtual void Unk7F045AF8();
    virtual TBOOL Unk7F045AFC();
    virtual TBOOL Unk7F045B04();
    virtual TINT Unk7F045B0C();
    virtual TINT Unk7F045B14();

    void Unk7F0457FC();

    T2DList<AGameState> m_ChildStates; // 0xC
    TUINT8 m_aUnk[0x18];               // 0x14
};

TClass *AGameState::GetClass() const { return &ms_oClass; }
TObject *AGameState::CreateTObject() { return (TObject *)new AGameState(); }
TObject *AGameState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGameState(); }
void AGameState::InitialiseClass() {}
void AGameState::DeinitialiseClass() {}
TClass AGameState::ms_oClass("AGameState", &TObject::ms_oClass, AGameState::CreateTObject, AGameState::CreateTObjectInPlace,
                       AGameState::InitialiseClass, AGameState::DeinitialiseClass, 0x10000,
                       sizeof(AGameState), 4);

template TBOOL T2DList<AGameState>::IsEmpty() const;
template AGameState *T2DList<AGameState>::PopFront();
template T2DList<AGameState>::Iterator T2DList<AGameState>::Begin() const;
template T2DList<AGameState>::Iterator T2DList<AGameState>::End() const;

void AGameState::Unk7F045AF8() {}
TBOOL AGameState::Unk7F045AFC() { return TFALSE; }
TBOOL AGameState::Unk7F045B04() { return TTRUE; }
TINT AGameState::Unk7F045B0C() { return 0; }
TINT AGameState::Unk7F045B14() { return 0; }

void AGameState::Unk7F0457FC() { fn_7F046234(lbl_801351C8); }
