// Original code for class AArtistMenuState: the TClass object, GetClass,
// the functions the TClass is built from, the destructor and the menu
// insertion/removal handlers.
#include <new>
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"

struct TUnk7F05517CMenuData {
    TUINT8 m_aUnk00[0x34];
    TUINT8 m_aUnk34[0x10c - 0x34];
    TUINT8 m_aUnk10C[0x374 - 0x10c];
    TUINT8 m_aUnk374[0x3ec - 0x374];
    TUINT8 m_aUnk3EC[0x580 - 0x3ec];
    TUINT8 m_aUnk580[4];
};

struct TUnk7F05517CGlobal {
    TUINT8 m_aUnk00[0x58];
    TUnk7F05517CMenuData *m_pUnk58;
};

extern TUnk7F05517CGlobal *lbl_80135224 __asm__("lbl_80135224");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern const TWCHAR lbl_8004D1D0[] __asm__("lbl_8004D1D0");
extern const TWCHAR lbl_8004D1EC[] __asm__("lbl_8004D1EC");
extern const TWCHAR lbl_8004D1F8[] __asm__("lbl_8004D1F8");
extern const TWCHAR lbl_8004D204[] __asm__("lbl_8004D204");
extern const TWCHAR lbl_8004D210[] __asm__("lbl_8004D210");
extern const TWCHAR lbl_8004D220[] __asm__("lbl_8004D220");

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
    AAct1MenuState() __asm__("fn_7F054210");
};

class AAct2MenuState : public ABaseMenuState {
public:
    AAct2MenuState() __asm__("__14AAct2MenuState");
};

class AAct3MenuState : public ABaseMenuState {
public:
    AAct3MenuState() __asm__("fn_7F054D3C");
};

class ABonus1MenuState : public ABaseMenuState {
public:
    ABonus1MenuState() __asm__("fn_7F05569C");
};

class ABonus2MenuState : public ABaseMenuState {
public:
    ABonus2MenuState() __asm__("fn_7F055D0C");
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
    m_oUnk2C.Unk7F06BA6C(lbl_8004D1D0, &lbl_80135224->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(lbl_8004D1EC, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(lbl_8004D1F8, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(lbl_8004D204, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(lbl_8004D210, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(lbl_8004D220, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AArtistMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        TINT iId = 0x2e;
        if (Unk7F045174() == 0x16)
            iId = 0x17;
        AAct1MenuState *pState = new (lbl_801361A0) AAct1MenuState();
        pState->Unk7F050CE4(iId);
        break;
    }
    case 1: {
        TINT iId = 0x2f;
        if (Unk7F045174() == 0x16)
            iId = 0x18;
        AAct2MenuState *pState = new (lbl_801361A0) AAct2MenuState();
        pState->Unk7F050CE4(iId);
        break;
    }
    case 2: {
        TINT iId = 0x30;
        if (Unk7F045174() == 0x16)
            iId = 0x19;
        AAct3MenuState *pState = new (lbl_801361A0) AAct3MenuState();
        pState->Unk7F050CE4(iId);
        break;
    }
    case 3: {
        TINT iId = 0x31;
        if (Unk7F045174() == 0x16)
            iId = 0x1a;
        ABonus1MenuState *pState = new (lbl_801361A0) ABonus1MenuState();
        pState->Unk7F050CE4(iId);
        break;
    }
    case 4: {
        TINT iId = 0x32;
        if (Unk7F045174() == 0x16)
            iId = 0x1b;
        ABonus2MenuState *pState = new (lbl_801361A0) ABonus2MenuState();
        pState->Unk7F050CE4(iId);
        break;
    }
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
