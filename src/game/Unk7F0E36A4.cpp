// Registers class ACrustyArmoured.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "game/AEnemyStandIn.h"
#include "game/TUnkRootData.h"
#include "game/AEnemyScheduleStandIn.h"
#include "game/AModelInstance.h"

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

