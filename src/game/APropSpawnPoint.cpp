// Unit 0x7F139580-0x7F139820: APropSpawnPoint, a point where the players start.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AInvisibleEntity.h"
#include "game/AEntityParams.h"
#include "game/AGameEventManager.h"
#include "game/AEntityFlags.h"

class APropSpawnPoint : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropSpawnPoint();
    virtual ~APropSpawnPoint();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();

    TBOOL m_bActive; // 0xA0
};

extern AGameEventManager *g_pGameEventManager __asm__("_17AGameEventManager.ms_pSingleton");
extern void *g_pPlayerManager __asm__("_14APlayerManager.ms_pSingleton");

void APlayerManager_SetPosition(void *a_pObj, const TVector4 *a_pVec) __asm__("SetPosition__14APlayerManagerRC8TVector4");

TClass *APropSpawnPoint::GetClass() const { return &ms_oClass; }
TObject *APropSpawnPoint::CreateTObject() { return (TObject *)new APropSpawnPoint(); }
TObject *APropSpawnPoint::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropSpawnPoint(); }
void APropSpawnPoint::InitialiseClass() {}
void APropSpawnPoint::DeinitialiseClass() {}
TClass APropSpawnPoint::ms_oClass("APropSpawnPoint", &AInvisibleEntity::ms_oClass, APropSpawnPoint::CreateTObject, APropSpawnPoint::CreateTObjectInPlace,
                       APropSpawnPoint::InitialiseClass, APropSpawnPoint::DeinitialiseClass, 0x10000,
                       sizeof(APropSpawnPoint), 16);

APropSpawnPoint::APropSpawnPoint()
    : m_bActive(TFALSE)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
}

APropSpawnPoint::~APropSpawnPoint() {}

// Active when the players come from the level named in "ActivateAfterLevel".
void APropSpawnPoint::ProcessParams(AEntityParams *a_pProperties)
{
    const TCHAR *szLevel;
    a_pProperties->GetString(&szLevel, "ActivateAfterLevel");
    AGameEventManager *pGame = g_pGameEventManager;
    m_bActive = pGame->GetLastDoneLevel() == pGame->GetLevelIndex(TString8(szLevel));
}

void APropSpawnPoint::PostCreate()
{
    if (m_bActive == TTRUE)
        APlayerManager_SetPosition(g_pPlayerManager, &GetPosition());
}
