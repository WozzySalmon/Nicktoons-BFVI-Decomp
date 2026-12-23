// Unit 0x7F065944-0x7F065C84: AChangedMemCardConfirmSaveMenuState, asks before saving when the memory card has changed.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/SaveGameMenuStates.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"
#include "game/PoolBlocks.h"


TClass *AChangedMemCardConfirmSaveMenuState::GetClass() const { return &ms_oClass; }
TObject *AChangedMemCardConfirmSaveMenuState::CreateTObject() { return (TObject *)new AChangedMemCardConfirmSaveMenuState(); }
TObject *AChangedMemCardConfirmSaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AChangedMemCardConfirmSaveMenuState(); }
void AChangedMemCardConfirmSaveMenuState::InitialiseClass() {}
void AChangedMemCardConfirmSaveMenuState::DeinitialiseClass() {}
TClass AChangedMemCardConfirmSaveMenuState::ms_oClass("AChangedMemCardConfirmSaveMenuState", &ABaseMenuState::ms_oClass, AChangedMemCardConfirmSaveMenuState::CreateTObject, AChangedMemCardConfirmSaveMenuState::CreateTObjectInPlace,
                       AChangedMemCardConfirmSaveMenuState::InitialiseClass, AChangedMemCardConfirmSaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AChangedMemCardConfirmSaveMenuState), 4);

AChangedMemCardConfirmSaveMenuState::AChangedMemCardConfirmSaveMenuState() {}

AChangedMemCardConfirmSaveMenuState::~AChangedMemCardConfirmSaveMenuState() {}

void AChangedMemCardConfirmSaveMenuState::OnInsertion()
{
    const void *pTitle = T2Locale::ms_pSingleton->GetString(0x1f4);
    const void *pText1 = T2Locale::ms_pSingleton->GetString(0x31);
    const void *pText2 = T2Locale::ms_pSingleton->GetString(0x32);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pText1, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText2, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(1);
    ABaseMenuState::OnInsertion();
}

void AChangedMemCardConfirmSaveMenuState::OnRemoval()
{
    if (m_iUnk159C == 0) {
        APreNewGameMenuState *pMenu = new (g_apPoolBlocks[0]) APreNewGameMenuState();
        pMenu->Unk7F050CE4(0x20);
    } else {
        AInGameDisableAutosaveState *pMenu = new (g_apPoolBlocks[0]) AInGameDisableAutosaveState();
        if (AAutosaveManager::GetSingleton()->m_iUnk35C == 2)
            pMenu->m_iUnk15CC = 0;
        pMenu->Unk7F050CE4(0xa);
    }
    ABaseMenuState::OnRemoval();
}
