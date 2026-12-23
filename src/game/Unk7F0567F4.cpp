// Unit 0x7F0567F4-0x7F056D40: ACreateSaveGameMenuState, which makes a new save file.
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

TClass *ACreateSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ACreateSaveGameMenuState::CreateTObject() { return (TObject *)new ACreateSaveGameMenuState(); }
TObject *ACreateSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACreateSaveGameMenuState(); }
void ACreateSaveGameMenuState::InitialiseClass() {}
void ACreateSaveGameMenuState::DeinitialiseClass() {}
TClass ACreateSaveGameMenuState::ms_oClass("ACreateSaveGameMenuState", &ABaseMenuState::ms_oClass, ACreateSaveGameMenuState::CreateTObject, ACreateSaveGameMenuState::CreateTObjectInPlace,
                       ACreateSaveGameMenuState::InitialiseClass, ACreateSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACreateSaveGameMenuState), 4);

ACreateSaveGameMenuState::ACreateSaveGameMenuState()
    : m_pFile(TNULL), m_iState(0), m_iResult(0)
{
}

ACreateSaveGameMenuState::~ACreateSaveGameMenuState()
{
    delete m_pFile;
}

TBOOL ACreateSaveGameMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 1: {
        m_iState = 2;
        Unk7F0569BC();
        Unk7F056AB0();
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

// Starts a new game in the first slot.
void ACreateSaveGameMenuState::Unk7F0569BC()
{
    TUnk7F0A7C28Record &rSlot = m_pFile->m_pUnkC->GetSlot(0);
    rSlot.m_oUnk4.Unk7F0A7AB4();
    rSlot.m_iUnk0 = 1;
    lbl_801352C8->Unk7F08A550(0, &rSlot.m_oUnk4, 1, 0);
    // The file in memory becomes this one, but keeps its settings.
    TUnk7F0A7F4C oSettings = lbl_800AD55C.m_pUnk28->m_pUnkC->m_oUnk420;
    lbl_800AD55C.m_pUnk28->Unk7F0A7F20(m_pFile);
    lbl_800AD55C.m_pUnk28->m_pUnkC->m_oUnk420 = oSettings;
    TUtil::MemCopy(lbl_800AD55C.m_pUnk2C, &rSlot.m_oUnk4, sizeof(TUnk7F0A7A5C));
    lbl_800AD55C.Unk7F004F50(0);
}

void ACreateSaveGameMenuState::Unk7F056AB0()
{
    delete m_pFile;
    m_pFile = TNULL;
}

void ACreateSaveGameMenuState::OnInsertion()
{
    m_iState = 1;
    m_oUnk2C.Hide();
    GetUnk290().Hide();
    ABaseMenuState::OnInsertion();
}

void ACreateSaveGameMenuState::OnRemoval()
{
    switch (m_iResult) {
    case 0:
        if (!lbl_801354F0->IsUnk35C())
            Unk7F044DEC();
        break;
    case 2: {
        ANewGameRestartMenuState *pMenu = new (lbl_801361A0) ANewGameRestartMenuState();
        pMenu->Unk7F050CE4(0x26);
        break;
    }
    default:
        if (!lbl_801354F0->IsUnk35C())
            lbl_801352C8->Unk7F0894AC(TString8("A1L1-001"), 0);
        break;
    }
    m_oUnk2C.Show();
    GetUnk290().Show();
    ABaseMenuState::OnRemoval();
}

void ACreateSaveGameMenuState::SetFile(TUnk7F0A7C60 *a_pFile)
{
    m_pFile = a_pFile;
}
