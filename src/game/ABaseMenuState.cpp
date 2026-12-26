// Unit 0x7F0449E0-0x7F0451D4: ABaseMenuState, the base of the menu screens.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AInputMap.h"
#include "game/ABaseMenuState.h"
#include "game/AMenuBackground.h"
#include "game/AFullScreenPicture.h"
#include "game/AInputManager2.h"
#include "game/AMusicManager.h"
#include "game/AButtonPromptManager.h"
#include "game/AGUIManager.h"
#include "toshi/T2GUI.h"


void EnterParentMenuState(TINT a_iId) __asm__("EnterParentMenuState__Fi");

TClass *ABaseMenuState::GetClass() const { return &ms_oClass; }
TObject *ABaseMenuState::CreateTObject() { return (TObject *)new ABaseMenuState(); }
TObject *ABaseMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABaseMenuState(); }
void ABaseMenuState::InitialiseClass() {}
void ABaseMenuState::DeinitialiseClass() {}
TClass ABaseMenuState::ms_oClass("ABaseMenuState", &AGameState::ms_oClass, ABaseMenuState::CreateTObject, ABaseMenuState::CreateTObjectInPlace,
                       ABaseMenuState::InitialiseClass, ABaseMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABaseMenuState), 4);

extern const TINT g_iDefaultMenuMusic = 24;
TINT g_iMenuMusic = g_iDefaultMenuMusic; // the menus' music
TBOOL g_bNoMenuPicture = TTRUE; // whether no picture is behind the menu

AFullScreenPicture g_oMenuPicture; // the picture behind the menu

static inline void SetBackgroundGroups(TINT a_iGroups) { g_oMenuPicture.SetGroups(a_iGroups); }

ABaseMenuState::ABaseMenuState()
    : m_iChosen(-1), m_iNoBack(0), m_iShowPrompts(1), m_iMenuID(MENU_None)
{
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
    m_oMenuInput.AddMapping(AInputMap::ACTION_Back, 0, -1.0f);
    m_oMenuInput.Update(0.0f);
    m_oMenu.SetGroups(4);
    SetBackgroundGroups(29);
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
    if (g_bNoMenuPicture == TTRUE)
        g_oMenuPicture.RemoveSelf();
    m_oMenu.RemoveAll();
    AGameState::OnRemoval();
}

void ABaseMenuState::OnActivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->ShowForState(m_iMenuID);
    TSingleton<AMenuBackground>::ms_pSingleton->Show();
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
    m_oMenu.RemoveSelf();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oMenu);
    if (m_iShowPrompts == 1)
        ShowButtonPrompts(m_iNoBack == 0);
    AGameState::OnActivate();
}

void ABaseMenuState::OnDeactivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
    m_oMenu.RemoveSelf();
    m_oPrompts.Dismiss();
    AGameState::OnDeactivate();
}

void ABaseMenuState::GoBack()
{
    if (m_iMenuID != MENU_None)
        EnterParentMenuState(m_iMenuID);
}

void ShowBackgroundPicture(const TCHAR *a_szName, TINT a_iInBackground) ;
void HideBackgroundPicture() ;
void PlayMenuMusic() ;

// Shows a picture behind the menu.
void ShowBackgroundPicture(const TCHAR *a_szName, TINT a_iInBackground)
{
    T2GUIElement *pRoot = g_pGUI->GetRootElement();
    pRoot->AddChildHead(&g_oMenuPicture);
    if (g_bNoMenuPicture == TTRUE) {
        g_oMenuPicture.SetPicture(a_szName, a_iInBackground);
        g_bNoMenuPicture = TFALSE;
    }
    TFLOAT fWidth;
    TFLOAT fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    g_oMenuPicture.T2GUIElement::SetDimensions(fWidth, fHeight);
}

// Takes it away again.
void HideBackgroundPicture()
{
    g_oMenuPicture.RemoveSelf();
    g_oMenuPicture.Unload();
    g_bNoMenuPicture = TTRUE;
}

void ABaseMenuState::ShowButtonPrompts(TBOOL a_bHasBack)
{
    TFLOAT fX;
    TFLOAT fY;
    m_oPrompts.Dismiss();
    m_oPrompts.ShowPrompts(a_bHasBack);
    m_oPrompts.GetTransform().SetIdentity();
    m_oPrompts.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_oPrompts.GetTransform().GetTranslation(fX, fY);
    m_oPrompts.GetTransform().SetTranslation(fX, fY - AButtonPromptManager::ms_pSingleton->m_pData->m_fBottomMargin);
    m_oPrompts.SetGroups(4);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oPrompts);
}

void ABaseMenuState::PlaceButtonPrompts(TINT a_iSet, TINT a_iAnchor, TFLOAT a_fArg3, TFLOAT a_fArg4)
{
    m_oPrompts.ShowPrompts(a_iSet);
    m_oPrompts.SetAnchors(a_iAnchor, a_iAnchor);
    m_oPrompts.SetTransform(a_fArg3, a_fArg4, 0.0f);
}

// Plays the menus' music if it isn't playing.
void PlayMenuMusic()
{
    if (g_iMenuMusic != AMusicManager::ms_pSingleton->m_iTrack) {
        AMusicManager::ms_pSingleton->StopAll();
        AMusicManager::ms_pSingleton->QueuePlay(g_iMenuMusic, 1.0f, 30.0f);
    }
}

TINT ABaseMenuState::CheckForControllerRemoval()
{
    return !AInputManager2::ms_pSingleton->m_oInGameControllers.IsEmpty();
}

void ABaseMenuState::OnRender()
{
    TSingleton<AMenuBackground>::ms_pSingleton->OnRender();
}
