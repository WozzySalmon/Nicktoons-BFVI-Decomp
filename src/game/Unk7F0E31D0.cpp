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
    TUINT8 m_aUnk4C[0x58];
    TFLOAT m_fUnkA4;
    TFLOAT m_fUnkA8;
    TUINT8 m_aUnkAC[0x2C];
    TFLOAT m_fUnkD8;
    TFLOAT m_fUnkDC;
    TFLOAT m_fUnkE0;
    TFLOAT m_fUnkE4;
    TFLOAT m_fUnkE8;
    TFLOAT m_fUnkEC;
    TUINT8 m_aUnkF0[0x28];
    TINT m_iUnk118;
    TINT m_iUnk11C;
    TFLOAT m_fUnk120;
};

class TUnk7F0E5470 {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E5474 *m_pUnk14;
};

class TUnk7F0E31D0Data {
public:
    TUINT8 m_aUnk00[0x24];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TUINT8 m_aUnk30[0x10];
    TINT m_iUnk40;
    TINT m_iUnk44;
    TUINT8 m_aUnk48[0x4];
    TINT m_iUnk4C;
    TUINT8 m_aUnk50[0x18];
    TINT m_iUnk68;
    TINT m_iUnk6C;
    TINT m_iUnk70;
};

class TUnk7F0E31D0Type {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E31D0Data *m_pData;
};

class TUnk7F0E31D0Entity {
public:
    TUINT8 m_aUnk00[0x78];
    TUnk7F0E31D0Type *m_pType;
};

class TUnk7F0E31D0 {
public:
    TUnk7F0E31D0Entity *m_pOwner;
    TUINT8 m_aUnk04[0xec];

    TINT Unk7F0E323C();
    TINT Unk7F0E3250();
    TINT Unk7F0E3264();
    TINT Unk7F0E3278();
    TINT Unk7F0E328C();
    TFLOAT Unk7F0E34DC();
    TFLOAT Unk7F0E34F0();
    TFLOAT Unk7F0E3504();
    TINT Unk7F0E3518();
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
    TFLOAT Unk7F0E54F0();
    TFLOAT Unk7F0E5500();
    TFLOAT Unk7F0E5510();
    TFLOAT Unk7F0E5520();
    TFLOAT Unk7F0E5530();
    TFLOAT Unk7F0E5540();
    TINT Unk7F0E5550();
    TINT Unk7F0E5560();
    TFLOAT Unk7F0E5570();
    TFLOAT Unk7F0E55E8();
    TFLOAT Unk7F0E55F8();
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
TFLOAT ACrustyArmoured::Unk7F0E54F0() { return m_pUnk78->m_pUnk14->m_fUnkD8; }
TFLOAT ACrustyArmoured::Unk7F0E5500() { return m_pUnk78->m_pUnk14->m_fUnkDC; }
TFLOAT ACrustyArmoured::Unk7F0E5510() { return m_pUnk78->m_pUnk14->m_fUnkE0; }
TFLOAT ACrustyArmoured::Unk7F0E5520() { return m_pUnk78->m_pUnk14->m_fUnkEC; }
TFLOAT ACrustyArmoured::Unk7F0E5530() { return m_pUnk78->m_pUnk14->m_fUnkE4; }
TFLOAT ACrustyArmoured::Unk7F0E5540() { return m_pUnk78->m_pUnk14->m_fUnkE8; }
TINT ACrustyArmoured::Unk7F0E5550() { return m_pUnk78->m_pUnk14->m_iUnk118; }
TINT ACrustyArmoured::Unk7F0E5560() { return m_pUnk78->m_pUnk14->m_iUnk11C; }
TFLOAT ACrustyArmoured::Unk7F0E5570() { return m_pUnk78->m_pUnk14->m_fUnk120; }
TFLOAT ACrustyArmoured::Unk7F0E55E8() { return m_pUnk78->m_pUnk14->m_fUnkA4; }
TFLOAT ACrustyArmoured::Unk7F0E55F8() { return m_pUnk78->m_pUnk14->m_fUnkA8; }
TINT ACrustyArmoured::Unk7F0E57B4() { return 11; }
TFLOAT ACrustyArmoured::Unk7F0E57BC() { return lbl_8005DB70[0]; }

TINT TUnk7F0E31D0::Unk7F0E323C() { return m_pOwner->m_pType->m_pData->m_iUnk68; }
TINT TUnk7F0E31D0::Unk7F0E3250() { return m_pOwner->m_pType->m_pData->m_iUnk6C; }
TINT TUnk7F0E31D0::Unk7F0E3264() { return m_pOwner->m_pType->m_pData->m_iUnk70; }
TINT TUnk7F0E31D0::Unk7F0E3278() { return m_pOwner->m_pType->m_pData->m_iUnk40; }
TINT TUnk7F0E31D0::Unk7F0E328C() { return m_pOwner->m_pType->m_pData->m_iUnk44; }
TFLOAT TUnk7F0E31D0::Unk7F0E34DC() { return m_pOwner->m_pType->m_pData->m_fUnk24; }
TFLOAT TUnk7F0E31D0::Unk7F0E34F0() { return m_pOwner->m_pType->m_pData->m_fUnk28; }
TFLOAT TUnk7F0E31D0::Unk7F0E3504() { return m_pOwner->m_pType->m_pData->m_fUnk2C; }
TINT TUnk7F0E31D0::Unk7F0E3518() { return m_pOwner->m_pType->m_pData->m_iUnk4C; }
