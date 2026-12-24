// Unit 0x7F04C94C-0x7F04CD1C: AEndOfGameState, the text at the end of the game.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AEndOfGameState.h"
#include "game/AApplication.h"
#include "game/AInputHelper.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "toshi/T2Locale.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");
extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");

TClass *AEndOfGameState::GetClass() const { return &ms_oClass; }
TObject *AEndOfGameState::CreateTObject() { return (TObject *)new AEndOfGameState(); }
TObject *AEndOfGameState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEndOfGameState(); }
void AEndOfGameState::InitialiseClass() {}
void AEndOfGameState::DeinitialiseClass() {}
TClass AEndOfGameState::ms_oClass("AEndOfGameState", &ABaseMenuState::ms_oClass, AEndOfGameState::CreateTObject, AEndOfGameState::CreateTObjectInPlace,
                       AEndOfGameState::InitialiseClass, AEndOfGameState::DeinitialiseClass, 0x10000,
                       sizeof(AEndOfGameState), 4);

AEndOfGameState::AEndOfGameState()
{
    m_iUnk15C0 = 1;
    lbl_80135098->SetContext(0);
    m_oUnk15CC.AddMapping(1, 0, -1.0f);
    m_oUnk15CC.Update(0.0f);
}

AEndOfGameState::~AEndOfGameState() {}

void AEndOfGameState::OnInsertion()
{
    m_oMenu.AddText(T2Locale::ms_pSingleton->GetString(0x76), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oMenu.AddText(T2Locale::ms_pSingleton->GetString(0x77), &AGUIManager::ms_pSingleton->m_pUnk58->m_oDefaultText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AEndOfGameState::OnRemoval()
{
    ABaseMenuState::OnRemoval();
    lbl_801352C8->ShowEndLevelSave();
    g_oTheApp.SetPaused(0);
}

void AEndOfGameState::OnActivate()
{
    ABaseMenuState::OnActivate();
    PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
}

TBOOL AEndOfGameState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oUnk15CC.Update(a_fDeltaTime);
    if (m_oMenu.m_iState == AGUIMenu::STATE_Open && m_oUnk15CC.IsJustDown(1))
        SetChosenEntry(0);
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}
