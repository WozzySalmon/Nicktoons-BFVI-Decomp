// Unit 0x7F057188-0x7F057594: ANewGameMenuState, which picks the slot for a new game.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/SaveGameMenuStates.h"
#include "game/TUnk7F0A7C60.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"
#include "game/PoolBlocks.h"


TClass *ANewGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ANewGameMenuState::CreateTObject() { return (TObject *)new ANewGameMenuState(); }
TObject *ANewGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANewGameMenuState(); }
void ANewGameMenuState::InitialiseClass() {}
void ANewGameMenuState::DeinitialiseClass() {}
TClass ANewGameMenuState::ms_oClass("ANewGameMenuState", &ABaseMenuState::ms_oClass, ANewGameMenuState::CreateTObject, ANewGameMenuState::CreateTObjectInPlace,
                       ANewGameMenuState::InitialiseClass, ANewGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANewGameMenuState), 4);

ANewGameMenuState::ANewGameMenuState()
    : m_pFile(TNULL)
{
}

ANewGameMenuState::~ANewGameMenuState() {}

void ANewGameMenuState::OnInsertion()
{
    TINT iFirstFree = -1;
    m_oUnk2C.Unk7F06BA6C(T2Locale::ms_pSingleton->GetString(0x47), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    for (TINT i = 0; i < 3; i++) {
        TUnk7F0A7C28Record &rSlot = m_pFile->m_pUnkC->GetSlot(i);
        m_oUnk2C.Unk7F06BCA4(i + 1, &rSlot, T2Locale::ms_pSingleton->GetString(0x6b), TTRUE);
        if (rSlot.m_iUnk0 == 0 && iFirstFree == -1)
            iFirstFree = i;
    }
    if (iFirstFree == -1)
        iFirstFree = 0;
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(iFirstFree);
    ABaseMenuState::OnInsertion();
}

void ANewGameMenuState::Unk7F057360(TINT a_iSlot)
{
    if (m_pFile->m_pUnkC->GetSlot(a_iSlot).m_iUnk0) {
        AConfirmSaveGameMenuState *pMenu = new (g_apPoolBlocks[0]) AConfirmSaveGameMenuState();
        pMenu->SetSlot(m_pFile, a_iSlot, TTRUE);
        pMenu->Unk7F050CE4(0x23);
    } else {
        AConfirmSaveGameMenuState *pMenu = new (g_apPoolBlocks[0]) AConfirmSaveGameMenuState();
        pMenu->SetSlot(m_pFile, a_iSlot, TFALSE);
        pMenu->Unk7F050CE4(0x23);
    }
}

void ANewGameMenuState::OnRemoval()
{
    if (m_iUnk159C >= 0 && m_iUnk159C < 3) {
        Unk7F057360(m_iUnk159C);
    } else {
        delete m_pFile;
        if (!AAutosaveManager::GetSingleton()->IsUnk35C())
            Unk7F044DEC();
    }
    ABaseMenuState::OnRemoval();
}

void ANewGameMenuState::SetFile(TUnk7F0A7C60 *a_pFile)
{
    m_pFile = a_pFile;
}
