// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACrustyArmoured: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"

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

class TUnk7F15ED1C {
public:
    TUnk7F0E31D0Entity *m_pOwner;
    TUINT32 m_uUnk04;
    virtual ~TUnk7F15ED1C();
};

class TUnk7F0CF19C : public TUnk7F15ED1C {
public:
    TUnk7F0CF19C();
    virtual ~TUnk7F0CF19C();
    TUINT8 m_aUnk0C[0x18];
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0xc8];
};

class TUnk7F0E31D0 : public TUnk7F0CF19C {
public:
    TUnk7F0E31D0(TUnk7F0E31D0Entity *a_pOwner);
    virtual ~TUnk7F0E31D0();
    virtual void UnkSlot01() __asm__("Unk7F0CF3C8__12TUnk7F0CF19Cf");
    virtual void UnkSlot02() __asm__("fn_7F0CF254");
    virtual void UnkSlot03() __asm__("fn_7F0D2AA0");
    virtual void UnkSlot04() __asm__("fn_7F0CFDD0");
    virtual void UnkSlot05() __asm__("fn_7F0D0220");
    virtual void UnkSlot06() __asm__("fn_7F0D02F0");
    virtual void UnkSlot07() __asm__("fn_7F0D04EC");
    virtual void UnkSlot08() __asm__("fn_7F0CF904");
    virtual void UnkSlot09() __asm__("fn_7F0D0038");
    virtual void UnkSlot10() __asm__("fn_7F0D2ACC");
    virtual void UnkSlot11() __asm__("fn_7F0D17C8");
    virtual void UnkSlot12() __asm__("fn_7F0E32A0");
    virtual void UnkSlot13() __asm__("fn_7F15FD00");
    virtual void UnkSlot14() __asm__("fn_7F15EF58");
    virtual void UnkSlot15() __asm__("Unk7F15FE18__12TUnk7F15DDE0");
    virtual void UnkSlot16() __asm__("fn_7F0CFCE4");
    virtual void UnkSlot17() __asm__("fn_7F0D00C8");
    virtual void UnkSlot18() __asm__("fn_7F15EFB8");
    virtual void UnkSlot19() __asm__("Unk7F0D2B0C__12TUnk7F0CF19C");
    virtual TFLOAT Unk7F0E34DC();
    virtual TFLOAT Unk7F0E34F0();
    virtual TFLOAT Unk7F0E3504();
    virtual void UnkSlot23() __asm__("fn_7F0D132C");
    virtual void UnkSlot24() __asm__("fn_7F0D0D40");
    virtual void UnkSlot25() __asm__("fn_7F0E332C");
    virtual void UnkSlot26() __asm__("fn_7F0E33D4");
    virtual void UnkSlot27() __asm__("fn_7F0E347C");
    virtual void UnkSlot28() __asm__("fn_7F15F760");
    virtual void UnkSlot29() __asm__("fn_7F0D2230");
    virtual void UnkSlot30() __asm__("fn_7F0D0E74");
    virtual TINT Unk7F0E3278();
    virtual void UnkSlot32() __asm__("fn_7F0D0F08");
    virtual void UnkSlot33() __asm__("fn_7F0D0734");
    virtual void UnkSlot34() __asm__("fn_7F0D0A70");
    virtual void UnkSlot35() __asm__("fn_7F0D0C30");
    virtual TINT Unk7F0E323C();
    virtual TINT Unk7F0E3250();
    virtual TINT Unk7F0E3264();
    virtual void UnkSlot39() __asm__("fn_7F0E352C");
    virtual TINT Unk7F0E328C();
    virtual void UnkSlot41() __asm__("fn_7F0D06F8");
    virtual TINT Unk7F0E3518();
};

class TUnkRootData {
public:
    TUnk7F0E31D0Entity *m_pOwner;
    TUINT32 m_uUnk04;
};

class TUnk7F0DDC88Base : public TUnkRootData {
public:
    TUnk7F0DDC88Base();
    virtual ~TUnk7F0DDC88Base();
};

