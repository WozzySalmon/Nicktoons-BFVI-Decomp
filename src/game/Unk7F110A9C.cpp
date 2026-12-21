// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADanny: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity : public TObject {
public:
    virtual ~APlayerEntity();
    static TClass ms_oClass;
};

struct TUnk7F111884Inner {
    TUINT8 m_aUnk00[0x70];
    TFLOAT m_fUnk70;
    TUINT8 m_aUnk74[0x8];
    TINT m_iUnk7C;
};

struct TUnk7F111884Outer {
    TUINT8 m_aUnk00[0x14];
    TUnk7F111884Inner *m_pUnk14;
};

extern const TINT lbl_80062770[] __asm__("lbl_80062770");
extern const TINT lbl_80062854[] __asm__("lbl_80062854");

class ADanny : public APlayerEntity {
    TDECLARE_CLASS();

public:
    virtual ~ADanny();

    ADanny() __asm__("fn_7F110F1C");

    TFLOAT Unk7F111884();
    TBOOL Unk7F1118B4(TINT a_iUnk);
    TBOOL Unk7F1118C4(TINT a_iUnk);
    const TINT *Unk7F11190C();
    const TINT *Unk7F111918();
    TINT Unk7F111924();
    TINT Unk7F111A34();
    TINT Unk7F111A3C();
    TINT Unk7F111B74();
    TINT Unk7F111B7C();

    TUINT8 m_aUnk04[0x74];
    TUnk7F111884Outer *m_pUnk78;
    TUINT8 m_aUnk7C[0x4f0 - 0x7c];
};

TClass *ADanny::GetClass() const { return &ms_oClass; }
TObject *ADanny::CreateTObject() { return (TObject *)new ADanny(); }
TObject *ADanny::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADanny(); }
void ADanny::InitialiseClass() {}
void ADanny::DeinitialiseClass() {}
TClass ADanny::ms_oClass("ADanny", &APlayerEntity::ms_oClass, ADanny::CreateTObject, ADanny::CreateTObjectInPlace,
                       ADanny::InitialiseClass, ADanny::DeinitialiseClass, 0x0,
                       sizeof(ADanny), 16);

ADanny::~ADanny() {}

TFLOAT ADanny::Unk7F111884() { return m_pUnk78->m_pUnk14->m_fUnk70; }
TBOOL ADanny::Unk7F1118B4(TINT a_iUnk) { return a_iUnk == 0x1f; }
TBOOL ADanny::Unk7F1118C4(TINT a_iUnk) { return a_iUnk == 0x1f; }
const TINT *ADanny::Unk7F11190C() { return lbl_80062770; }
const TINT *ADanny::Unk7F111918() { return lbl_80062854; }
TINT ADanny::Unk7F111924() { return m_pUnk78->m_pUnk14->m_iUnk7C; }
TINT ADanny::Unk7F111A34() { return 0; }
TINT ADanny::Unk7F111A3C() { return 2; }
TINT ADanny::Unk7F111B74() { return 1; }
TINT ADanny::Unk7F111B7C() { return 1; }
