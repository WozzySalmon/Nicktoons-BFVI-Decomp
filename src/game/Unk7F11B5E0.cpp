// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCatapult: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProp {
public:
    static TClass ms_oClass;
};

struct APropCatapultFloatData {
    TUINT8 m_aUnk00[0x4];
    TFLOAT m_fUnk04;
    TUINT8 m_aUnk08[0x4];
    TFLOAT m_fUnk0C;
    TUINT8 m_aUnk10[0x4];
    TFLOAT m_fUnk14;
    TUINT8 m_aUnk18[0x18];
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TFLOAT m_fUnk38;
    TUINT8 m_aUnk3C[0x8];
    TFLOAT m_fUnk44;
    TFLOAT m_fUnk48;
    TFLOAT m_fUnk4C;
};

struct APropCatapultHolder {
    TUINT8 m_aUnk00[0x14];
    APropCatapultFloatData *m_pUnk14;
};

class APropCatapult {
    TDECLARE_CLASS();

public:
    APropCatapult() __asm__("fn_7F11C8F8");

    TUINT8 m_aUnk00[0x78];
    APropCatapultHolder *m_pUnk78;
    TUINT8 m_aUnk7C[0x36c - 0x7c];

    TBOOL Unk7F11E844();
    TFLOAT Unk7F11E84C();
    TFLOAT Unk7F11E85C();
    TFLOAT Unk7F11E86C();
    TFLOAT Unk7F11E87C();
    TFLOAT Unk7F11E88C();
    TFLOAT Unk7F11E89C();
    TFLOAT Unk7F11E8AC();
    const TCHAR *Unk7F11E8DC();
};

class AShakerComponentData {
public:
    TUINT8 m_aUnk00[0xc];
    TINT m_iUnk0C;
    TUINT8 m_aUnk10[0x2c];
    TINT m_iUnk3C;

    void Unk7F11C1F4();
};

TClass *APropCatapult::GetClass() const { return &ms_oClass; }
TObject *APropCatapult::CreateTObject() { return (TObject *)new APropCatapult(); }
TObject *APropCatapult::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCatapult(); }
void APropCatapult::InitialiseClass() {}
void APropCatapult::DeinitialiseClass() {}
TClass APropCatapult::ms_oClass("APropCatapult", &AProp::ms_oClass, APropCatapult::CreateTObject, APropCatapult::CreateTObjectInPlace,
                       APropCatapult::InitialiseClass, APropCatapult::DeinitialiseClass, 0x10000,
                       sizeof(APropCatapult), 16);

void AShakerComponentData::Unk7F11C1F4()
{
    m_iUnk0C = -1;
    m_iUnk3C = -1;
}

TBOOL APropCatapult::Unk7F11E844() { return TTRUE; }
TFLOAT APropCatapult::Unk7F11E84C() { return m_pUnk78->m_pUnk14->m_fUnk04; }
TFLOAT APropCatapult::Unk7F11E85C() { return m_pUnk78->m_pUnk14->m_fUnk0C; }
TFLOAT APropCatapult::Unk7F11E86C() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT APropCatapult::Unk7F11E87C() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT APropCatapult::Unk7F11E88C() { return m_pUnk78->m_pUnk14->m_fUnk44; }
TFLOAT APropCatapult::Unk7F11E89C() { return m_pUnk78->m_pUnk14->m_fUnk4C; }
TFLOAT APropCatapult::Unk7F11E8AC() { return m_pUnk78->m_pUnk14->m_fUnk30; }
const TCHAR *APropCatapult::Unk7F11E8DC() { return "ALL_coconuke.trb"; }
