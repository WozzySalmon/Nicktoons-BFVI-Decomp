// Registers class AEndLevelWaitState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AEndLevelWaitState.h"
#include "game/AGameState.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F06FFA8.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk80135760.h"
#include "game/ATerrainInterface.h"

TCHAR *String8Copy(TCHAR *a_szDst, const TCHAR *a_szSrc, TINT a_iSize) __asm__("String8Copy__14TStringManagerPcPCci");

extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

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
    m_bQuiet = 0;
}

void TUnk7F03DBF8::Set(const TCHAR *a_szName, TBOOL a_bQuiet)
{
    String8Copy(m_szName, a_szName, 0x40);
    m_bQuiet = a_bQuiet;
}

TUnk7F03DC3C::TUnk7F03DC3C()
{
    m_pEvent = TNULL;
    m_bQuiet = 0;
}

void TUnk7F03DC3C::Set(TUnk7F086C1C::Event *a_pEvent, TBOOL a_bQuiet)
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
    Unk7F18C6E4(0x80);
    lbl_80135760->GetRootElement()->AddChildTail(&m_oUnk2C);
    AGameState::OnActivate();
    lbl_801351E8->Unk7F051010(0x41);
    lbl_801351E8->Unk7F050EAC();
}

void AEndLevelWaitState::OnDeactivate()
{
    Unk7F18C6E4(m_iUnk3FC);
    lbl_801351E8->Unk7F050E54();
    m_oUnk2C.RemoveSelf();
    AGameState::OnDeactivate();
}

void AEndLevelWaitState::OnRemoval()
{
    TUnk7F086C1C *pUnk = lbl_801352C8;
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

void AEndLevelWaitState::SetEvent(TUnk7F086C1C::Event *a_pEvent)
{
    m_pEvent = a_pEvent;
}

void AEndLevelWaitState::SetLevel(const TCHAR *a_szName, TBOOL a_bQuiet)
{
    m_oUnk3B0.Set(a_szName, a_bQuiet);
}

void AEndLevelWaitState::SetNextLevel(TUnk7F086C1C::Event *a_pEvent, TBOOL a_bQuiet)
{
    m_oUnk3F4.Set(a_pEvent, a_bQuiet);
}