class TUnk7F0E35B8 : public TUnk7F0DDC88Base {
public:
    TUnk7F0E35B8();
    virtual ~TUnk7F0E35B8();
    virtual void UnkSlot01() __asm__("fn_7F160544");
    virtual void UnkSlot02() __asm__("fn_7F1604B0");
    virtual void UnkSlot03() __asm__("fn_7F0D4328");
    virtual void UnkSlot04() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
    virtual void Unk7F0E3624();
    virtual void UnkSlot06() __asm__("fn_7F0D41F4");
    virtual void UnkSlot07() __asm__("fn_7F161390");
    virtual void UnkSlot08() __asm__("fn_7F0D2F14");
    virtual void UnkSlot09() __asm__("fn_7F0E3644");
    virtual void UnkSlot10() __asm__("fn_7F0D3E94");
    virtual void UnkSlot11() __asm__("fn_7F0D3F6C");
    virtual void UnkSlot12() __asm__("fn_7F0D41C4");
    virtual void UnkSlot13() __asm__("fn_7F0D41D4");
    virtual void UnkSlot14() __asm__("fn_7F0D41E4");
    virtual void UnkSlot15() __asm__("fn_7F0D4188");

    void fn_7F0D429C() __asm__("fn_7F0D429C");

    TUINT8 m_aUnk0C[0x40];
};

class AModelInstance {
public:
    void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F02685C");
};

class ACrustyArmouredBase {
public:
    virtual TClass *GetClass() const;
};

class ACrustyArmoured : public ACrustyArmouredBase {
    TDECLARE_CLASS();

public:
    ACrustyArmoured() __asm__("fn_7F0E3714");

    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    void Unk7F0E5384() __asm__("fn_7F0E5384");
    void Unk7F0E50F0() __asm__("fn_7F0E50F0");

    TUINT8 m_aUnk04[0xC];
    TMatrix44 m_oMatrix;
    TUINT8 m_aUnk50[0x28];
    TUnk7F0E5470 *m_pUnk78;
    TUINT8 m_aUnk7C[0xA8];
    TINT m_iUnk124;
    TUINT8 m_aUnk128[0xC8];
    TINT m_iUnk1F0;
    TUINT8 m_aUnk1F4[0x8];
    TINT m_iUnk1FC;
    TUINT8 *m_pUnk200;
    TUINT8 m_aUnk204[0x2C];
    AModelInstance *m_pUnk230;
    TUINT8 m_aUnk234[0xC];
    TFLOAT m_fUnk240;
    TUINT8 m_aUnk244[0x4];
    TINT m_iUnk248;
    TFLOAT m_fUnk24C;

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

    void Unk7F0E4FE8();
    void Unk7F0E5000();
    void Unk7F0E4650(TINT a_iDelta);
    void Unk7F0E3F20();
    void Unk7F0E53D0();
};

extern TFLOAT lbl_8005DB70[];
extern void *lbl_8013556C;
extern TINT lbl_80135570;

TClass *ACrustyArmoured::GetClass() const { return &ms_oClass; }
TObject *ACrustyArmoured::CreateTObject() { return (TObject *)new ACrustyArmoured(); }
TObject *ACrustyArmoured::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACrustyArmoured(); }
void ACrustyArmoured::InitialiseClass() {}
void ACrustyArmoured::DeinitialiseClass() {}
TClass ACrustyArmoured::ms_oClass("ACrustyArmoured", &AEnemy::ms_oClass, ACrustyArmoured::CreateTObject, ACrustyArmoured::CreateTObjectInPlace,
                       ACrustyArmoured::InitialiseClass, ACrustyArmoured::DeinitialiseClass, 0x10000,
                       sizeof(ACrustyArmoured), 16);

TUnk7F0E31D0::TUnk7F0E31D0(TUnk7F0E31D0Entity *) : TUnk7F0CF19C() {}
TUnk7F0E31D0::~TUnk7F0E31D0() {}
TUnk7F0E35B8::TUnk7F0E35B8() {}
TUnk7F0E35B8::~TUnk7F0E35B8() {}
void TUnk7F0E35B8::Unk7F0E3624() { fn_7F0D429C(); }

void ACrustyArmoured::Unk7F0E4FE8()
{
    m_iUnk248 = 0;
    m_fUnk24C = 0.0f;
}

void ACrustyArmoured::Unk7F0E5000()
{
    SetState(0x14);
}

void ACrustyArmoured::Unk7F0E4650(TINT a_iDelta)
{
    if (m_iUnk1FC != 0)
        m_iUnk1F0 -= a_iDelta;
    else
        m_iUnk124 -= a_iDelta;
}

void ACrustyArmoured::Unk7F0E3F20()
{
    Unk7F0CC1B8();
    m_pUnk230->SetMatrix(m_oMatrix);
}

void ACrustyArmoured::Unk7F0E53D0()
{
    Unk7F0E5384();
    Unk7F0E50F0();
}

void Unk7F0E56A0()
{
    if (lbl_8013556C != TNULL) {
        TFree(lbl_8013556C);
        lbl_8013556C = TNULL;
    }
    lbl_80135570 = 0;
}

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
