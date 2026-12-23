// Unit 0x7F05877C-0x7F058C0C: ALoadGameMenuState, which picks the game to load.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TUtil.h"
#include "game/SaveGameMenuStates.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F0683D0.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TClass *ALoadGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ALoadGameMenuState::CreateTObject() { return (TObject *)new ALoadGameMenuState(); }
TObject *ALoadGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ALoadGameMenuState(); }
void ALoadGameMenuState::InitialiseClass() {}
void ALoadGameMenuState::DeinitialiseClass() {}
TClass ALoadGameMenuState::ms_oClass("ALoadGameMenuState", &ABaseMenuState::ms_oClass, ALoadGameMenuState::CreateTObject, ALoadGameMenuState::CreateTObjectInPlace,
                       ALoadGameMenuState::InitialiseClass, ALoadGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ALoadGameMenuState), 4);

ALoadGameMenuState::ALoadGameMenuState()
    : m_pFile(TNULL)
{
}

ALoadGameMenuState::~ALoadGameMenuState() {}

void ALoadGameMenuState::OnInsertion()
{
    const void *pTitle = lbl_80135774->Unk7F18ECE0(0x38);
    lbl_80135774->Unk7F18ECE0(0x48); // not used
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk34);
    TINT iNumSlots = 3;
    for (TINT i = 0; i < iNumSlots; i++) {
        TUnk7F0A7C28Record &rSlot = m_pFile->m_pUnkC->GetSlot(i);
        TUnk7F0683D0 *pItem = m_oUnk2C.Unk7F06BCA4(i + 1, &rSlot, lbl_80135774->Unk7F18ECE0(0x6c), TFALSE);
        pItem->SetEnabled(rSlot.m_iUnk0);
    }
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void ALoadGameMenuState::SetFile(TUnk7F0A7C60 *a_pFile)
{
    m_pFile = a_pFile;
}

void ALoadGameMenuState::Unk7F05895C(TINT a_iSlot)
{
    // The file in memory becomes this one, but keeps its settings.
    TUnk7F0A7F4C oSettings = lbl_800AD55C.m_pUnk28->m_pUnkC->m_oUnk420;
    lbl_800AD55C.m_pUnk28->Unk7F0A7F20(m_pFile);
    lbl_800AD55C.m_pUnk28->m_pUnkC->m_oUnk420 = oSettings;
    TUtil::MemCopy(lbl_800AD55C.m_pUnk2C, &m_pFile->m_pUnkC->GetSlot(a_iSlot).m_oUnk4, sizeof(TUnk7F0A7A5C));
    lbl_800AD55C.Unk7F004F50(a_iSlot);
    Unk7F058A40();
    lbl_801352C8->Unk7F08A32C();
}

void ALoadGameMenuState::Unk7F058A40()
{
    delete m_pFile;
    m_pFile = TNULL;
}

void ALoadGameMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0:
        Unk7F05895C(0);
        break;
    case 1:
        Unk7F05895C(1);
        break;
    case 2:
        Unk7F05895C(2);
        break;
    default:
        Unk7F058A40();
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
