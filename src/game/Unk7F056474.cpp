// Unit 0x7F056474-0x7F0567F4: AConfirmSaveGameMenuState, which asks before saving to a slot.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/SaveGameMenuStates.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"
#include "game/PoolBlocks.h"


TClass *AConfirmSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *AConfirmSaveGameMenuState::CreateTObject() { return (TObject *)new AConfirmSaveGameMenuState(); }
TObject *AConfirmSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmSaveGameMenuState(); }
void AConfirmSaveGameMenuState::InitialiseClass() {}
void AConfirmSaveGameMenuState::DeinitialiseClass() {}
TClass AConfirmSaveGameMenuState::ms_oClass("AConfirmSaveGameMenuState", &ABaseMenuState::ms_oClass, AConfirmSaveGameMenuState::CreateTObject, AConfirmSaveGameMenuState::CreateTObjectInPlace,
                       AConfirmSaveGameMenuState::InitialiseClass, AConfirmSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmSaveGameMenuState), 4);

AConfirmSaveGameMenuState::AConfirmSaveGameMenuState()
    : m_pFile(TNULL), m_iSlot(-1), m_bUsed(TFALSE)
{
}

AConfirmSaveGameMenuState::~AConfirmSaveGameMenuState() {}

void AConfirmSaveGameMenuState::OnInsertion()
{
    const void *pTitle = T2Locale::ms_pSingleton->GetString(m_bUsed ? 0x1e9 : 0x1e8);
    const void *pYes = T2Locale::ms_pSingleton->GetString(0x31);
    const void *pNo = T2Locale::ms_pSingleton->GetString(0x32);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pYes, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(pNo, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmSaveGameMenuState::OnRemoval()
{
    if (m_iUnk159C == 0) {
        ANewGameSaveMenuState *pMenu = new (g_apPoolBlocks[0]) ANewGameSaveMenuState();
        pMenu->SetSlot(m_pFile, m_iSlot);
        pMenu->Unk7F050CE4(0x25);
    } else {
        ANewGameMenuState *pMenu = new (g_apPoolBlocks[0]) ANewGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Unk7F050CE4(0x1f);
    }
    ABaseMenuState::OnRemoval();
}

void AConfirmSaveGameMenuState::SetSlot(TUnk7F0A7C60 *a_pFile, TINT a_iSlot, TBOOL a_bUsed)
{
    m_pFile = a_pFile;
    m_iSlot = a_iSlot;
    m_bUsed = a_bUsed;
}
