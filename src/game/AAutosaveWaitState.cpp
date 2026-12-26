// Unit 0x7F03CAF8-0x7F03CEA8: AAutosaveWaitState, which shows a text until the autosave is done.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/AAutosaveWaitState.h"
#include "game/AMenuBackground.h"
#include "game/AGUIMessageMenu.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2GUIElement.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "toshi/T2GUI.h"
#include "game/AMenuIDs.h"



TClass *AAutosaveWaitState::GetClass() const { return &ms_oClass; }
TObject *AAutosaveWaitState::CreateTObject() { return (TObject *)new AAutosaveWaitState(); }
TObject *AAutosaveWaitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAutosaveWaitState(); }
void AAutosaveWaitState::InitialiseClass() {}
void AAutosaveWaitState::DeinitialiseClass() {}
TClass AAutosaveWaitState::ms_oClass("AAutosaveWaitState", &AGameState::ms_oClass, AAutosaveWaitState::CreateTObject, AAutosaveWaitState::CreateTObjectInPlace,
                       AAutosaveWaitState::InitialiseClass, AAutosaveWaitState::DeinitialiseClass, 0,
                       sizeof(AAutosaveWaitState), 4);

AAutosaveWaitState::AAutosaveWaitState()
    : m_iOldMask(0)
{
}

AAutosaveWaitState::~AAutosaveWaitState() {}

TBOOL AAutosaveWaitState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (AAutosaveManager::GetSingleton()->m_eState == 0)
        return TTRUE;
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AAutosaveWaitState::OnInsertion()
{
    m_oText.SetGroups(0x40);
    m_oText.SetTextStyle(&AGUIManager::ms_pSingleton->m_pData->m_oDefaultText);
    m_oText.SetText(T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_Autosaving));
    m_oText.Show();
    AGameState::OnInsertion();
}

void AAutosaveWaitState::OnRemoval()
{
    m_oText.RemoveSelf();
    AGameState::OnRemoval();
}

void AAutosaveWaitState::OnActivate()
{
    m_iOldMask = g_iRenderMask;
    SetRenderMask(0x40);
    TSingleton<AMenuBackground>::ms_pSingleton->ShowForState(MENU_AutosaveWait);
    TSingleton<AMenuBackground>::ms_pSingleton->Show();
    g_pGUI->GetRootElement()->AddChildTail(&m_oText);
    AGameState::OnActivate();
}

void AAutosaveWaitState::OnDeactivate()
{
    SetRenderMask(m_iOldMask);
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
    m_oText.RemoveSelf();
    AGameState::OnDeactivate();
}
