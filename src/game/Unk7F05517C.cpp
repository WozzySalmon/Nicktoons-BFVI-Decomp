// Original code for class AArtistMenuState: the TClass object, GetClass,
// the functions the TClass is built from, the destructor and the menu
// insertion/removal handlers.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk80135224.h"
#include "game/PoolBlocks.h"


class AArtistMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AArtistMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();

    AArtistMenuState() __asm__("fn_7F0551EC");
};

class AAct1MenuState : public ABaseMenuState {
public:
    AAct1MenuState() __asm__("__14AAct1MenuState");
};

class AAct2MenuState : public ABaseMenuState {
public:
    AAct2MenuState() __asm__("__14AAct2MenuState");
};

class AAct3MenuState : public ABaseMenuState {
public:
    AAct3MenuState() __asm__("__14AAct3MenuState");
};

class ABonus1MenuState : public ABaseMenuState {
public:
    ABonus1MenuState() __asm__("__16ABonus1MenuState");
};

class ABonus2MenuState : public ABaseMenuState {
public:
    ABonus2MenuState() __asm__("__16ABonus2MenuState");
};

TClass *AArtistMenuState::GetClass() const { return &ms_oClass; }
TObject *AArtistMenuState::CreateTObject() { return (TObject *)new AArtistMenuState(); }
TObject *AArtistMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AArtistMenuState(); }
void AArtistMenuState::InitialiseClass() {}
void AArtistMenuState::DeinitialiseClass() {}
TClass AArtistMenuState::ms_oClass("AArtistMenuState", &ABaseMenuState::ms_oClass, AArtistMenuState::CreateTObject, AArtistMenuState::CreateTObjectInPlace,
                       AArtistMenuState::InitialiseClass, AArtistMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AArtistMenuState), 4);

AArtistMenuState::AArtistMenuState() {}

AArtistMenuState::~AArtistMenuState() {}

void AArtistMenuState::OnInsertion()
{
    m_oUnk2C.AddText(TS16_LITERAL("\000L\000e\000v\000e\000l\000 \000S\000e\000l\000e\000c\000t\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddButton(TS16_LITERAL("\000A\000c\000t\000 \0001\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000A\000c\000t\000 \0002\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000A\000c\000t\000 \0003\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\000 \0001\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\000 \0002\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AArtistMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        TINT iId = 0x2e;
        if (Unk7F045174() == 0x16)
            iId = 0x17;
        AAct1MenuState *pState = new (g_apPoolBlocks[0]) AAct1MenuState();
        pState->Unk7F050CE4(iId);
        break;
    }
    case 1: {
        TINT iId = 0x2f;
        if (Unk7F045174() == 0x16)
            iId = 0x18;
        AAct2MenuState *pState = new (g_apPoolBlocks[0]) AAct2MenuState();
        pState->Unk7F050CE4(iId);
        break;
    }
    case 2: {
        TINT iId = 0x30;
        if (Unk7F045174() == 0x16)
            iId = 0x19;
        AAct3MenuState *pState = new (g_apPoolBlocks[0]) AAct3MenuState();
        pState->Unk7F050CE4(iId);
        break;
    }
    case 3: {
        TINT iId = 0x31;
        if (Unk7F045174() == 0x16)
            iId = 0x1a;
        ABonus1MenuState *pState = new (g_apPoolBlocks[0]) ABonus1MenuState();
        pState->Unk7F050CE4(iId);
        break;
    }
    case 4: {
        TINT iId = 0x32;
        if (Unk7F045174() == 0x16)
            iId = 0x1b;
        ABonus2MenuState *pState = new (g_apPoolBlocks[0]) ABonus2MenuState();
        pState->Unk7F050CE4(iId);
        break;
    }
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
