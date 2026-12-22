// Registers class ASoundDebugState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2SList.h"
#include "game/AGameState.h"

class ASoundDebugState {
    TDECLARE_CLASS();

public:
    ASoundDebugState() __asm__("fn_7F014870");

    TUINT8 m_aUnk[0x4c38];
};

TClass *ASoundDebugState::GetClass() const { return &ms_oClass; }
TObject *ASoundDebugState::CreateTObject() { return (TObject *)new ASoundDebugState(); }
TObject *ASoundDebugState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASoundDebugState(); }
void ASoundDebugState::InitialiseClass() {}
void ASoundDebugState::DeinitialiseClass() {}
TClass ASoundDebugState::ms_oClass("ASoundDebugState", &AGameState::ms_oClass, ASoundDebugState::CreateTObject, ASoundDebugState::CreateTObjectInPlace,
                       ASoundDebugState::InitialiseClass, ASoundDebugState::DeinitialiseClass, 0x10000,
                       sizeof(ASoundDebugState), 4);

// The sound debug state's small helper objects share a common polymorphic
// base (vptr at 0x8, after two base words) and five concrete subclasses;
// their real names are unknown, so they are named by their key function's
// address (TUnk<address>), and unknown virtuals by vtable slot.
class TUnk7F0129BC;

class TUnk801350BC {
public:
    void Unk7F011EB8() __asm__("fn_7F011EB8");
    TBOOL Unk7F01246C() __asm__("fn_7F01246C");
    void Unk7F0124D8() __asm__("fn_7F0124D8");
    void Unk7F01252C(TINT a_iUnk);
    void Unk7F01259C(TFLOAT a_fUnk) __asm__("fn_7F01259C");
    TBOOL Unk7F0125FC() __asm__("fn_7F0125FC");
    void Unk7F012614(TINT a_iUnk) __asm__("fn_7F012614");
    TBOOL Unk7F0127EC(TINT a_iUnk) __asm__("fn_7F0127EC");
    void Unk7F0128FC();
    TBOOL Unk7F012960(TINT a_iUnk) __asm__("fn_7F012960");
    TBOOL Unk7F011D2C(TUnk7F0129BC *a_pObj) __asm__("fn_7F011D2C");

    TINT m_iUnk00;   // 0x0
    TINT m_iUnk04;   // 0x4
    TINT m_iUnk08;   // 0x8
    TINT m_iUnk0C;   // 0xc
    TFLOAT m_fUnk10; // 0x10
    TFLOAT m_fUnk14; // 0x14
    TINT m_iUnk18;   // 0x18
    TUnk7F0129BC *m_pUnk1C; // 0x1c
    TINT m_iUnk20;   // 0x20
    T2SList<TUnk7F0129BC> m_oList24; // 0x24
    T2SList<TUnk7F0129BC> m_oList28; // 0x28
    TUINT8 m_aUnk2C[0x28];
};


class TUnk7F0129BCBase : public T2GenericSList::Node {
public:
    TUnk801350BC *m_pUnk04;       // 0x4
};

class TUnk7F0129BC : public TUnk7F0129BCBase {
public:
    virtual ~TUnk7F0129BC();                // slot 1
    virtual void Unk2() = 0;                // slot 2
    virtual TBOOL Unk3(TFLOAT) = 0;         // slot 3
    virtual TINT Unk4() = 0;                // slot 4
    virtual TINT Unk5();                    // slot 5
};

class TUnk7F0129F8 : public TUnk7F0129BC {
public:
    virtual ~TUnk7F0129F8();                // slot 1
    virtual void Unk2();                    // slot 2
    virtual TBOOL Unk3(TFLOAT);             // slot 3
    virtual TINT Unk4();                    // slot 4
};

class TUnk7F012ADC : public TUnk7F0129BC {
public:
    virtual ~TUnk7F012ADC();                // slot 1
    virtual void Unk2();                    // slot 2
    virtual TBOOL Unk3(TFLOAT) __asm__("fn_7F012B8C");             // slot 3
    virtual TINT Unk4();                    // slot 4
    virtual TINT Unk5();                    // slot 5

    TINT m_iUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
};

class TUnk7F012C34 : public TUnk7F0129BC {
public:
    virtual ~TUnk7F012C34();                // slot 1
    virtual void Unk2();                    // slot 2
    virtual TBOOL Unk3(TFLOAT);             // slot 3
    virtual TINT Unk4();                    // slot 4

    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
};

class TUnk7F012D38 : public TUnk7F0129BC {
public:
    virtual ~TUnk7F012D38();                // slot 1
    virtual void Unk2();                    // slot 2
    virtual TBOOL Unk3(TFLOAT) __asm__("fn_7F012DE8");             // slot 3
    virtual TINT Unk4();                    // slot 4

    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
};

