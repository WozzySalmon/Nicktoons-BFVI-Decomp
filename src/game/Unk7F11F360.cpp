// Unit 0x7F11F360-0x7F120160: APropDeathZone, a place that takes the players out for a while when they touch it.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "game/ACamera.h"
#include "game/AEntityIOPacket.h"
#include "game/AInvisibleEntity.h"
#include "game/APlayerEntity.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0BE9A4.h"
#include "game/TUnk80135134.h"
#include "game/TUnk80135554.h"
#include "game/TUnk8013558C.h"
#include "toshi/T2DList.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

class APropDeathZone : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    enum {
        FLAG_HasRespawnPoint = 0x1,
        FLAG_Active = 0x2,
    };

    // A player that fell in (0x18 bytes).
    class Victim : public T2DList<Victim>::Node {
    public:
        enum {
            STATE_Waiting = 0,
            STATE_Respawned = 1,
        };

        // DeleteAll tests for TNULL only with a destructor.
        ~Victim() {}

        APlayerEntity *m_pPlayer; // 0x8
        TINT m_eState;            // 0xC
        TFLOAT m_fRespawnTime;    // 0x10: until the player is back
        TFLOAT m_fForgetTime;     // 0x14: until the player can fall in again
    };

    // Its type's data.
    struct Data {
        TINT m_iUnk0;
        TFLOAT m_fRespawnTime; // 0x4
        TFLOAT m_fForgetTime;  // 0x8
    };

    APropDeathZone() __asm__("fn_7F11F3D0");
    virtual ~APropDeathZone();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F11FA34");
    virtual void Unk7F0C27F4() __asm__("fn_7F11F5AC");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F11F4A0");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F11F6E8");

    // The two states of a victim.
    void UpdateWaiting(Victim *a_pVictim, TFLOAT a_fDeltaTime) __asm__("fn_7F11FB28");
    void UpdateRespawned(Victim *a_pVictim, TFLOAT a_fDeltaTime) __asm__("fn_7F11FE2C");
    void FreeVictims() __asm__("fn_7F11FE88");
    TBOOL IsZoneFlag(TUINT a_uiFlag) const TSTRIPPED;
    void SetActive(TBOOL a_bActive) TSTRIPPED;

    // Makes the first free victims, and frees them.
    static void CreateVictims() __asm__("fn_7F11FED8");
    static void DeleteVictims() __asm__("fn_7F11FF30");
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    static T2DList<Victim> ms_oFreeVictims __asm__("lbl_801362C4");

    T2DList<Victim> m_oVictims;                // 0xA0
    TVector4 m_vRespawnPoint;                  // 0xB0
    TUINT m_uiZoneFlags;                       // 0xC0
    const TCHAR *m_szLevelCompleteDependency;  // 0xC4
    const TCHAR *m_szLevelEndDependency;       // 0xC8
};

inline TBOOL APropDeathZone::IsZoneFlag(TUINT a_uiFlag) const { return (m_uiZoneFlags & a_uiFlag) != 0; }
inline void APropDeathZone::SetActive(TBOOL a_bActive)
{
    if (a_bActive)
        m_uiZoneFlags |= FLAG_Active;
    else
        m_uiZoneFlags &= ~FLAG_Active;
}

TClass *APropDeathZone::GetClass() const { return &ms_oClass; }
TObject *APropDeathZone::CreateTObject() { return (TObject *)new APropDeathZone(); }
TObject *APropDeathZone::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDeathZone(); }
void APropDeathZone::InitialiseClass() {}
void APropDeathZone::DeinitialiseClass() {}
TClass APropDeathZone::ms_oClass("APropDeathZone", &AInvisibleEntity::ms_oClass, APropDeathZone::CreateTObject, APropDeathZone::CreateTObjectInPlace,
                       APropDeathZone::InitialiseClass, APropDeathZone::DeinitialiseClass, 0x10000,
                       sizeof(APropDeathZone), 16);

