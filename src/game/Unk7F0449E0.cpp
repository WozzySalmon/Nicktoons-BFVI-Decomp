// Unit 0x7F0449E0-0x7F0451D4: ABaseMenuState, the base of the menu screens.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F065C84.h"
#include "game/TUnk80135098.h"
#include "game/TUnk801350BC.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80135760.h"

struct TUnk8013523C {
    struct TUnk8 {
        TUINT8 m_aUnk00[0x8];
        TFLOAT m_fUnk08;
    };

    TUINT8 m_aUnk00[0x8];
    TUnk8 *m_pUnk08;
};

extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");
extern TUnk8013523C *lbl_8013523C __asm__("lbl_8013523C");

void fn_7F050AAC(TINT a_iId) __asm__("fn_7F050AAC");

TClass *ABaseMenuState::GetClass() const { return &ms_oClass; }
TObject *ABaseMenuState::CreateTObject() { return (TObject *)new ABaseMenuState(); }
TObject *ABaseMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABaseMenuState(); }
void ABaseMenuState::InitialiseClass() {}
void ABaseMenuState::DeinitialiseClass() {}
TClass ABaseMenuState::ms_oClass("ABaseMenuState", &AGameState::ms_oClass, ABaseMenuState::CreateTObject, ABaseMenuState::CreateTObjectInPlace,
                       ABaseMenuState::InitialiseClass, ABaseMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABaseMenuState), 4);

TINT lbl_801351B4 = 24;     // the menus' music
TBOOL lbl_801351B8 = TTRUE; // whether no picture is behind the menu

TUnk7F065C84 lbl_800CB640; // the picture behind the menu

static inline void SetBackgroundUnk50(TINT a_iUnk) { lbl_800CB640.SetUnk50(a_iUnk); }

ABaseMenuState::ABaseMenuState()
    : m_iUnk159C(-1), m_iUnk15C0(0), m_iUnk15C4(1), m_iUnk15C8(-1)
{
    lbl_80135098->Unk7F00A374(0);
    m_oUnk15A0.Unk7F00976C(0, 0, -1.0f);
    m_oUnk15A0.Unk7F008E50(0.0f);
    m_oUnk2C.SetUnk50(4);
    SetBackgroundUnk50(29);
}

ABaseMenuState::~ABaseMenuState() {}

TBOOL ABaseMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_oUnk2C.Unk7F06CBE0() == TTRUE)
        m_iUnk159C = m_oUnk2C.GetUnk140();
    if (m_iUnk159C > -1)
        return TTRUE;
    m_oUnk15A0.Unk7F008E50(a_fDeltaTime);
    if (m_iUnk15C0 == 0 && m_oUnk15A0.Unk7F0097D0(0)) {
        m_oUnk2C.Unk7F06C534();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ABaseMenuState::OnInsertion()
{
    m_oUnk2C.RemoveSelf();
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oUnk2C);
    m_oUnk2C.Unk7F06C698(2);
    AGameState::OnInsertion();
}

void ABaseMenuState::Unk7F044C88(TINT a_iState)
{
    m_iUnk159C = a_iState;
}

void ABaseMenuState::OnRemoval()
{
    m_oUnk2C.RemoveSelf();
    m_oUnk290.Unk7F069764();
    if (lbl_801351B8 == TTRUE)
        lbl_800CB640.RemoveSelf();
    m_oUnk2C.Unk7F06B6B4();
    AGameState::OnRemoval();
}

void ABaseMenuState::OnActivate()
{
    lbl_801351E8->Unk7F051010(m_iUnk15C8);
    lbl_801351E8->Unk7F050EAC();
    lbl_80135098->Unk7F00A374(0);
    m_oUnk2C.RemoveSelf();
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oUnk2C);
    if (m_iUnk15C4 == 1)
        Unk7F044EFC(m_iUnk15C0 == 0);
    AGameState::OnActivate();
}

void ABaseMenuState::OnDeactivate()
{
    lbl_801351E8->Unk7F050E54();
    m_oUnk2C.RemoveSelf();
    m_oUnk290.Unk7F069764();
    AGameState::OnDeactivate();
}

void ABaseMenuState::Unk7F044DEC()
{
    if (m_iUnk15C8 != -1)
        fn_7F050AAC(m_iUnk15C8);
}

void fn_7F044E18(const TCHAR *a_szName, TINT a_iUnk) __asm__("fn_7F044E18");
void fn_7F044EB0() __asm__("fn_7F044EB0");
void fn_7F045014() __asm__("fn_7F045014");

// Shows a picture behind the menu.
void fn_7F044E18(const TCHAR *a_szName, TINT a_iUnk)
{
    TUnk7F18BD34 *pRoot = lbl_80135760->GetRootElement();
    pRoot->AddChildHead(&lbl_800CB640);
    if (lbl_801351B8 == TTRUE) {
        lbl_800CB640.Unk7F065D24(a_szName, a_iUnk);
        lbl_801351B8 = TFALSE;
    }
    TFLOAT fWidth;
    TFLOAT fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    lbl_800CB640.TUnk7F18BD34::SetDimensions(fWidth, fHeight);
}

// Takes it away again.
void fn_7F044EB0()
{
    lbl_800CB640.RemoveSelf();
    lbl_800CB640.Unk7F065DAC();
    lbl_801351B8 = TTRUE;
}

void ABaseMenuState::Unk7F044EFC(TBOOL a_bUnk)
{
    TFLOAT fX;
    TFLOAT fY;
    m_oUnk290.Unk7F069764();
    m_oUnk290.Unk7F0695A4(a_bUnk);
    m_oUnk290.GetTransform().SetIdentity();
    m_oUnk290.SetAnchors(7, 7);
    m_oUnk290.GetTransform().GetTranslation(fX, fY);
    m_oUnk290.GetTransform().SetTranslation(fX, fY - lbl_8013523C->m_pUnk08->m_fUnk08);
    m_oUnk290.SetUnk50(4);
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oUnk290);
}

void ABaseMenuState::Unk7F044FA8(TINT a_iArg1, TINT a_iArg2, TFLOAT a_fArg3, TFLOAT a_fArg4)
{
    m_oUnk290.Unk7F0695A4(a_iArg1);
    m_oUnk290.SetAnchors(a_iArg2, a_iArg2);
    m_oUnk290.SetTransform(a_fArg3, a_fArg4, 0.0f);
}

// Plays the menus' music if it isn't playing.
void fn_7F045014()
{
    if (lbl_801351B4 != lbl_801350BC->m_iUnk08) {
        lbl_801350BC->Unk7F0128C0();
        lbl_801350BC->Unk7F011FA0(lbl_801351B4, 1.0f, 30.0f);
    }
}

TINT ABaseMenuState::Unk7F045B0C()
{
    return !lbl_80135098->m_aUnk14.Unk7F005090();
}

void ABaseMenuState::Unk7F045AF8()
{
    lbl_801351E8->Unk7F05100C();
}
