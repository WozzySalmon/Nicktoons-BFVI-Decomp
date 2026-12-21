// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATurfMonster: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropPlatform {
public:
    static TClass ms_oClass;
};

class ATurfMonster {
    TDECLARE_CLASS();

public:
    ATurfMonster() __asm__("fn_7F0DDDB8");
    void Unk7F0DDE40();

    TUINT8 m_aUnk[0x24c];
};

TClass *ATurfMonster::GetClass() const { return &ms_oClass; }
TObject *ATurfMonster::CreateTObject() { return (TObject *)new ATurfMonster(); }
TObject *ATurfMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATurfMonster(); }
void ATurfMonster::InitialiseClass() {}
void ATurfMonster::DeinitialiseClass() {}
TClass ATurfMonster::ms_oClass("ATurfMonster", &APropPlatform::ms_oClass, ATurfMonster::CreateTObject, ATurfMonster::CreateTObjectInPlace,
                       ATurfMonster::InitialiseClass, ATurfMonster::DeinitialiseClass, 0x10000,
                       sizeof(ATurfMonster), 16);

class TUnk7F0DD94COwner;

class TUnk7F0DD94CData {
public:
    TUINT8 m_aUnk00[0x24];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TUINT8 m_aUnk30[0x10];
    TINT m_iUnk40;
    TINT m_iUnk44;
    TUINT8 m_aUnk48[4];
    TINT m_iUnk4C;
    TUINT8 m_aUnk50[0x18];
    TINT m_iUnk68;
    TINT m_iUnk6C;
    TINT m_iUnk70;
};

class TUnk7F0DD94CInner {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DD94CData *m_pUnk14;
};

class TUnk7F0DD94COwner {
public:
    TUINT8 m_aUnk00[0x78];
    TUnk7F0DD94CInner *m_pUnk78;
};

class TUnk7F0DD94C {
public:
    TUnk7F0DD94COwner *m_pOwner;
    TINT m_iUnk04;

    virtual TINT Unk7F0DDA30();
    virtual TINT Unk7F0DDA44();
    virtual TINT Unk7F0DDA58();
    virtual TINT Unk7F0DDA6C();
    virtual TINT Unk7F0DDA80();
    virtual TFLOAT Unk7F0DDBAC();
    virtual TFLOAT Unk7F0DDBC0();
    virtual TFLOAT Unk7F0DDBD4();
    virtual TINT Unk7F0DDBE8();
};

TINT TUnk7F0DD94C::Unk7F0DDA30() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk68; }
TINT TUnk7F0DD94C::Unk7F0DDA44() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk6C; }
TINT TUnk7F0DD94C::Unk7F0DDA58() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk70; }
TINT TUnk7F0DD94C::Unk7F0DDA6C() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk40; }
TINT TUnk7F0DD94C::Unk7F0DDA80() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk44; }
TFLOAT TUnk7F0DD94C::Unk7F0DDBAC() { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT TUnk7F0DD94C::Unk7F0DDBC0() { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0DD94C::Unk7F0DDBD4() { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk2C; }
TINT TUnk7F0DD94C::Unk7F0DDBE8() { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk4C; }

void ATurfMonster::Unk7F0DDE40() {}
