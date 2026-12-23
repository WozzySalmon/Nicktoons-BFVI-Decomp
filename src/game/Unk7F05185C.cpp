// Unit 0x7F05185C-0x7F051D5C: ASaveGameMenuState, the save slot menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALoadLevelState.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"
#include "game/PoolBlocks.h"

class ASaveGameMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ASaveGameMenuState();
    virtual ~ASaveGameMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};


TClass *ASaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ASaveGameMenuState::CreateTObject() { return (TObject *)new ASaveGameMenuState(); }
TObject *ASaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASaveGameMenuState(); }
void ASaveGameMenuState::InitialiseClass() {}
void ASaveGameMenuState::DeinitialiseClass() {}
TClass ASaveGameMenuState::ms_oClass("ASaveGameMenuState", &ABaseMenuState::ms_oClass, ASaveGameMenuState::CreateTObject, ASaveGameMenuState::CreateTObjectInPlace,
                       ASaveGameMenuState::InitialiseClass, ASaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ASaveGameMenuState), 4);

ASaveGameMenuState::ASaveGameMenuState() {}

ASaveGameMenuState::~ASaveGameMenuState() {}

void ASaveGameMenuState::OnInsertion()
{
    m_oUnk2C.Unk7F06BA6C(TS16_LITERAL("\000S\000a\000v\000e\000 \000G\000a\000m\000e\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000S\000l\000o\000t\000 \0001\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000S\000l\000o\000t\000 \0002\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(TS16_LITERAL("\000S\000l\000o\000t\000 \0003\000"), &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void ASaveGameMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0:
        TUnkStateMgr::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Level1"));
        break;
    case 1:
        TUnkStateMgr::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Level1"));
        break;
    case 2:
        TUnkStateMgr::ms_pSingleton->PushState((AGameState *)new (g_apPoolBlocks[0]) ALoadLevelState("Level1"));
        break;
    }
    ABaseMenuState::OnRemoval();
}
