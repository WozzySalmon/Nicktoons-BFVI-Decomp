// Unit 0x7F04EAB4-0x7F04F94C: AInGamePauseState.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F18DC14.h"

// An animation's parameters; the constructor sets the defaults.
class TUnk7F0676F4 {
public:
    TUnk7F0676F4() __asm__("fn_7F0676F4");

    TFLOAT m_fUnk00;
    TFLOAT m_fUnk04;
    TFLOAT m_fUnk08;
    TINT m_iUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
};

// An animation (0x78 bytes).
class TUnk7F06F378 {
public:
    TUnk7F06F378() __asm__("fn_7F06F378");
    ~TUnk7F06F378();

    void Unk7F06F410(const TUnk7F0676F4 *a_pParams, TINT a_iUnk) __asm__("fn_7F06F410");
    void Unk7F06F464(TFLOAT a_fDeltaTime) __asm__("fn_7F06F464");

    TUINT8 m_aUnk[0x78];
};

class AInGamePauseState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AInGamePauseState();
    virtual ~AInGamePauseState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion() __asm__("fn_7F04ECA0");
    virtual void OnRemoval() __asm__("fn_7F04F1A4");
    virtual void OnActivate();
    virtual void OnDeactivate();

    void Unk7F04F3A0(TBOOL a_bUnk) __asm__("fn_7F04F3A0");
    void Unk7F04F5D0();
    void Unk7F04F624();
    void Unk7F04F6C8(TUnk7F18BD34 *a_pElement, TUnk7F18BD34 *a_pParent);
    void Unk7F04F7C4();

    TUnk7F008A70 m_oUnk15CC;      // 0x15CC
    TINT m_iUnk15EC;              // 0x15EC
    TINT m_iUnk15F0;              // 0x15F0
    TUnk7F18BD34 m_oUnk15F4;      // 0x15F4
    TUnk7F18BD34 m_oUnk1648;      // 0x1648
    TUnk7F18DC14 m_aUnk169C[10];  // 0x169C
    TUnk7F06F378 m_oUnk1B4C;      // 0x1B4C
    TUnk7F06F378 m_oUnk1BC4;      // 0x1BC4
    TUnk7F071B74 m_oUnk1C3C;      // 0x1C3C
};

struct TUnk80135224Data {
    TUINT8 m_aUnk[0x874];
    TFLOAT m_fUnk874;
    TFLOAT m_fUnk878;
    TFLOAT m_fUnk87C;
};

struct TUnk80135224 {
    TUINT8 m_aUnk[0x58];
    TUnk80135224Data *m_pUnk58;
};

class TUnk7F0050A8 {
public:
    TBOOL Unk7F0050A8() __asm__("fn_7F0050A8");
};

struct TUnk8013558C {
    TINT m_iUnk00;
    TUnk7F0050A8 m_oUnk04;
};

extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

TClass *AInGamePauseState::GetClass() const { return &ms_oClass; }
TObject *AInGamePauseState::CreateTObject() { return (TObject *)new AInGamePauseState(); }
TObject *AInGamePauseState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGamePauseState(); }
void AInGamePauseState::InitialiseClass() {}
void AInGamePauseState::DeinitialiseClass() {}
TClass AInGamePauseState::ms_oClass("AInGamePauseState", &ABaseMenuState::ms_oClass, AInGamePauseState::CreateTObject, AInGamePauseState::CreateTObjectInPlace,
                       AInGamePauseState::InitialiseClass, AInGamePauseState::DeinitialiseClass, 0x10000,
                       sizeof(AInGamePauseState), 4);

AInGamePauseState::AInGamePauseState()
    : m_iUnk15EC(0), m_iUnk15F0(1)
{
    Unk7F04F5D0();
    Unk7F04F624();
}

AInGamePauseState::~AInGamePauseState()
{
    Unk7F04F3A0(TFALSE);
}

void AInGamePauseState::OnActivate()
{
    Unk7F04F3A0(TTRUE);
    ABaseMenuState::OnActivate();
}

void AInGamePauseState::OnDeactivate()
{
    Unk7F04F3A0(TFALSE);
    ABaseMenuState::OnDeactivate();
}

TBOOL AInGamePauseState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_oUnk2C.m_iUnk25C == 3) {
        m_oUnk1BC4.Unk7F06F464(a_fDeltaTime);
        m_oUnk1B4C.Unk7F06F464(a_fDeltaTime);
    }
    m_oUnk15CC.Unk7F008E50(a_fDeltaTime);
    if (m_oUnk15CC.Unk7F0097D0(6) == 1) {
        lbl_801352C8->m_iUnk494 = 0;
        return TTRUE;
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void AInGamePauseState::Unk7F04F5D0()
{
    if (lbl_8013558C->m_oUnk04.Unk7F0050A8() == TTRUE || lbl_801352C8->Unk7F08A040() == TTRUE)
        m_iUnk15EC = 1;
}

void AInGamePauseState::Unk7F04F624()
{
    TUnk7F086C1C *pUnk = lbl_801352C8;
    m_iUnk15F0 = (!pUnk->Unk7F089E9C() && pUnk->Unk7F089108(TString8(pUnk->Unk7F088DF8(10)))) || pUnk->Unk7F08A040();
}

void AInGamePauseState::Unk7F04F6C8(TUnk7F18BD34 *a_pElement, TUnk7F18BD34 *a_pParent)
{
    TUnk80135224Data *pData = lbl_80135224->m_pUnk58;
    TFLOAT fWidth;
    TFLOAT fHeight;
    a_pElement->Unk7F18C4A8(&fWidth, &fHeight);
    TFLOAT fParentWidth;
    TFLOAT fParentHeight;
    a_pParent->Unk7F18C4A8(&fParentWidth, &fParentHeight);
    // The height the parent has so far is where the new element goes.
    TFLOAT fTop = fParentHeight;
    a_pElement->m_iUnk34 = 1;
    a_pElement->m_iUnk38 = 1;
    a_pElement->m_oUnk10.Set(0.0f, fTop + pData->m_fUnk874);
    a_pParent->Unk7F18C4BC(TMath::Max(fWidth, fParentWidth), fTop + fHeight + pData->m_fUnk874);
    a_pParent->Unk7F18BE50(a_pElement);
}

void AInGamePauseState::Unk7F04F7C4()
{
    TUnk80135224Data *pData = lbl_80135224->m_pUnk58;
    TUnk7F0676F4 oParams;
    oParams.m_iUnk0C = 1;
    oParams.m_fUnk00 = 1.0f;
    oParams.m_iUnk18 = 0;
    oParams.m_fUnk14 = pData->m_fUnk87C;
    oParams.m_fUnk04 = 0.0f;
    oParams.m_fUnk10 = 0.0f;
    oParams.m_fUnk08 = 1.0f;
    m_oUnk1B4C.Unk7F06F410(&oParams, 0);
    oParams.m_fUnk08 = pData->m_fUnk878;
    m_oUnk1BC4.Unk7F06F410(&oParams, 0);
}
