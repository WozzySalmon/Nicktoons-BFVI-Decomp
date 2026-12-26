// The menu with the drawings.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AInputMap.h"
#include "game/AArtMenuState.h"
#include "game/AApplication.h"
#include "game/AFullScreenPicture.h"
#include "toshi/T2GUI.h"
#include "toshi/TMath.h"

extern AFullScreenPicture g_oMenuPicture; // the picture behind the menu

static inline TBOOL IsPictureLoaded() { return !g_oMenuPicture.GetState(); }

// Shows a picture behind the menu, and takes it away.
void ShowBackgroundPicture(const TCHAR *a_szName, TINT a_iInBackground) __asm__("ShowBackgroundPicture__FPCci");
void HideBackgroundPicture() __asm__("HideBackgroundPicture__Fv");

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
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Art);
    m_oInput.AddMapping(AInputMap::ACTION_NextPicture, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_PreviousPicture, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Back, TFALSE, -1.0f);
    m_oInput.Update(0.0f);
}

AArtMenuState::~AArtMenuState()
{
    m_oBackground.RemoveSelf();
}

void AArtMenuState::OnActivate()
{
    TFLOAT fWidth;
    TFLOAT fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    fWidth += 1.0f;
    fHeight += 1.0f;
    m_oBackground.Create(fWidth, fHeight);
    TFLOAT fOffset = 0.0f;
    m_oBackground.SetColour(0xFF);
    m_oBackground.SetAlpha(1.0f);
    ABaseMenuState::OnActivate();
    PlaceButtonPrompts(3, 7, fOffset, fOffset);
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Art);
    m_oMenu.RemoveSelf();
}

void AArtMenuState::OnDeactivate()
{
    m_oBackground.RemoveSelf();
    ABaseMenuState::OnDeactivate();
}

void AArtMenuState::OnInsertion()
{
    ABaseMenuState::OnInsertion();
    m_oMenu.RemoveSelf();
}

TBOOL AArtMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (g_oMenuPicture.GetState()) {
        if (!m_bPromptsHidden) {
            m_bPromptsHidden = TTRUE;
            m_oPrompts.Hide();
        }
    } else if (m_bPromptsHidden == TTRUE) {
        m_bPromptsHidden = TFALSE;
        m_oPrompts.Show();
    }

    if (m_bFirst == TTRUE && IsPictureLoaded() == TTRUE) {
        ShowBackgroundPicture(GetPictureName(), 1);
        g_pGUI->GetRootElement()->AddChildHead(&m_oBackground);
        m_bFirst = TFALSE;
    }
    if (UpdateInput(a_fDeltaTime) == TTRUE)
        return TTRUE;
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

TBOOL AArtMenuState::UpdateInput(TFLOAT a_fDeltaTime)
{
    TBOOL bChanged = TFALSE;
    m_oInput.Update(a_fDeltaTime);
    if (m_oInput.IsJustDown(0x25)) {
        TMath::Wrap(++m_iPicture, 1, NUM_PICTURES);
        bChanged = TTRUE;
    } else if (m_oInput.IsJustDown(0x26)) {
        TMath::Wrap(--m_iPicture, 1, NUM_PICTURES);
        bChanged = TTRUE;
    } else if (m_oInput.IsJustDown(0) && !g_oMenuPicture.GetState()) {
        return TTRUE;
    }

    if (bChanged == TTRUE && !m_bFirst && !g_oMenuPicture.GetState()) {
        HideBackgroundPicture();
        ShowBackgroundPicture(GetPictureName(), 1);
        g_pGUI->GetRootElement()->AddChildHead(&m_oBackground);
    }
    return TFALSE;
}

void AArtMenuState::OnRemoval()
{
    HideBackgroundPicture();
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
