// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAct2MenuState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();
    virtual void Unk3() __asm__("fn_7F045094");
    virtual void Unk4() __asm__("fn_7F04516C");
    virtual void Unk5() __asm__("fn_7F044B78");
    virtual void OnInsertion() __asm__("fn_7F044C28");
    virtual void OnRemoval() __asm__("fn_7F044C90");
    virtual void Unk8() __asm__("fn_7F045748");
    virtual void Unk9() __asm__("fn_7F04568C");
    virtual void Unk10() __asm__("fn_7F044D04");
    virtual void Unk11() __asm__("fn_7F044D98");
    virtual TUINT32 Unk12() __asm__("Unk7F045B04__10AGameState");
    virtual void Unk13() __asm__("fn_7F045064");
    virtual TUINT32 Unk14() __asm__("Unk7F045B14__10AGameState");
    virtual TUINT32 Unk15() __asm__("fn_7F045174");
    static TClass ms_oClass;
};

class AAct2MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AAct2MenuState();
    virtual void OnInsertion() __asm__("fn_7F054884");
    virtual void OnRemoval() __asm__("fn_7F05497C");

    AAct2MenuState();

    TUINT8 m_aUnk[0x15c8];
};

TClass *AAct2MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct2MenuState::CreateTObject() { return (TObject *)new AAct2MenuState(); }
TObject *AAct2MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct2MenuState(); }
void AAct2MenuState::InitialiseClass() {}
void AAct2MenuState::DeinitialiseClass() {}
TClass AAct2MenuState::ms_oClass("AAct2MenuState", &ABaseMenuState::ms_oClass, AAct2MenuState::CreateTObject, AAct2MenuState::CreateTObjectInPlace,
                       AAct2MenuState::InitialiseClass, AAct2MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct2MenuState), 4);

AAct2MenuState::AAct2MenuState() {}

AAct2MenuState::~AAct2MenuState() {}
