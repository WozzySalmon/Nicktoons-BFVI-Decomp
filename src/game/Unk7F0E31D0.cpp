// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACrustyArmoured: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy {
public:
    static TClass ms_oClass;
};

class TUnk7F0E5474 {
public:
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x08];
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0x20];
    TFLOAT m_fUnk48;
};

class TUnk7F0E5470 {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E5474 *m_pUnk14;
};

class ACrustyArmoured {
    TDECLARE_CLASS();

public:
    ACrustyArmoured() __asm__("fn_7F0E3714");

    TUINT8 m_aUnk00[0x78];
    TUnk7F0E5470 *m_pUnk78;
    TUINT8 m_aUnk7C[0x1d0];

    TINT Unk7F0E5470();
    TINT Unk7F0E5480();
    TFLOAT Unk7F0E5490();
    TFLOAT Unk7F0E54A0();
    TFLOAT Unk7F0E54B0();
    TINT Unk7F0E54C0();
    TFLOAT Unk7F0E54D0();
    TFLOAT Unk7F0E54E0();
    TINT Unk7F0E57B4();
    TFLOAT Unk7F0E57BC();
};

extern TFLOAT lbl_8005DB70[];

TClass *ACrustyArmoured::GetClass() const { return &ms_oClass; }
TObject *ACrustyArmoured::CreateTObject() { return (TObject *)new ACrustyArmoured(); }
TObject *ACrustyArmoured::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACrustyArmoured(); }
void ACrustyArmoured::InitialiseClass() {}
void ACrustyArmoured::DeinitialiseClass() {}
TClass ACrustyArmoured::ms_oClass("ACrustyArmoured", &AEnemy::ms_oClass, ACrustyArmoured::CreateTObject, ACrustyArmoured::CreateTObjectInPlace,
                       ACrustyArmoured::InitialiseClass, ACrustyArmoured::DeinitialiseClass, 0x10000,
                       sizeof(ACrustyArmoured), 16);

TINT ACrustyArmoured::Unk7F0E5470() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ACrustyArmoured::Unk7F0E5480() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ACrustyArmoured::Unk7F0E5490() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ACrustyArmoured::Unk7F0E54A0() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ACrustyArmoured::Unk7F0E54B0() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TINT ACrustyArmoured::Unk7F0E54C0() { return m_pUnk78->m_pUnk14->m_iUnk24; }
TFLOAT ACrustyArmoured::Unk7F0E54D0() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT ACrustyArmoured::Unk7F0E54E0() { return m_pUnk78->m_pUnk14->m_fUnk20; }
TINT ACrustyArmoured::Unk7F0E57B4() { return 11; }
TFLOAT ACrustyArmoured::Unk7F0E57BC() { return lbl_8005DB70[0]; }