T2DList<APropDeathZone::Victim> APropDeathZone::ms_oFreeVictims;

APropDeathZone::APropDeathZone()
    : m_vRespawnPoint(TVector4::VEC_ZERO), m_uiZoneFlags(FLAG_Active), m_szLevelCompleteDependency(TNULL), m_szLevelEndDependency(TNULL)
{
}

APropDeathZone::~APropDeathZone() { FreeVictims(); }

void APropDeathZone::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AInvisibleEntity::Unk7F0C23A4(a_pProperties);
    if (a_pProperties->m_iPairCount > 0) {
        TUnk80135554Path oPath = lbl_80135554->GetPath(a_pProperties->m_pPairs[0].m_iUnk0);
        m_vRespawnPoint = oPath.GetPoint(0).m_pUnk08->m_vUnk30;
        m_uiZoneFlags |= FLAG_HasRespawnPoint;
    }
    TBOOL bActive = TTRUE;
    a_pProperties->Unk7F0C8EF8(&bActive, "Active");
    SetActive(bActive);
    a_pProperties->Unk7F0C910C(&m_szLevelCompleteDependency, "LevelCompleteDependency");
    a_pProperties->Unk7F0C910C(&m_szLevelEndDependency, "LevelEndDependency");
}

void APropDeathZone::Unk7F0C27F4()
{
    TUnk7F086C1C *pGame = lbl_801352C8;
    if ((TStringManager::String8Compare(m_szLevelEndDependency, "", -1) != 0 &&
         (pGame->Unk7F089064(m_szLevelEndDependency, 4) == TTRUE || !pGame->Unk7F089064(m_szLevelCompleteDependency, 4))) == TTRUE) {
        // Not in this level's state: it is switched off.
        Unk7F0C2974()->m_iUnk8C = 0;
        Unk7F0C2808(TFALSE);
        Unk7F0C2134(0);
        m_pFlags->m_uFlags |= 0x4000;
    }
}

void APropDeathZone::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iUnk0 == 3) {
        if (!IsZoneFlag(FLAG_Active))
            return;
        if (!(a_pCaller->GetFlags() & 0x10)) {
            a_pCaller->HandleEntityIO(this, AEntityIOPacket::ms_oPacket14);
            return;
        }
        APlayerEntity *pPlayer = (APlayerEntity *)a_pCaller;
        if (pPlayer->m_iUnk200 == 1)
            return;
        pPlayer->HandleEntityIO(this, AEntityIOPacket::ms_oPacket14);
        if (IsZoneFlag(FLAG_HasRespawnPoint))
            pPlayer->m_vRespawnPoint = m_vRespawnPoint;
        T2DList<Victim>::Iterator it = m_oVictims.Begin();
        T2DList<Victim>::Iterator itEnd = m_oVictims.End();
        for (; it != itEnd; ++it) {
            if (pPlayer->m_iUnk0E == it->m_pPlayer->m_iUnk0E) {
                if (it->m_eState == Victim::STATE_Respawned) {
                    it->m_eState = Victim::STATE_Waiting;
                    it->m_fRespawnTime = ((Data *)GetTypeData())->m_fRespawnTime;
                    it->m_fForgetTime = ((Data *)GetTypeData())->m_fForgetTime;
                    pPlayer->Unk87(TTRUE);
                }
                return;
            }
        }
        if (ms_oFreeVictims.IsEmpty()) {
            for (TINT i = 0; i < 4; i++)
                ms_oFreeVictims.PushBack(new Victim);
        }
        Victim *pVictim = ms_oFreeVictims.PopBack();
        pVictim->m_eState = Victim::STATE_Waiting;
        pVictim->m_pPlayer = pPlayer;
        pVictim->m_fRespawnTime = ((Data *)GetTypeData())->m_fRespawnTime;
        pVictim->m_fForgetTime = ((Data *)GetTypeData())->m_fForgetTime;
        pPlayer->Unk87(TTRUE);
        m_oVictims.PushBack(pVictim);
        m_pFlags->m_uFlags |= 0x100;
        m_pFlags->m_uFlags &= ~0x4000;
    } else if (a_rcPacket.m_iUnk0 == 1) {
        SetActive(!IsZoneFlag(FLAG_Active));
    } else if (a_rcPacket.m_iUnk0 == 10) {
        if (!m_oVictims.IsEmpty()) {
            T2DList<Victim>::Iterator it = m_oVictims.Begin();
            while (it != m_oVictims.End()) {
                Victim *pVictim = it;
                ++it;
                pVictim->Remove();
                ms_oFreeVictims.PushBack(pVictim);
            }
        }
    }
}

