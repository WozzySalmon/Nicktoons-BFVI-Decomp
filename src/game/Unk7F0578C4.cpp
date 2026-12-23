// Unit 0x7F0578C4-0x7F057EDC: ANewGameSaveMenuState, which saves a new game to a slot.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TUtil.h"
#include "game/AFrontEndSaveStates.h"
#include "game/SaveGameMenuStates.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk7F0ADD3C.h"
#include "game/TUnkStateMgr.h"

extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");

TClass *ANewGameSaveMenuState::GetClass() const { return &ms_oClass; }
TObject *ANewGameSaveMenuState::CreateTObject() { return (TObject *)new ANewGameSaveMenuState(); }
TObject *ANewGameSaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANewGameSaveMenuState(); }
void ANewGameSaveMenuState::InitialiseClass() {}
void ANewGameSaveMenuState::DeinitialiseClass() {}
TClass ANewGameSaveMenuState::ms_oClass("ANewGameSaveMenuState", &ABaseMenuState::ms_oClass, ANewGameSaveMenuState::CreateTObject, ANewGameSaveMenuState::CreateTObjectInPlace,
                       ANewGameSaveMenuState::InitialiseClass, ANewGameSaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANewGameSaveMenuState), 4);

ANewGameSaveMenuState::ANewGameSaveMenuState()
    : m_pFile(TNULL), m_iSlot(-1), m_iState(0), m_iResult(0), m_bWasUsed(TFALSE)
{
}

ANewGameSaveMenuState::~ANewGameSaveMenuState() {}

// Puts the current game in the picked slot and copies the settings.
void ANewGameSaveMenuState::Unk7F0579BC()
{
    TUnk7F0A7C28Record &rSlot = m_pFile->m_pUnkC->GetSlot(m_iSlot);
    rSlot.m_iUnk0 = 1;
    TUtil::MemCopy(&rSlot.m_oUnk4, lbl_800AD55C.m_pUnk2C, sizeof(TUnk7F0A7A5C));
    m_pFile->m_pUnkC->m_oUnk420 = lbl_800AD55C.m_pUnk28->m_pUnkC->m_oUnk420;
}

TBOOL ANewGameSaveMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 1: {
        m_iState = 2;
        if (lbl_801354F0->IsUnk35C()) {
            Unk7F0579BC();
        } else {
            m_pFile->m_pUnkC->GetSlot(m_iSlot).m_oUnk4.Unk7F0A7AB4();
            m_bWasUsed = m_pFile->m_pUnkC->GetSlot(m_iSlot).m_iUnk0;
            m_pFile->m_pUnkC->GetSlot(m_iSlot).m_iUnk0 = 1;
            lbl_801352C8->Unk7F08A550(0, &m_pFile->m_pUnkC->GetSlot(m_iSlot).m_oUnk4, 1, 0);
        }
        // The file in memory becomes this one, but keeps its settings.
        TUnk7F0A7F4C oSettings = lbl_800AD55C.m_pUnk28->m_pUnkC->m_oUnk420;
        lbl_800AD55C.m_pUnk28->Unk7F0A7F20(m_pFile);
        lbl_800AD55C.m_pUnk28->m_pUnkC->m_oUnk420 = oSettings;
        TUtil::MemCopy(lbl_800AD55C.m_pUnk2C, &m_pFile->m_pUnkC->GetSlot(m_iSlot).m_oUnk4, sizeof(TUnk7F0A7A5C));
        lbl_800AD55C.Unk7F004F50(m_iSlot);
        AFrontEndNewGameSave *pSave = new AFrontEndNewGameSave(&m_iResult, (TUnk7F240314 *)lbl_800AD55C.m_pUnk28);
        pSave->Unk24();
        lbl_801351C8->fn_7F0460C0(pSave);
        break;
    }
    case 2:
        return TTRUE;
    }
    return TFALSE;
}

void ANewGameSaveMenuState::OnInsertion()
{
    m_iState = 1;
    m_oUnk2C.Hide();
    GetUnk290().Hide();
    ABaseMenuState::OnInsertion();
}

void ANewGameSaveMenuState::OnRemoval()
{
    switch (m_iResult) {
    case 0: {
        m_pFile->m_pUnkC->GetSlot(m_iSlot).m_iUnk0 = m_bWasUsed;
        ANewGameMenuState *pMenu = new (lbl_801361A0) ANewGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Unk7F050CE4(0x1f);
        break;
    }
    case 2: {
        delete m_pFile;
        ANewGameRestartMenuState *pMenu = new (lbl_801361A0) ANewGameRestartMenuState();
        pMenu->Unk7F050CE4(0x26);
        break;
    }
    default:
        delete m_pFile;
        if (!lbl_801354F0->IsUnk35C())
            lbl_801352C8->Unk7F0894AC(TString8("A1L1-001"), 0);
        break;
    }
    m_oUnk2C.Show();
    GetUnk290().Show();
    ABaseMenuState::OnRemoval();
}

void ANewGameSaveMenuState::SetSlot(TUnk7F0A7C60 *a_pFile, TINT a_iSlot)
{
    m_pFile = a_pFile;
    m_iSlot = a_iSlot;
}
