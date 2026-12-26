// Unit 0x7F043F4C-0x7F044260: ATerrainLoadingStallState, shown while the game
// waits for the terrain to load.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AGameState.h"
#include "game/AMenuBackground.h"
#include "game/ALoadingText.h"
#include "toshi/T2GUI.h"
#include "game/ATerrainInterface.h"
#include "game/ATerrainLoadingStallState.h"
#include "game/AMenuIDs.h"


TClass *ATerrainLoadingStallState::GetClass() const { return &ms_oClass; }
TObject *ATerrainLoadingStallState::CreateTObject() { return (TObject *)new ATerrainLoadingStallState(); }
TObject *ATerrainLoadingStallState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATerrainLoadingStallState(); }
void ATerrainLoadingStallState::InitialiseClass() {}
void ATerrainLoadingStallState::DeinitialiseClass() {}
TClass ATerrainLoadingStallState::ms_oClass("ATerrainLoadingStallState", &AGameState::ms_oClass, ATerrainLoadingStallState::CreateTObject, ATerrainLoadingStallState::CreateTObjectInPlace,
                       ATerrainLoadingStallState::InitialiseClass, ATerrainLoadingStallState::DeinitialiseClass, 0x10000,
                       sizeof(ATerrainLoadingStallState), 4);

TFLOAT ATerrainLoadingStallState::UnkStripped() { return -1.0f; }

ATerrainLoadingStallState::ATerrainLoadingStallState()
    : m_iOldMask(0)
{
    m_oText.SetGroups(0x80);
}

ATerrainLoadingStallState::~ATerrainLoadingStallState() {}

void ATerrainLoadingStallState::OnActivate()
{
    m_iOldMask = g_iRenderMask;
    SetRenderMask(0x80);
    TSingleton<AMenuBackground>::ms_pSingleton->ShowForState(MENU_Loading);
    TSingleton<AMenuBackground>::ms_pSingleton->Show();
    g_pGUI->GetRootElement()->AddChildTail(&m_oText);
    AGameState::OnActivate();
}

void ATerrainLoadingStallState::OnDeactivate()
{
    SetRenderMask(m_iOldMask);
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
    m_oText.RemoveSelf();
    AGameState::OnDeactivate();
}

TBOOL ATerrainLoadingStallState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (ATerrainInterface::ms_pSingleton->IsLoaded())
        return TTRUE;
    return AGameState::OnUpdate(a_fDeltaTime);
}
