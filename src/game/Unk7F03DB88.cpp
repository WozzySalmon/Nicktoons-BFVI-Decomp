// Stub written by tools/gen_class_stubs.py: only the registration of
// class AEndLevelWaitState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGameState : public TObject {
public:
    static TClass ms_oClass;
    TUINT8 m_aUnk[0x28];
};

TCHAR *String8Copy(TCHAR *a_szDst, const TCHAR *a_szSrc, TINT a_iSize) __asm__("fn_7F16FB3C");
void Unk7F18C6E4(TINT a_iValue) __asm__("fn_7F18C6E4");
void Unk7F050E54(void *a_pUnk) __asm__("fn_7F050E54");
void Unk7F0458D4(void *a_pThis) __asm__("fn_7F0458D4");
TBOOL Unk7F0453F4(void *a_pThis, TFLOAT a_fDeltaTime) __asm__("fn_7F0453F4");
TINT Unk7F08CDD8(void *a_pUnk) __asm__("fn_7F08CDD8");

extern void *lbl_801351E8;
extern void *lbl_801352EC;

struct TUnk7F03DBF8 {
    TCHAR m_szName[0x40]; // 0x0
    TINT m_iFlag;         // 0x40

    TUnk7F03DBF8();
    void Set(const TCHAR *a_szName, TINT a_iFlag);
};

struct TUnk7F03DC3C {
    TINT m_iUnk00; // 0x0
    TINT m_iUnk04; // 0x4

    TUnk7F03DC3C();
    void Set(TINT a_iUnk00, TINT a_iUnk04);
};

class TUnk7F06FFA8 {
public:
    TUINT8 m_aUnk00[0xc]; // 0x0
    TINT m_iUnk0C;        // 0xc
    TUINT8 m_aUnk10[0x36c]; // 0x10

    void Unk7F18BD10() __asm__("fn_7F18BD10");
    void Reset()
    {
        Unk7F18BD10();
        m_iUnk0C = 0;
    }
};

class AEndLevelWaitState : public AGameState {
    TDECLARE_CLASS();

public:
    AEndLevelWaitState() __asm__("fn_7F03DC5C");

    void Unk7F03DEC4(TINT a_iUnk);
    void Unk7F03DECC(TINT a_iUnk);
    void Unk7F03DED4(const TCHAR *a_szName, TINT a_iFlag);
    void Unk7F03DEF8(TINT a_iUnk00, TINT a_iUnk04);
    void Unk7F03DD98();
    TBOOL Unk7F03DE70(TFLOAT a_fDeltaTime);

    TUnk7F06FFA8 m_oUnk2C;   // 0x2c
    TINT m_iUnk3A8;          // 0x3a8
    TINT m_iUnk3AC;          // 0x3ac
    TUnk7F03DBF8 m_oUnk3B0;  // 0x3b0
    TUnk7F03DC3C m_oUnk3F4;  // 0x3f4
    TINT m_iUnk3FC;          // 0x3fc
};

TClass *AEndLevelWaitState::GetClass() const { return &ms_oClass; }
TObject *AEndLevelWaitState::CreateTObject() { return (TObject *)new AEndLevelWaitState(); }
TObject *AEndLevelWaitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEndLevelWaitState(); }
void AEndLevelWaitState::InitialiseClass() {}
void AEndLevelWaitState::DeinitialiseClass() {}
TClass AEndLevelWaitState::ms_oClass("AEndLevelWaitState", &AGameState::ms_oClass, AEndLevelWaitState::CreateTObject, AEndLevelWaitState::CreateTObjectInPlace,
                       AEndLevelWaitState::InitialiseClass, AEndLevelWaitState::DeinitialiseClass, 0x10000,
                       sizeof(AEndLevelWaitState), 4);

TUnk7F03DBF8::TUnk7F03DBF8()
{
    m_iFlag = 0;
}

void TUnk7F03DBF8::Set(const TCHAR *a_szName, TINT a_iFlag)
{
    String8Copy(m_szName, a_szName, 0x40);
    m_iFlag = a_iFlag;
}

TUnk7F03DC3C::TUnk7F03DC3C()
{
    m_iUnk00 = 0;
    m_iUnk04 = 0;
}

void TUnk7F03DC3C::Set(TINT a_iUnk00, TINT a_iUnk04)
{
    m_iUnk00 = a_iUnk00;
    m_iUnk04 = a_iUnk04;
}

void AEndLevelWaitState::Unk7F03DEC4(TINT a_iUnk)
{
    m_iUnk3A8 = a_iUnk;
}

void AEndLevelWaitState::Unk7F03DECC(TINT a_iUnk)
{
    m_iUnk3AC = a_iUnk;
}

void AEndLevelWaitState::Unk7F03DED4(const TCHAR *a_szName, TINT a_iFlag)
{
    m_oUnk3B0.Set(a_szName, a_iFlag);
}

void AEndLevelWaitState::Unk7F03DEF8(TINT a_iUnk00, TINT a_iUnk04)
{
    m_oUnk3F4.Set(a_iUnk00, a_iUnk04);
}

void AEndLevelWaitState::Unk7F03DD98()
{
    Unk7F18C6E4(m_iUnk3FC);
    Unk7F050E54(lbl_801351E8);
    m_oUnk2C.Reset();
    Unk7F0458D4(this);
}

TBOOL AEndLevelWaitState::Unk7F03DE70(TFLOAT a_fDeltaTime)
{
    if (Unk7F08CDD8(lbl_801352EC) != 0)
        return TTRUE;
    return Unk7F0453F4(this, a_fDeltaTime);
}