void APropDeathZone::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    AInvisibleEntity::Unk7F0C210C(a_fDeltaTime);
    if (!m_oVictims.IsEmpty()) {
        T2DList<Victim>::Iterator it = m_oVictims.Begin();
        while (it != m_oVictims.End()) {
            Victim *pVictim = it;
            ++it;
            if (pVictim->m_eState == Victim::STATE_Waiting)
                UpdateWaiting(pVictim, a_fDeltaTime);
            else if (pVictim->m_eState == Victim::STATE_Respawned)
                UpdateRespawned(pVictim, a_fDeltaTime);
        }
    } else {
        m_pFlags->m_uFlags &= ~0x100;
        m_pFlags->m_uFlags |= 0x4000;
    }
}

void APropDeathZone::UpdateWaiting(Victim *a_pVictim, TFLOAT a_fDeltaTime)
{
    a_pVictim->m_fRespawnTime -= a_fDeltaTime;
    if (a_pVictim->m_fRespawnTime < 0.0f) {
        a_pVictim->m_pPlayer->GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        a_pVictim->m_pPlayer->Unk87(TFALSE);
        a_pVictim->m_eState = Victim::STATE_Respawned;
        TVector4 vPosition = a_pVictim->m_pPlayer->m_vRespawnPoint;
        if (a_pVictim->m_pPlayer->m_iUnk120) {
            APlayerEntity *pMain = lbl_8013558C->Unk7F10E2B8(lbl_8013558C->m_iUnk50)->m_pPlayer;
            if (pMain != a_pVictim->m_pPlayer && !lbl_80135134->Unk7F029DBC()->IsPointInsideFrustum(vPosition) &&
                a_pVictim->m_pPlayer->Unk7F10B16C(pMain, 0))
                return;
        }
        TParticleEffectManager *pManager = TParticleSystem::s_pSingleton->GetEffectManager();
        TINT iEffect = pManager->FindEffect("Chr_MagicPoof");
        if (iEffect >= 0) {
            TParticleEffectInstance *pEffect = pManager->StartEffect(pManager->GetEffect(iEffect));
            if (pEffect) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.SetTranslation(vPosition);
                oMatrix.Translate(0.0f, -a_pVictim->m_pPlayer->Unk7F0C2974()->GetBounds().y, 0.0f);
                pEffect->SetTransform(oMatrix);
            }
        }
        a_pVictim->m_pPlayer->Unk7F0C2838(vPosition);
    }
}

void APropDeathZone::UpdateRespawned(Victim *a_pVictim, TFLOAT a_fDeltaTime)
{
    a_pVictim->m_fForgetTime -= a_fDeltaTime;
    if (a_pVictim->m_fForgetTime < 0.0f) {
        a_pVictim->Remove();
        ms_oFreeVictims.PushBack(a_pVictim);
    }
}

void APropDeathZone::FreeVictims()
{
    while (!m_oVictims.IsEmpty())
        ms_oFreeVictims.PushBack(m_oVictims.PopBack());
}

void APropDeathZone::CreateVictims()
{
    for (TINT i = 0; i < 8; i++)
        ms_oFreeVictims.PushBack(new Victim);
}

void APropDeathZone::DeleteVictims() { ms_oFreeVictims.DeleteAll(); }

TFLOAT APropDeathZone::UnkStripped() { return -1.0f; }
