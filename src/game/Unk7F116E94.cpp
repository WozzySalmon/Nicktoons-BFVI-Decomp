// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASam: the TClass object, GetClass, the functions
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

struct TUnk7F116E94Data {
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TUINT8 m_aUnk08[0x04];
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
};

struct TUnk7F116E94Holder {
    TUINT8 m_aUnk00[0x14];
    TUnk7F116E94Data *m_pUnk14;
};

extern const TINT lbl_800648C4[] __asm__("lbl_800648C4");
extern const TINT lbl_800649A8[] __asm__("lbl_800649A8");

class ASam : public APlayerEntity {
    TDECLARE_CLASS();

public:
    virtual ~ASam();

    ASam() __asm__("fn_7F116F04");

    virtual TINT Unk7F117198();
    virtual TFLOAT Unk7F1171A8();
    virtual TFLOAT Unk7F1171B8();
    virtual TFLOAT Unk7F1171C8();
    virtual TFLOAT Unk7F1171D8();
    virtual const TINT *Unk7F117218();
    virtual const TINT *Unk7F117224();
    virtual TINT Unk7F11807C();
    virtual TINT Unk7F11815C();
    virtual TINT Unk7F118164();

    TUINT8 m_aUnk04[0x74];
    TUnk7F116E94Holder *m_pUnk78;
    TUINT8 m_aUnk7C[0x484];
};

TClass *ASam::GetClass() const { return &ms_oClass; }
TObject *ASam::CreateTObject() { return (TObject *)new ASam(); }
TObject *ASam::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASam(); }
void ASam::InitialiseClass() {}
void ASam::DeinitialiseClass() {}
TClass ASam::ms_oClass("ASam", &APlayerEntity::ms_oClass, ASam::CreateTObject, ASam::CreateTObjectInPlace,
                       ASam::InitialiseClass, ASam::DeinitialiseClass, 0x10000,
                       sizeof(ASam), 16);

ASam::~ASam() {}

TINT ASam::Unk7F117198() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TFLOAT ASam::Unk7F1171A8() { return m_pUnk78->m_pUnk14->m_fUnk0C; }
TFLOAT ASam::Unk7F1171B8() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TFLOAT ASam::Unk7F1171C8() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ASam::Unk7F1171D8() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
const TINT *ASam::Unk7F117218() { return lbl_800648C4; }
const TINT *ASam::Unk7F117224() { return lbl_800649A8; }
TINT ASam::Unk7F11807C() { return 2; }
TINT ASam::Unk7F11815C() { return 4; }
TINT ASam::Unk7F118164() { return 1; }
