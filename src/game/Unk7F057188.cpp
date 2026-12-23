// Unit 0x7F057188-0x7F057594: ANewGameMenuState, which picks the slot for a new game.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/SaveGameMenuStates.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk7F0ADD3C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");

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
    m_oUnk2C.Unk7F06BA6C(lbl_80135774->Unk7F18ECE0(0x47), &lbl_80135224->m_pUnk58->m_aUnk34);
    for (TINT i = 0; i < 3; i++) {
        TUnk7F0A7C28Record &rSlot = m_pFile->m_pUnkC->GetSlot(i);
        m_oUnk2C.Unk7F06BCA4(i + 1, &rSlot, lbl_80135774->Unk7F18ECE0(0x6b), TTRUE);
        if (rSlot.m_iUnk0 == 0 && iFirstFree == -1)
            iFirstFree = i;
    }
    if (iFirstFree == -1)
        iFirstFree = 0;
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(iFirstFree);
    ABaseMenuState::OnInsertion();
}

void ANewGameMenuState::Unk7F057360(TINT a_iSlot)
{
    if (m_pFile->m_pUnkC->GetSlot(a_iSlot).m_iUnk0) {
        AConfirmSaveGameMenuState *pMenu = new (lbl_801361A0) AConfirmSaveGameMenuState();
        pMenu->SetSlot(m_pFile, a_iSlot, TTRUE);
        pMenu->Unk7F050CE4(0x23);
    } else {
        AConfirmSaveGameMenuState *pMenu = new (lbl_801361A0) AConfirmSaveGameMenuState();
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
        if (!lbl_801354F0->IsUnk35C())
            Unk7F044DEC();
    }
    ABaseMenuState::OnRemoval();
}

void ANewGameMenuState::SetFile(TUnk7F0A7C60 *a_pFile)
{
    m_pFile = a_pFile;
}
