// Unit 0x7F0541A0-0x7F0547A8: AAct1MenuState, the level menu of act 1.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ABaseMenuState.h"
#include "game/AApplication.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"

class AAct1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AAct1MenuState();
    virtual ~AAct1MenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    TBOOL CloseWithParent();
};

extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");

TClass *AAct1MenuState::GetClass() const { return &ms_oClass; }
TObject *AAct1MenuState::CreateTObject() { return (TObject *)new AAct1MenuState(); }
TObject *AAct1MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAct1MenuState(); }
void AAct1MenuState::InitialiseClass() {}
void AAct1MenuState::DeinitialiseClass() {}
TClass AAct1MenuState::ms_oClass("AAct1MenuState", &ABaseMenuState::ms_oClass, AAct1MenuState::CreateTObject, AAct1MenuState::CreateTObjectInPlace,
                       AAct1MenuState::InitialiseClass, AAct1MenuState::DeinitialiseClass, 0x10000,
                       sizeof(AAct1MenuState), 4);

AAct1MenuState::AAct1MenuState() {}

AAct1MenuState::~AAct1MenuState() {}

void AAct1MenuState::OnInsertion()
{
    m_oUnk2C.AddText(TS16_LITERAL("\000A\000c\000t\000 \0001\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddButton(TS16_LITERAL("\000A\0000\0001\000H\0000\0001\000:\000 \000H\000u\000b\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000A\0000\0001\000L\0000\0001\000:\000 \000S\000a\000n\000d\000b\000a\000r\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000A\0000\0001\000L\0000\0002\000:\000 \000C\000l\000i\000f\000f\000S\000h\000i\000p\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000A\0000\0001\000L\0000\0003\000:\000 \000S\000h\000o\000r\000e\000S\000u\000r\000v\000i\000v\000o\000r\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000A\0000\0001\000L\0000\0004\000:\000 \000C\000r\000a\000b\000T\000o\000w\000n\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000A\0000\0001\000L\0000\0005\000:\000 \000B\000o\000s\000s\000C\000a\000r\000a\000p\000a\000c\000e\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk3EC, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AAct1MenuState::OnRemoval()
{
    TBOOL bLeft = TFALSE;
    if (m_iUnk159C != -1)
        g_oTheApp.m_pUnk28->m_pUnkC->GetSlot(g_oTheApp.m_iIndex).m_iUnk0 = 1;
    switch (m_iUnk159C) {
    case 0:
        bLeft = CloseWithParent();
        lbl_801352C8->SetLevelDone(TString8("A1L2"));
        lbl_801352C8->DoEvent(TString8("HUB1-001"), 0);
        break;
    case 1:
        bLeft = CloseWithParent();
        lbl_801352C8->SetRequiredDone(TString8("A1L1"));
        lbl_801352C8->DoEvent(TString8("A1L1-001"), 0);
        break;
    case 2:
        bLeft = CloseWithParent();
        lbl_801352C8->SetRequiredDone(TString8("A1L2"));
        lbl_801352C8->DoEvent(TString8("A1L2-001"), 0);
        break;
    case 3:
        bLeft = CloseWithParent();
        lbl_801352C8->SetRequiredDone(TString8("A1L3"));
        lbl_801352C8->DoEvent(TString8("A1L3-001"), 0);
        break;
    case 4:
        bLeft = CloseWithParent();
        lbl_801352C8->SetRequiredDone(TString8("A1L4"));
        lbl_801352C8->DoEvent(TString8("A1L4-001"), 0);
        break;
    case 5:
        bLeft = CloseWithParent();
        lbl_801352C8->SetRequiredDone(TString8("A1L5"));
        lbl_801352C8->DoEvent(TString8("A1L5-001"), 0);
        break;
    default:
        GoBack();
        break;
    }
    if (!bLeft)
        ABaseMenuState::OnRemoval();
}

// Leaves this menu and the state below it when it was opened as state 0x17.
TBOOL AAct1MenuState::CloseWithParent()
{
    TBOOL bLeft = TFALSE;
    if (GetMenuID() == 0x17) {
        bLeft = TTRUE;
        ABaseMenuState::OnRemoval();
        AGameStateController::ms_pSingleton->PopCurrentState();
    }
    return bLeft;
}
