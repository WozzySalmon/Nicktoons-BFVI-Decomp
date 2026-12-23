// Unit 0x7F057EDC-0x7F058590: APreNewGameMenuState, which reads the save file before a new game.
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
#include "game/AAutosaveManager.h"
#include "game/TUnkStateMgr.h"
#include "game/PoolBlocks.h"

extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");

TClass *APreNewGameMenuState::GetClass() const { return &ms_oClass; }
TObject *APreNewGameMenuState::CreateTObject() { return (TObject *)new APreNewGameMenuState(); }
TObject *APreNewGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APreNewGameMenuState(); }
void APreNewGameMenuState::InitialiseClass() {}
void APreNewGameMenuState::DeinitialiseClass() {}
TClass APreNewGameMenuState::ms_oClass("APreNewGameMenuState", &ABaseMenuState::ms_oClass, APreNewGameMenuState::CreateTObject, APreNewGameMenuState::CreateTObjectInPlace,
                       APreNewGameMenuState::InitialiseClass, APreNewGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(APreNewGameMenuState), 4);

APreNewGameMenuState::APreNewGameMenuState()
    : m_iState(0), m_pFile(TNULL)
{
}

APreNewGameMenuState::~APreNewGameMenuState() {}

TBOOL APreNewGameMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iState == 1) {
        m_iState = 2;
        AFrontEndNewGameLoad *pLoad = new AFrontEndNewGameLoad(this, m_pFile);
        if (AAutosaveManager::GetSingleton()->IsUnk35C())
            pLoad->Unk25();
        else
            pLoad->Unk23();
        lbl_801351C8->fn_7F0460C0(pLoad);
        return TFALSE;
    }
    return TTRUE;
}

void APreNewGameMenuState::Unk7F058090(TINT a_iResult)
{
    switch (a_iResult) {
    case 1:
        SetState(5);
        break;
    case -2:
        SetState(3);
        break;
    case -8:
        SetState(4);
        break;
    case -6:
        SetState(7);
        break;
    default:
        SetState(6);
        break;
    }
}

void APreNewGameMenuState::Unk7F05810C()
{
    delete m_pFile;
    m_pFile = TNULL;
}

void APreNewGameMenuState::SetState(TINT a_iState)
{
    m_iState = a_iState;
}

void APreNewGameMenuState::OnInsertion()
{
    m_iState = 1;
    m_pFile = new TUnk7F0A7C60();
    m_oUnk2C.Hide();
    m_oUnk290.Hide();
    ABaseMenuState::OnInsertion();
}

// Puts the current game in the first slot and copies the settings.
void APreNewGameMenuState::Unk7F0581CC()
{
    lbl_800AD55C.Unk7F004F50(0);
    TUnk7F0A7C28Record &rSlot = m_pFile->m_pUnkC->GetSlot(0);
    rSlot.m_iUnk0 = 1;
    TUtil::MemCopy(&rSlot.m_oUnk4, lbl_800AD55C.m_pUnk2C, sizeof(TUnk7F0A7A5C));
    m_pFile->m_pUnkC->m_oUnk420 = lbl_800AD55C.m_pUnk28->m_pUnkC->m_oUnk420;
}

void APreNewGameMenuState::OnRemoval()
{
    switch (m_iState) {
    case 5: {
        ANewGameMenuState *pMenu = new (g_apPoolBlocks[0]) ANewGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Unk7F050CE4(0x1f);
        break;
    }
    case 3: {
        if (AAutosaveManager::GetSingleton()->IsUnk35C())
            Unk7F0581CC();
        AConfirmCreateSaveGameMenuState *pMenu = new (g_apPoolBlocks[0]) AConfirmCreateSaveGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Unk7F050CE4(0x21);
        break;
    }
    case 4: {
        if (AAutosaveManager::GetSingleton()->IsUnk35C())
            Unk7F0581CC();
        ACreateSaveGameMenuState *pMenu = new (g_apPoolBlocks[0]) ACreateSaveGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Unk7F050CE4(0x24);
        break;
    }
    case 6:
        Unk7F05810C();
        if (!AAutosaveManager::GetSingleton()->IsUnk35C()) {
            lbl_800AD55C.Unk7F004F50(0);
            lbl_800AD55C.m_pUnk2C->Unk7F0A7AB4();
            TUnk7F0A7C28Record &rSlot = lbl_800AD55C.m_pUnk28->m_pUnkC->GetSlot(0);
            rSlot.m_oUnk4.Unk7F0A7AB4();
            rSlot.m_iUnk0 = 1;
            lbl_801352C8->Unk7F0894AC(TString8("A1L1-001"), 0);
        }
        break;
    case 7:
        Unk7F05810C();
        if (!AAutosaveManager::GetSingleton()->IsUnk35C())
            Unk7F044DEC();
        break;
    }
    m_oUnk2C.Show();
    m_oUnk290.Show();
    ABaseMenuState::OnRemoval();
}