class TUnk7F012E98 : public TUnk7F0129BC {
public:
    virtual ~TUnk7F012E98();                // slot 1
    virtual void Unk2();                    // slot 2
    virtual TBOOL Unk3(TFLOAT) __asm__("fn_7F012F50");             // slot 3
    virtual TINT Unk4();                    // slot 4
    virtual TINT Unk5();                    // slot 5

    TINT m_iUnk0C;
    TINT m_iUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TINT m_iUnk1C;
};

inline TUnk7F0129BC::~TUnk7F0129BC()
{
}

void TUnk801350BC::Unk7F011EB8()
{
    m_oList24.DeleteAll();
    m_oList28.DeleteAll();
    if (m_pUnk1C)
        delete m_pUnk1C;
    m_pUnk1C = TNULL;
}

TBOOL TUnk801350BC::Unk7F0127EC(TINT a_iUnk)
{
    TBOOL bFound = TFALSE;
    if (m_iUnk04 != -1)
        bFound = (m_iUnk08 == a_iUnk);
    T2SList<TUnk7F0129BC>::Iterator it = m_oList24.Begin();
    T2SList<TUnk7F0129BC>::Iterator itEnd = m_oList24.End();
    for (; it != itEnd; it++) {
        if (it->Unk4() == 0 && it->Unk5() == a_iUnk)
            bFound = TTRUE;
    }
    return bFound;
}

TUnk7F0129F8::~TUnk7F0129F8()
{
}

TUnk7F012ADC::~TUnk7F012ADC()
{
}

TUnk7F012C34::~TUnk7F012C34()
{
}

TUnk7F012D38::~TUnk7F012D38()
{
}

TUnk7F012E98::~TUnk7F012E98()
{
}

TINT TUnk7F0129BC::Unk5()
{
    return -1;
}

void TUnk7F0129F8::Unk2()
{
}

TINT TUnk7F0129F8::Unk4()
{
    return 1;
}

TINT TUnk7F012ADC::Unk4()
{
    return 0;
}

TINT TUnk7F012ADC::Unk5()
{
    return m_iUnk0C;
}

void TUnk7F012C34::Unk2()
{
}

TINT TUnk7F012C34::Unk4()
{
    return 2;
}

TINT TUnk7F012D38::Unk4()
{
    return 3;
}

TINT TUnk7F012E98::Unk4()
{
    return 4;
}

TINT TUnk7F012E98::Unk5()
{
    return m_iUnk0C;
}

// Audio manager singleton (lbl_801350BC).
TINT fn_7F015AA4(TINT a_iUnk) __asm__("fn_7F015AA4");
void fn_7F1ADDA8() __asm__("fn_7F1ADDA8");

TBOOL TUnk7F012ADC::Unk3(TFLOAT a_fDelta)
{
    if (m_fUnk14 <= 0.0f)
        return TTRUE;
    if (!m_pUnk04->Unk7F0125FC())
        return TTRUE;
    m_fUnk10 += a_fDelta;
    if (m_fUnk10 < m_fUnk14) {
        m_pUnk04->Unk7F01259C(m_fUnk10 / m_fUnk14);
        return TFALSE;
    }
    m_pUnk04->Unk7F01259C(1.0f);
    return TTRUE;
}

TBOOL TUnk7F012D38::Unk3(TFLOAT a_fDelta)
{
    if (!m_pUnk04->Unk7F0125FC())
        return TTRUE;
    if (m_fUnk10 <= 0.0f)
        return TTRUE;
    if (!m_pUnk04->Unk7F0125FC())
        return TTRUE;
    m_fUnk0C += a_fDelta;
    if (m_fUnk0C < m_fUnk10) {
        m_pUnk04->Unk7F01259C(m_fUnk0C / m_fUnk10);
        return TFALSE;
    }
    m_pUnk04->Unk7F01259C(1.0f);
    return TTRUE;
}

TBOOL TUnk7F012E98::Unk3(TFLOAT a_fDelta)
{
    if (m_fUnk18 <= 0.0f)
        return TTRUE;
    if (!m_pUnk04->Unk7F0125FC())
        return TTRUE;
    m_fUnk14 += a_fDelta;
    if (m_fUnk14 < m_fUnk18) {
        m_pUnk04->Unk7F01259C(m_fUnk14 / m_fUnk18);
        return TFALSE;
    }
    m_pUnk04->Unk7F01259C(1.0f);
    return TTRUE;
}

void TUnk801350BC::Unk7F01252C(TINT a_iUnk)
{
    m_iUnk08 = a_iUnk;
    m_iUnk04 = fn_7F015AA4(a_iUnk);
    if (m_iUnk04 != -1)
        m_iUnk18 = 1;
    else
        m_iUnk18 = 0;
}
void TUnk801350BC::Unk7F0128FC()
{
    Unk7F011EB8();
    Unk7F012614(1);
    fn_7F1ADDA8();
}

