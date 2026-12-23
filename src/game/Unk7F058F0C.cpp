// Unit 0x7F058F0C-0x7F059390: APreLoadGameMenuState, which reads the save file before a game is loaded.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AFrontEndSaveStates.h"
#include "game/ANoUsedSlotsMenuState.h"
#include "game/SaveGameMenuStates.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnkStateMgr.h"

extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

TClass *APreLoadGameMenuState::GetClass() const { return &ms_oClass; }
TObject *APreLoadGameMenuState::CreateTObject() { return (TObject *)new APreLoadGameMenuState(); }
TObject *APreLoadGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APreLoadGameMenuState(); }
void APreLoadGameMenuState::InitialiseClass() {}
void APreLoadGameMenuState::DeinitialiseClass() {}
TClass APreLoadGameMenuState::ms_oClass("APreLoadGameMenuState", &ABaseMenuState::ms_oClass, APreLoadGameMenuState::CreateTObject, APreLoadGameMenuState::CreateTObjectInPlace,
                       APreLoadGameMenuState::InitialiseClass, APreLoadGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(APreLoadGameMenuState), 4);

APreLoadGameMenuState::APreLoadGameMenuState()
    : m_iState(0), m_pFile(TNULL)
{
}

APreLoadGameMenuState::~APreLoadGameMenuState() {}

TBOOL APreLoadGameMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 1: {
        m_iState = 2;
        AFrontEndLoadGameLoad *pLoad = new AFrontEndLoadGameLoad(this, m_pFile);
        pLoad->Unk22();
        lbl_801351C8->fn_7F0460C0(pLoad);
        break;
    }
    case 3:
    case 4:
    case 5:
        return TTRUE;
    }
    return TFALSE;
}

void APreLoadGameMenuState::Unk7F059098()
{
    delete m_pFile;
    m_pFile = TNULL;
}

void APreLoadGameMenuState::OnInsertion()
{
    m_iState = 1;
    m_pFile = new TUnk7F0A7C60();
    m_oUnk2C.Hide();
    GetUnk290().Hide();
    ABaseMenuState::OnInsertion();
}

void APreLoadGameMenuState::OnRemoval()
{
    switch (m_iState) {
    case 3: {
        ALoadGameMenuState *pMenu = new (lbl_801361A0) ALoadGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Unk7F050CE4(0x1);
        break;
    }
    case 4: {
        ANoUsedSlotsMenuState *pMenu = new (lbl_801361A0) ANoUsedSlotsMenuState();
        pMenu->Unk7F050CE4(0x2b);
        Unk7F059098();
        break;
    }
    default:
        Unk7F059098();
        Unk7F044DEC();
        break;
    }
    m_oUnk2C.Show();
    GetUnk290().Show();
    ABaseMenuState::OnRemoval();
}

void APreLoadGameMenuState::Unk7F059228(TBOOL a_bResult)
{
    if (a_bResult) {
        TBOOL bUsed = TFALSE;
        for (TINT i = 0; i < 3; i++) {
            if (m_pFile->m_pUnkC->GetSlot(i).m_iUnk0) {
                bUsed = TTRUE;
                break;
            }
        }
        if (bUsed)
            m_iState = 3;
        else
            m_iState = 4;
    } else {
        m_iState = 5;
    }
}
