// Unit 0x7F055C9C-0x7F055FDC: ABonus2MenuState, the second bonus level menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/AApplication.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "game/AGUIManager.h"

class ABonus2MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonus2MenuState();
    virtual ~ABonus2MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");

TClass *ABonus2MenuState::GetClass() const { return &ms_oClass; }
TObject *ABonus2MenuState::CreateTObject() { return (TObject *)new ABonus2MenuState(); }
TObject *ABonus2MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABonus2MenuState(); }
void ABonus2MenuState::InitialiseClass() {}
void ABonus2MenuState::DeinitialiseClass() {}
TClass ABonus2MenuState::ms_oClass("ABonus2MenuState", &ABaseMenuState::ms_oClass, ABonus2MenuState::CreateTObject, ABonus2MenuState::CreateTObjectInPlace,
                       ABonus2MenuState::InitialiseClass, ABonus2MenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABonus2MenuState), 4);

ABonus2MenuState::ABonus2MenuState() {}

ABonus2MenuState::~ABonus2MenuState() {}

void ABonus2MenuState::OnInsertion()
{
    m_oMenu.AddText(TS16_LITERAL("\000B\000o\000n\000u\000s\000 \000S\000e\000l\000e\000c\000t\000i\000o\000n\000 \000B\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oMenu.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\0009\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ABonus2MenuState::OnRemoval()
{
    if (m_iChosen != -1)
        g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex).m_iUsed = 1;
    switch (m_iChosen) {
    case 0:
        lbl_801352C8->SetRequiredDone(TString8("BON9"));
        lbl_801352C8->DoEvent(TString8("BON9-001"), 0);
        break;
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
