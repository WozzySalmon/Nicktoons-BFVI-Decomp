// Unit 0x7F04D05C-0x7F04D3CC: AFailedAutosaveMenuState, shown when an autosave failed.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/AAutosaveManager.h"
#include "game/SaveGameMenuStates.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"
#include "game/PoolBlocks.h"

// Asks whether to try again or to turn autosave off.
class ASyncAutosaveState : public TObject {
public:
    ASyncAutosaveState() __asm__("__18ASyncAutosaveState");
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();

    TUINT8 m_aUnk[0x2D0];
};


TClass *AFailedAutosaveMenuState::GetClass() const { return &ms_oClass; }
TObject *AFailedAutosaveMenuState::CreateTObject() { return (TObject *)new AFailedAutosaveMenuState(); }
TObject *AFailedAutosaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFailedAutosaveMenuState(); }
void AFailedAutosaveMenuState::InitialiseClass() {}
void AFailedAutosaveMenuState::DeinitialiseClass() {}
TClass AFailedAutosaveMenuState::ms_oClass("AFailedAutosaveMenuState", &ABaseMenuState::ms_oClass, AFailedAutosaveMenuState::CreateTObject, AFailedAutosaveMenuState::CreateTObjectInPlace,
                       AFailedAutosaveMenuState::InitialiseClass, AFailedAutosaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AFailedAutosaveMenuState), 4);

AFailedAutosaveMenuState::AFailedAutosaveMenuState() {}

AFailedAutosaveMenuState::~AFailedAutosaveMenuState() {}

void AFailedAutosaveMenuState::OnInsertion()
{
    const void *pTitle = T2Locale::ms_pSingleton->GetString(0x67);
    const void *pRetry = T2Locale::ms_pSingleton->GetString(0x5f);
    const void *pOff = T2Locale::ms_pSingleton->GetString(0x66);
    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pRetry, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06B9DC(pOff, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AFailedAutosaveMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        ASyncAutosaveState *pState = new ASyncAutosaveState();
        pState->Unk16();
        TUnkStateMgr::ms_pSingleton->PushState((AGameState *)pState);
        break;
    }
    case 1: {
        AAutosaveManager::GetSingleton()->OnSaveFinished(-6);
        AInGameDisableAutosaveState *pMenu = new (g_apPoolBlocks[0]) AInGameDisableAutosaveState();
        pMenu->Unk7F050CE4(0xa);
        break;
    }
    default:
        AAutosaveManager::GetSingleton()->OnSaveFinished(-6);
        break;
    }
    ABaseMenuState::OnRemoval();
}
