// Unit 0x7F0449E0-0x7F0451D4: ABaseMenuState, the base of the menu screens.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/AMenuBackground.h"
#include "game/AFullScreenPicture.h"
#include "game/AInputManager2.h"
#include "game/AMusicManager.h"
#include "game/AButtonPromptManager.h"
#include "game/AGUIManager.h"
#include "game/T2GUI.h"

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");
extern AMenuBackground *lbl_801351E8 __asm__("lbl_801351E8");

void EnterParentMenuState(TINT a_iId) __asm__("EnterParentMenuState__Fi");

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

AFullScreenPicture lbl_800CB640; // the picture behind the menu

static inline void SetBackgroundUnk50(TINT a_iUnk) { lbl_800CB640.SetGroups(a_iUnk); }

ABaseMenuState::ABaseMenuState()
    : m_iChosen(-1), m_iNoBack(0), m_iShowPrompts(1), m_iMenuID(-1)
{
    lbl_80135098->SetContext(0);
    m_oMenuInput.AddMapping(0, 0, -1.0f);
    m_oMenuInput.Update(0.0f);
    m_oMenu.SetGroups(4);
    SetBackgroundUnk50(29);
}

ABaseMenuState::~ABaseMenuState() {}

TBOOL ABaseMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_oMenu.IsPressed() == TTRUE)
        m_iChosen = m_oMenu.GetPressed();
    if (m_iChosen > -1)
        return TTRUE;
    m_oMenuInput.Update(a_fDeltaTime);
    if (m_iNoBack == 0 && m_oMenuInput.IsJustDown(0)) {
        m_oMenu.PlayBackSound();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ABaseMenuState::OnInsertion()
{
    m_oMenu.RemoveSelf();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oMenu);
    m_oMenu.SetState(2);
    AGameState::OnInsertion();
}

void ABaseMenuState::SetChosenEntry(TINT a_iState)
{
    m_iChosen = a_iState;
}

void ABaseMenuState::OnRemoval()
{
    m_oMenu.RemoveSelf();
    m_oPrompts.Dismiss();
    if (lbl_801351B8 == TTRUE)
        lbl_800CB640.RemoveSelf();
    m_oMenu.RemoveAll();
    AGameState::OnRemoval();
}

void ABaseMenuState::OnActivate()
{
    lbl_801351E8->ShowForState(m_iMenuID);
    lbl_801351E8->Show();
    lbl_80135098->SetContext(0);
    m_oMenu.RemoveSelf();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oMenu);
    if (m_iShowPrompts == 1)
        ShowButtonPrompts(m_iNoBack == 0);
    AGameState::OnActivate();
}

void ABaseMenuState::OnDeactivate()
{
    lbl_801351E8->Hide();
    m_oMenu.RemoveSelf();
    m_oPrompts.Dismiss();
    AGameState::OnDeactivate();
}

void ABaseMenuState::GoBack()
{
    if (m_iMenuID != -1)
        EnterParentMenuState(m_iMenuID);
}

void ShowBackgroundPicture(const TCHAR *a_szName, TINT a_iUnk) ;
void HideBackgroundPicture() ;
void PlayMenuMusic() ;

// Shows a picture behind the menu.
void ShowBackgroundPicture(const TCHAR *a_szName, TINT a_iUnk)
{
    T2GUIElement *pRoot = lbl_80135760->GetRootElement();
    pRoot->AddChildHead(&lbl_800CB640);
    if (lbl_801351B8 == TTRUE) {
        lbl_800CB640.SetPicture(a_szName, a_iUnk);
        lbl_801351B8 = TFALSE;
    }
    TFLOAT fWidth;
    TFLOAT fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    lbl_800CB640.T2GUIElement::SetDimensions(fWidth, fHeight);
}

// Takes it away again.
void HideBackgroundPicture()
{
    lbl_800CB640.RemoveSelf();
    lbl_800CB640.Unload();
    lbl_801351B8 = TTRUE;
}

void ABaseMenuState::ShowButtonPrompts(TBOOL a_bUnk)
{
    TFLOAT fX;
    TFLOAT fY;
    m_oPrompts.Dismiss();
    m_oPrompts.ShowPrompts(a_bUnk);
    m_oPrompts.GetTransform().SetIdentity();
    m_oPrompts.SetAnchors(7, 7);
    m_oPrompts.GetTransform().GetTranslation(fX, fY);
    m_oPrompts.GetTransform().SetTranslation(fX, fY - AButtonPromptManager::ms_pSingleton->m_pData->m_fBottomMargin);
    m_oPrompts.SetGroups(4);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oPrompts);
}

void ABaseMenuState::PlaceButtonPrompts(TINT a_iArg1, TINT a_iArg2, TFLOAT a_fArg3, TFLOAT a_fArg4)
{
    m_oPrompts.ShowPrompts(a_iArg1);
    m_oPrompts.SetAnchors(a_iArg2, a_iArg2);
    m_oPrompts.SetTransform(a_fArg3, a_fArg4, 0.0f);
}

// Plays the menus' music if it isn't playing.
void PlayMenuMusic()
{
    if (lbl_801351B4 != AMusicManager::ms_pSingleton->m_iTrack) {
        AMusicManager::ms_pSingleton->StopAll();
        AMusicManager::ms_pSingleton->QueuePlay(lbl_801351B4, 1.0f, 30.0f);
    }
}

TINT ABaseMenuState::CheckForControllerRemoval()
{
    return !lbl_80135098->m_oInGameControllers.IsEmpty();
}

void ABaseMenuState::Unk7F045AF8()
{
    lbl_801351E8->Unk7F05100C();
}
