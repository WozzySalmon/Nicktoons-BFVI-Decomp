// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATerrainSection: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

extern TUINT8 lbl_8007C404[];

extern TINT lbl_801352FC;

class TUnk7F086D28 {
public:
    TBOOL Unk7F086CEC();
};

class TUnk7F086EB4 {
public:
    void Unk7F087058(void *a_pPtr);
    void *m_pUnk00;
};

class TUnk7F089F70 {
public:
    void Unk7F089F70(TINT a_iValue);
    TINT Unk7F089FD4();
    TUINT8 m_aUnk[0x428];
    TINT m_iUnk428;
};

class TUnk7F08C21C {
public:
    void Unk7F08C310();
};

class TUnk7F08C450 {
public:
    void Unk7F08C44C();
};

class TUnk7F08DBB0 {
public:
    TINT Unk7F08DBB0();
    TINT Unk7F08DBB8();
};

class ATerrainSection {
    TDECLARE_CLASS();

public:
    void Unk7F08EA48(TINT a_iValue);

    TUINT8 m_aUnk[0x174];
    TINT m_iUnk174;
    TUINT8 m_aUnk178[4];
};

TDEFINE_CLASS_EXTERN(ATerrainSection, TObject, 0x0, 16);

void *Unk7F086C60() { return lbl_8007C404; }

void ATerrainSection::Unk7F08EA48(TINT a_iValue)
{
    m_iUnk174 = a_iValue;
}

TBOOL TUnk7F086D28::Unk7F086CEC() { return TFALSE; }

void TUnk7F086EB4::Unk7F087058(void *a_pPtr) { m_pUnk00 = a_pPtr; }

void TUnk7F089F70::Unk7F089F70(TINT a_iValue) { m_iUnk428 = a_iValue; }
TINT TUnk7F089F70::Unk7F089FD4() { return m_iUnk428; }

void TUnk7F08C21C::Unk7F08C310() {}

void TUnk7F08C450::Unk7F08C44C() {}

TINT TUnk7F08DBB0::Unk7F08DBB0() { return -1; }
TINT TUnk7F08DBB0::Unk7F08DBB8() { return lbl_801352FC; }
