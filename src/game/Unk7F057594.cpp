// Unit 0x7F057594-0x7F0578C4: ANewGameRestartMenuState, shown when a new game could not be saved.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/SaveGameMenuStates.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"
#include "game/PoolBlocks.h"


TClass *ANewGameRestartMenuState::GetClass() const { return &ms_oClass; }
TObject *ANewGameRestartMenuState::CreateTObject() { return (TObject *)new ANewGameRestartMenuState(); }
TObject *ANewGameRestartMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANewGameRestartMenuState(); }
void ANewGameRestartMenuState::InitialiseClass() {}
void ANewGameRestartMenuState::DeinitialiseClass() {}
TClass ANewGameRestartMenuState::ms_oClass("ANewGameRestartMenuState", &ABaseMenuState::ms_oClass, ANewGameRestartMenuState::CreateTObject, ANewGameRestartMenuState::CreateTObjectInPlace,
                       ANewGameRestartMenuState::InitialiseClass, ANewGameRestartMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANewGameRestartMenuState), 4);

ANewGameRestartMenuState::ANewGameRestartMenuState() {}

ANewGameRestartMenuState::~ANewGameRestartMenuState() {}

void ANewGameRestartMenuState::OnInsertion()
{
    const void *pTitle = T2Locale::ms_pSingleton->GetString(0x1f5);
    const void *pRetry = T2Locale::ms_pSingleton->GetString(0x5f);
    const void *pLeave = T2Locale::ms_pSingleton->GetString(0x61);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pRetry, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(pLeave, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void ANewGameRestartMenuState::OnRemoval()
{
    if (m_iUnk159C == 0) {
        APreNewGameMenuState *pMenu = new (g_apPoolBlocks[0]) APreNewGameMenuState();
        pMenu->Unk7F050CE4(0x20);
    } else {
        if (!AAutosaveManager::GetSingleton()->IsUnk35C())
            Unk7F044DEC();
    }
    ABaseMenuState::OnRemoval();
}
