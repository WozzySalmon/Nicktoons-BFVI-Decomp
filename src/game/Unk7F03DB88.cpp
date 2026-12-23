// Registers class AEndLevelWaitState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AGameState.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F086C1C.h"

TCHAR *String8Copy(TCHAR *a_szDst, const TCHAR *a_szSrc, TINT a_iSize) __asm__("fn_7F16FB3C");
void Unk7F18C6E4(TINT a_iValue) __asm__("fn_7F18C6E4");
TINT Unk7F08CDD8(void *a_pUnk) __asm__("fn_7F08CDD8");

extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern void *lbl_801352EC;
extern TINT lbl_80135764;

struct TUnk80135760 {
    TUINT32 m_uiUnk0;
    TUnk7F18BD34 *m_pUnk4;
};

extern TUnk80135760 *lbl_80135760 __asm__("lbl_80135760");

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

class TUnk7F06FFA8 : public TUnk7F071B74 {
public:
    TUnk7F06FFA8() __asm__("fn_7F06FFA8");
    virtual ~TUnk7F06FFA8();

    TUINT8 m_aUnk174[0x208]; // 0x174
};

class AEndLevelWaitState : public AGameState {
    TDECLARE_CLASS();

public:
    AEndLevelWaitState();
    virtual ~AEndLevelWaitState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    void Unk7F03DEC4(TINT a_iUnk);
    void Unk7F03DECC(TINT a_iUnk);
    void Unk7F03DED4(const TCHAR *a_szName, TINT a_iFlag);
    void Unk7F03DEF8(TINT a_iUnk00, TINT a_iUnk04);

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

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

TFLOAT AEndLevelWaitState::UnkStripped() { return -1.0f; }

AEndLevelWaitState::AEndLevelWaitState()
    : m_iUnk3A8(3), m_iUnk3AC(0), m_iUnk3FC(0)
{
    m_oUnk2C.SetUnk50(0x80);
}

AEndLevelWaitState::~AEndLevelWaitState()
{
    m_oUnk2C.ClearUnk0C();
}

void AEndLevelWaitState::OnActivate()
{
    m_iUnk3FC = lbl_80135764;
    Unk7F18C6E4(0x80);
    lbl_80135760->m_pUnk4->Unk7F18BE50(&m_oUnk2C);
    AGameState::OnActivate();
    lbl_801351E8->Unk7F051010(0x41);
    lbl_801351E8->Unk7F050EAC();
}

void AEndLevelWaitState::OnDeactivate()
{
    Unk7F18C6E4(m_iUnk3FC);
    lbl_801351E8->Unk7F050E54();
    m_oUnk2C.ClearUnk0C();
    AGameState::OnDeactivate();
}

void AEndLevelWaitState::OnRemoval()
{
    TUnk7F086C1C *pUnk = lbl_801352C8;
    switch (m_iUnk3A8) {
    case 1:
        pUnk->Unk7F08BB84(m_iUnk3AC);
        break;
    case 2:
        pUnk->Unk7F08BC3C(m_oUnk3B0.m_szName, m_oUnk3B0.m_iFlag);
        break;
    case 0:
        pUnk->Unk7F08BDB0(m_oUnk3F4.m_iUnk00, m_oUnk3F4.m_iUnk04);
        break;
    }
    AGameState::OnRemoval();
}

TBOOL AEndLevelWaitState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (Unk7F08CDD8(lbl_801352EC) != 0)
        return TTRUE;
    return AGameState::OnUpdate(a_fDeltaTime);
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
