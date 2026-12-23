// Unit 0x7F0E16A8-0x7F0E1DAC: the AInsectGuard enemy.
#include <new>
#include "game/AInsectGuard.h"

class TUnk7F0E1DAC : public TUnkRootData {
public:
    TUnk7F0E1DAC(AInsectGuard *a_pOwner) __asm__("__21AInsectGuardBehaviourP11ABaseEntity");

    TUINT8 m_aUnk08[0xF0 - 0x8];
};

class TUnk7F0E20F8 : public TUnkRootData {
public:
    TUnk7F0E20F8(AInsectGuard *a_pOwner) __asm__("__20AInsectGuardScheduleP11ABaseEntity");

    TUINT8 m_aUnk08[0x4C - 0x8];
};

TClass *AInsectGuard::GetClass() const { return &ms_oClass; }

TObject *AInsectGuard::CreateTObject() { return (TObject *)new AInsectGuard(); }

TObject *AInsectGuard::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInsectGuard(); }

void AInsectGuard::InitialiseClass() {}

void AInsectGuard::DeinitialiseClass() {}

TClass AInsectGuard::ms_oClass("AInsectGuard", &AEnemy::ms_oClass, AInsectGuard::CreateTObject, AInsectGuard::CreateTObjectInPlace,
                       AInsectGuard::InitialiseClass, AInsectGuard::DeinitialiseClass, 0x10000,
                       sizeof(AInsectGuard), 16);

AInsectGuard::AInsectGuard()
{
}

AInsectGuard::~AInsectGuard() {}

void AInsectGuard::Unk7F0DD4E8()
{
    m_pUnk15C = new TUnk7F0E1DAC(this);
}

void AInsectGuard::Unk7F0DD530()
{
    m_pUnk160 = new TUnk7F0E20F8(this);
}

void AInsectGuard::Unk7F0DD0F4(TINT a_iState)
{
    switch (a_iState) {
    case 20:
        UnkSlot57(6, 0x21, 0.0f, GuardData(this)->m_fUnk9C, GuardData(this)->m_fUnk90, GuardData(this)->m_iUnk7C,
                  GuardData(this)->m_iUnk80, m_fUnk54 * 2.0f, 0.0f);
    case 19:
        Unk7F0CCC04(TTRUE);
        break;
    case 15:
    case 16:
    default:
        AEnemy::Unk7F0DD0F4(a_iState);
        break;
    }
}

void AInsectGuard::Unk7F0DD190(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x0F:
    case 0x10:
        Unk7F0CCC04(TFALSE);
        break;
    case 0x13:
    case 0x14:
        Unk7F0CCC04(TFALSE);
        return;
    default:
        break;
    }
    AEnemy::Unk7F0DD190(a_iUnk);
}

void AInsectGuard::Unk7F0DD050(TINT a_iUnk)
{
    if (a_iUnk == 0x2d)
        Unk7F0DD208();
    AEnemy::Unk7F0DD050(a_iUnk);
}

void AInsectGuard::Unk7F0DD0A8()
{
    if (m_iUnk150 != 0x2d) {
        AEnemy::Unk7F0DD0A8();
    } else {
        Unk7F0DD2C4();
    }
}

void AInsectGuard::Unk7F0DD74C() { Unk7F0C2090(0x13); }

TBOOL AInsectGuard::Unk7F0DD770()
{
    if (m_iUnk0C == 0x13) {
        if (Unk7F0C21CC() != TFALSE)
            Unk7F0C2090(m_iUnk0C + 1);
        return TFALSE;
    }
    return Unk7F0C21CC();
}

void AInsectGuard::UnkSlot69() { Unk7F0C2090(1); }

TBOOL AInsectGuard::UnkSlot70() { return Unk7F0C471C(); }

void AInsectGuard::Unk7F0DD208() { Unk7F0C2090(0x15); }

TBOOL AInsectGuard::Unk7F0DD2C4() { return Unk7F0C471C(); }

void AInsectGuard::UnkSlot79()
{
    AEnemy::UnkSlot79();
    if (m_uUnk134 + 1 > 1)
        Unk7F0C2090(0xf);
}

TBOOL AInsectGuard::UnkSlot80()
{
    switch (m_iUnk0C) {
    case 0x0F:
        if (AEnemy::UnkSlot80() != TFALSE)
            Unk7F0C2090(0x10);
        break;
    case 0x10:
        return AEnemy::UnkSlot80();
    default:
        return TTRUE;
    }
    return TFALSE;
}

TUINT32 AInsectGuard::Unk7F0DD578() { return GuardData(this)->m_iUnk04; }

TUINT32 AInsectGuard::Unk7F0DD588() { return GuardData(this)->m_iUnk08; }

void AInsectGuard::Unk7F0CC7D0()
{
    UnkSlot27(*GuardData(this)->m_pVec0C);
    AEnemy::Unk7F0CC7D0();
}

TFLOAT AInsectGuard::Unk7F0DD598() { return GuardData(this)->m_fUnk14; }

TFLOAT AInsectGuard::Unk7F0DD5A8() { return GuardData(this)->m_fUnk18; }

TFLOAT AInsectGuard::Unk7F0DD5B8() { return GuardData(this)->m_fUnk10; }

TUINT32 AInsectGuard::Unk7F0DD5C8() { return GuardData(this)->m_uiUnk20; }

TFLOAT AInsectGuard::Unk7F0DD5D8() { return GuardData(this)->m_fUnk48; }

TFLOAT AInsectGuard::Unk7F0DD5E8() { return GuardData(this)->m_fUnk1C; }

TFLOAT AInsectGuard::UnkSlot88() { return GuardData(this)->m_fUnk74; }

TFLOAT AInsectGuard::Unk7F0DD840() { return GuardData(this)->m_fUnk3C * GuardData(this)->m_fUnk3C; }

TFLOAT AInsectGuard::UnkStripped() { return -1.0f; }
