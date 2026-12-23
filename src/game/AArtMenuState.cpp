// The menu with the drawings.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AArtMenuState.h"
#include "game/AApplication.h"
#include "game/TUnk7F065C84.h"
#include "game/TUnk80135760.h"
#include "toshi/TMath.h"

extern TUnk7F065C84 lbl_800CB640; // the picture behind the menu

static inline TBOOL IsPictureLoaded() { return !lbl_800CB640.GetUnk74(); }

// Shows a picture behind the menu, and takes it away.
void fn_7F044E18(const TCHAR *a_szName, TINT a_iUnk) __asm__("fn_7F044E18");
void fn_7F044EB0() __asm__("fn_7F044EB0");

TClass *AArtMenuState::GetClass() const { return &ms_oClass; }
TObject *AArtMenuState::CreateTObject() { return (TObject *)new AArtMenuState(); }
TObject *AArtMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AArtMenuState(); }
void AArtMenuState::InitialiseClass() {}
void AArtMenuState::DeinitialiseClass() {}
TClass AArtMenuState::ms_oClass("AArtMenuState", &ABaseMenuState::ms_oClass, AArtMenuState::CreateTObject, AArtMenuState::CreateTObjectInPlace,
                       AArtMenuState::InitialiseClass, AArtMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AArtMenuState), 4);

AArtMenuState::AArtMenuState() : m_iPicture(1), m_bFirst(TTRUE), m_bPromptsHidden(TFALSE)
{
    TUnk80135098::ms_pSingleton->Unk7F00A374(5);
    m_oInput.Unk7F00976C(0x25, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(0x26, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(0, TFALSE, -1.0f);
    m_oInput.Unk7F008E50(0.0f);
}

AArtMenuState::~AArtMenuState()
{
    m_oUnk1604.RemoveSelf();
}

void AArtMenuState::OnActivate()
{
    TFLOAT fWidth;
    TFLOAT fHeight;
    lbl_80135760->GetRootElement()->GetDimensions(fWidth, fHeight);
    fWidth += 1.0f;
    fHeight += 1.0f;
    m_oUnk1604.Unk7F18DC94(fWidth, fHeight);
    TFLOAT fOffset = 0.0f;
    m_oUnk1604.SetColour(0xFF);
    m_oUnk1604.SetAlpha(1.0f);
    ABaseMenuState::OnActivate();
    Unk7F044FA8(3, 7, fOffset, fOffset);
    TUnk80135098::ms_pSingleton->Unk7F00A374(5);
    m_oUnk2C.RemoveSelf();
}

void AArtMenuState::OnDeactivate()
{
    m_oUnk1604.RemoveSelf();
    ABaseMenuState::OnDeactivate();
}

void AArtMenuState::OnInsertion()
{
    ABaseMenuState::OnInsertion();
    m_oUnk2C.RemoveSelf();
}

TBOOL AArtMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (lbl_800CB640.GetUnk74()) {
        if (!m_bPromptsHidden) {
            m_bPromptsHidden = TTRUE;
            m_oUnk290.Hide();
        }
    } else if (m_bPromptsHidden == TTRUE) {
        m_bPromptsHidden = TFALSE;
        m_oUnk290.Show();
    }

    if (m_bFirst == TTRUE && IsPictureLoaded() == TTRUE) {
        fn_7F044E18(GetPictureName(), 1);
        lbl_80135760->GetRootElement()->AddChildHead(&m_oUnk1604);
        m_bFirst = TFALSE;
    }
    if (UpdateInput(a_fDeltaTime) == TTRUE)
        return TTRUE;
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

TBOOL AArtMenuState::UpdateInput(TFLOAT a_fDeltaTime)
{
    TBOOL bChanged = TFALSE;
    m_oInput.Unk7F008E50(a_fDeltaTime);
    if (m_oInput.Unk7F0097D0(0x25)) {
        TMath::Wrap(++m_iPicture, 1, NUM_PICTURES);
        bChanged = TTRUE;
    } else if (m_oInput.Unk7F0097D0(0x26)) {
        TMath::Wrap(--m_iPicture, 1, NUM_PICTURES);
        bChanged = TTRUE;
    } else if (m_oInput.Unk7F0097D0(0) && !lbl_800CB640.GetUnk74()) {
        return TTRUE;
    }

    if (bChanged == TTRUE && !m_bFirst && !lbl_800CB640.GetUnk74()) {
        fn_7F044EB0();
        fn_7F044E18(GetPictureName(), 1);
        lbl_80135760->GetRootElement()->AddChildHead(&m_oUnk1604);
    }
    return TFALSE;
}

void AArtMenuState::OnRemoval()
{
    fn_7F044EB0();
    g_oTheApp.SetPaused(TFALSE);
    ABaseMenuState::OnRemoval();
}

const TCHAR *AArtMenuState::GetPictureName()
{
    const TCHAR *szPrefix = "bkg_Concept";
    m_strPicture.Format("%s%02d_", szPrefix, m_iPicture);
    m_strPicture += "NTSC_";
    m_strPicture += "ENG";
    return m_strPicture.GetBuffer();
}
