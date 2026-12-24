// Registers class AEndLevelWaitState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AEndLevelWaitState.h"
#include "game/AGameState.h"
#include "game/AMenuBackground.h"
#include "game/AGUIText.h"
#include "game/ALoadingText.h"
#include "game/AGameEventManager.h"
#include "game/T2GUI.h"
#include "game/ATerrainInterface.h"

TCHAR *String8Copy(TCHAR *a_szDst, const TCHAR *a_szSrc, TINT a_iSize) __asm__("String8Copy__14TStringManagerPcPCci");

extern AMenuBackground *lbl_801351E8 __asm__("lbl_801351E8");
extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");

TClass *AEndLevelWaitState::GetClass() const { return &ms_oClass; }
TObject *AEndLevelWaitState::CreateTObject() { return (TObject *)new AEndLevelWaitState(); }
TObject *AEndLevelWaitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEndLevelWaitState(); }
void AEndLevelWaitState::InitialiseClass() {}
void AEndLevelWaitState::DeinitialiseClass() {}
TClass AEndLevelWaitState::ms_oClass("AEndLevelWaitState", &AGameState::ms_oClass, AEndLevelWaitState::CreateTObject, AEndLevelWaitState::CreateTObjectInPlace,
                       AEndLevelWaitState::InitialiseClass, AEndLevelWaitState::DeinitialiseClass, 0x10000,
                       sizeof(AEndLevelWaitState), 4);

AEnterLevelAction::AEnterLevelAction()
{
    m_bQuiet = 0;
}

void AEnterLevelAction::Set(const TCHAR *a_szName, TBOOL a_bQuiet)
{
    String8Copy(m_szName, a_szName, 0x40);
    m_bQuiet = a_bQuiet;
}

ALoadNextLevelAction::ALoadNextLevelAction()
{
    m_pEvent = TNULL;
    m_bQuiet = 0;
}

void ALoadNextLevelAction::Set(AGameEventManager::Event *a_pEvent, TBOOL a_bQuiet)
{
    m_pEvent = a_pEvent;
    m_bQuiet = a_bQuiet;
}

TFLOAT AEndLevelWaitState::UnkStripped() { return -1.0f; }

AEndLevelWaitState::AEndLevelWaitState()
    : m_iAction(ACTION_None), m_pEvent(TNULL), m_iUnk3FC(0)
{
    m_oUnk2C.SetUnk50(0x80);
}

AEndLevelWaitState::~AEndLevelWaitState()
{
    m_oUnk2C.RemoveSelf();
}

void AEndLevelWaitState::OnActivate()
{
    m_iUnk3FC = lbl_80135764;
    SetRenderMask(0x80);
    lbl_80135760->GetRootElement()->AddChildTail(&m_oUnk2C);
    AGameState::OnActivate();
    lbl_801351E8->ShowForState(0x41);
    lbl_801351E8->Show();
}

void AEndLevelWaitState::OnDeactivate()
{
    SetRenderMask(m_iUnk3FC);
    lbl_801351E8->Hide();
    m_oUnk2C.RemoveSelf();
    AGameState::OnDeactivate();
}

void AEndLevelWaitState::OnRemoval()
{
    AGameEventManager *pUnk = lbl_801352C8;
    switch (m_iAction) {
    case ACTION_EndLevel:
        pUnk->EndLevel(m_pEvent);
        break;
    case ACTION_EnterLevel:
        pUnk->EnterLevel(m_oUnk3B0.m_szName, m_oUnk3B0.m_bQuiet);
        break;
    case ACTION_LoadNextLevel:
        pUnk->LoadNextLevel(m_oUnk3F4.m_pEvent, m_oUnk3F4.m_bQuiet);
        break;
    }
    AGameState::OnRemoval();
}

TBOOL AEndLevelWaitState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (lbl_801352EC->IsLoaded() != 0)
        return TTRUE;
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AEndLevelWaitState::SetAction(TINT a_iAction)
{
    m_iAction = a_iAction;
}

void AEndLevelWaitState::SetEvent(AGameEventManager::Event *a_pEvent)
{
    m_pEvent = a_pEvent;
}

void AEndLevelWaitState::SetLevel(const TCHAR *a_szName, TBOOL a_bQuiet)
{
    m_oUnk3B0.Set(a_szName, a_bQuiet);
}

void AEndLevelWaitState::SetNextLevel(AGameEventManager::Event *a_pEvent, TBOOL a_bQuiet)
{
    m_oUnk3F4.Set(a_pEvent, a_bQuiet);
}
