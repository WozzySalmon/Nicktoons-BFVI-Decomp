// APickup, the base of what the players can pick up (OpenToshi's).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACollisionFunctor.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityParams.h"
#include "game/APickup.h"
#include "game/APickupData.h"
#include "game/APlayerEntity.h"
#include "game/APropDeathZone.h"
#include "game/AStaticCVars.h"
#include "game/GameWorld.h"
#include "game/SoundFunctions.h"
#include "game/TUnk7F022458.h"
#include "game/TUnk7F07DB04.h"
#include "game/TUnk7F081F48.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F13B6EC.h"
#include "game/TUnk8013558C.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"

struct TUnk800AD594 {
    TBOOL m_bGamePaused; // 0x0
    TUINT8 m_aUnk04[0x8];
};
extern TUnk800AD594 g_oUnk800AD594 __asm__("lbl_800AD594");

// What the box of a dropped pickup doesn't stop at: what dropped it.
class APickupCollisionFunctor : public ACollisionFunctor {
public:
    APickupCollisionFunctor(APickup *a_pPickup) : m_pPickup(a_pPickup) {}
    virtual ~APickupCollisionFunctor();

    virtual TBOOL HitNonSolidObject(TUnk7F082750 *a_pObject);
    virtual TBOOL HitIgnorableObject(TUnk7F082750 *a_pObject);

    APickup *m_pPickup; // 0x4
};

TDEFINE_CLASS_NORUNTIME(APickup, ABaseEntity, 0x10000, 1);

TFLOAT APickup::ms_fRangeSq = -1.0f;
TINT APickup::ms_iNextRotationIndex = 0;

APickup::APickup(TUINT8 a_uiPickupType, TBOOL a_bShadow)
    : m_vVelocity(TVector4::VEC_ZERO), m_vSpawnPosition(TVector4::VEC_ZERO), m_fRespawnTime(-1.0f), m_fRespawnTimer(0.0f), m_fAlpha(1.0f),
      m_iSound(-1), m_pPlayer(TNULL), m_pIgnoredEntity(TNULL), m_pCollision(TNULL), m_fSpeed(0.0f), m_fSearchTimer(0.0f), m_iModel(-1),
      m_fDelay(0.0f), m_uiPickupType(a_uiPickupType), m_uiPlayer(255), m_uiPickupState(PICKUPSTATE_Idle), m_uiPickupFlags(0),
      m_oShadow(a_bShadow, 1.0f)
{
    ABaseEntity::SetMatrix(TMatrix44::IDENTITY);
    m_uiRotationIndex = ms_iNextRotationIndex++;
    if (ms_iNextRotationIndex > 3)
        ms_iNextRotationIndex = 0;
}

APickup::~APickup()
{
    DeleteCollision();
    if (m_iModel != -1) {
        TUnk7F022458::GetSingleton()->RemoveModel(m_iModel);
        m_iModel = -1;
    }
}

void APickup::DeleteCollision()
{
    if (m_pCollision) {
        if (m_pCollision->m_pUnk84)
            delete m_pCollision->m_pUnk84;
        if (m_pCollision)
            delete m_pCollision;
    }
}

void APickup::Show()
{
    m_vVelocity = TVector4::VEC_ZERO;
    m_uiPickupState = PICKUPSTATE_Idle;
    m_uiPlayer = 255;
    m_uiPickupFlags &= ~PICKUPFLAG_Disabled;
    m_fRespawnTimer = 0.0f;
    m_fSpeed = 0.0f;
    m_pPlayer = TNULL;
    m_pIgnoredEntity = TNULL;
    m_pFlags->m_uFlags &= ~0x4000;
    m_uiRotationIndex = ms_iNextRotationIndex++;
    if (ms_iNextRotationIndex > 3)
        ms_iNextRotationIndex = 0;
}

void APickup::Hide()
{
    m_uiPickupState = PICKUPSTATE_Collected;
    if (m_fRespawnTime <= 0.0f)
        m_pFlags->m_uFlags |= 0x4000;
}

void APickup::ProcessParams(AEntityParams *a_pParams)
{
    ABaseEntity::ProcessParams(a_pParams);
    TUnk7F0CB7D4::ProcessParams(a_pParams);
    a_pParams->Unk7F0C8E44(&m_fRespawnTime, "RespawnTime");
    LoadModel();
}

void APickup::PostCreate()
{
    TUnk7F0CB7D4::PostCreate();
    m_pFlags->m_uFlags |= 0x20000;
    SetBBox(TVector4(0.35f, 0.35f, 0.35f, 1.0f));
    m_vSpawnPosition = GetPosition();
}

void APickup::LoadModel()
{
    if (!(m_uiPickupFlags & PICKUPFLAG_NoMesh))
        m_iModel = TUnk7F022458::GetSingleton()->AddModel(GetModelName());
    InitCollision();
}

void APickup::InitCollision()
{
    SetBBox(TVector4(0.35f, 0.35f, 0.35f, 1.0f));
    GetCollisionObject()->SetHalfSize(GetHalfSize());
}

void APickup::SetBBox(TVector4 a_vHalfSize)
{
    m_pCollision->SetHalfSize(a_vHalfSize);
    m_fUnk68 = 2.0f;
    ABaseEntity::SetBBox(a_vHalfSize);
}

TVector4 APickup::GetBasePosition()
{
    TUnk7F082750 *pCollision = GetCollisionObject();
    if (pCollision)
        return pCollision->GetCenter();
    return ABaseEntity::GetBasePosition();
}

void APickup::Tick(TFLOAT a_fDeltaTime)
{
    if (!g_oUnk800AD594.m_bGamePaused) {
        switch (m_uiPickupState) {
        case PICKUPSTATE_Dropping:
            UpdateDrop(a_fDeltaTime);
            UpdateMagnet(a_fDeltaTime);
            break;
        case PICKUPSTATE_Respawning:
            UpdateRespawn(a_fDeltaTime);
            break;
        default:
            UpdateMagnet(a_fDeltaTime);
            break;
        }
    }
    if ((GetFlags() & 0xE00) == 0x800 && IsFlagged(0x4))
        Render();
    ABaseEntity::Tick(a_fDeltaTime);
}

void APickup::OnLODChanging(TINT a_iLOD)
{
    if (m_uiPickupState != PICKUPSTATE_Collected && (m_uiPickupFlags & PICKUPFLAG_CollectFar) && (a_iLOD & 0x200)) {
        SetDisabled(TTRUE);
        Hide();
        return;
    }
    if (m_uiPickupState == PICKUPSTATE_Dropping || m_uiPickupState == PICKUPSTATE_Respawning) {
        if (a_iLOD & 0x200)
            m_pFlags->m_uFlags |= 0x4000;
        else
            m_pFlags->m_uFlags &= ~0x4000;
    } else if (m_uiPickupState != PICKUPSTATE_Collected) {
        if (a_iLOD & 0x800)
            m_pFlags->m_uFlags &= ~0x4000;
        else
            m_pFlags->m_uFlags |= 0x4000;
    }
}

void APickup::Render()
{
    m_oShadow.Unk7F09037C(GetPosition(), GetCollisionObject(), IsFlagged(0x8000));
    if (m_iModel != -1)
        TUnk7F022458::GetSingleton()->Add(m_iModel, lbl_801355B0->GetRotation(m_uiRotationIndex), &GetPosition(), m_fAlpha, 0xFFFFFFFF);
}

void APickup::UpdateRespawn(TFLOAT a_fDeltaTime)
{
    m_fRespawnTimer -= a_fDeltaTime;
    if (m_fRespawnTimer < 0.0f) {
        SetVisible(TTRUE);
        m_uiPickupState = PICKUPSTATE_Idle;
        Show();
    }
}

void APickup::UpdateMagnet(TFLOAT a_fDeltaTime)
{
    if (!m_pPlayer) {
        if (m_fDelay > 0.0f)
            m_fDelay -= a_fDeltaTime;
        else {
            m_fSearchTimer -= a_fDeltaTime;
            if ((GetFlags() & 0xE00) == 0x800 && m_fSearchTimer <= 0.0f) {
                m_fSearchTimer = 0.1f;
                m_pPlayer = FindPlayer(ms_fRangeSq);
                if (m_pPlayer)
                    m_uiPlayer = lbl_8013558C->Unk7F10EB48(m_pPlayer);
            }
        }
        return;
    }
    TVector4 vDirection = m_pPlayer->GetBasePosition() - GetPosition();
    vDirection.Normalise();
    TVector4 vMove = vDirection * m_fSpeed * a_fDeltaTime;
    TFLOAT fDistance = vMove.Magnitude();
    TVector4 vNormal;
    TFLOAT fStep;
    if (m_pPlayer->GetCollisionObject()->Unk7F0828A4(GetBasePosition(), GetHalfSize(), vDirection, fDistance, vNormal, 0.0f, &fStep, 0x27, 0))
        ReachPlayer();
    else {
        APickup::SetPosition(GetPosition() + vMove);
        m_fSpeed += lbl_801355B4->m_pData->m_fAcceleration * a_fDeltaTime * AStaticCVars::cvPickupsAccelerationMultiplier.GetFloat();
    }
}

APlayerEntity *APickup::FindPlayer(TFLOAT a_fRangeSq)
{
    return lbl_8013558C->Unk7F10E1D4(GetPosition(), a_fRangeSq, TTRUE);
}

void APickup::ReachPlayer()
{
    APlayerEntity *pPlayer = TNULL;
    TUnk7F10E2B8Player *pEntry = lbl_8013558C->Unk7F10E2B8(m_uiPlayer);
    if (pEntry)
        pPlayer = pEntry->m_pPlayer;
    if (pPlayer) {
        Collect(pPlayer);
        if (pPlayer->m_iUnk120 && !pPlayer->IsDead())
            return;
    }
    OnCollected();
}

void APickup::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    m_pCollision->SetCenter(a_rcPosition);
    m_oShadow.Unk7F09037C(GetPosition(), GetCollisionObject(), TTRUE);
}

void APickup::OnCollected()
{
    fn_7F015A34(m_iSound, -1);
    if (!(m_uiPickupFlags & PICKUPFLAG_NoEffect)) {
        TParticleEffectManager *pManager = TParticleSystem::GetSingleton()->GetEffectManager();
        TINT iEffect = lbl_801355B4->m_iUnk14;
        if (iEffect >= 0) {
            TParticleEffectInstance *pEffect = pManager->StartEffect(pManager->GetEffect(iEffect));
            if (pEffect) {
                TMatrix44 oTransform = TMatrix44::IDENTITY;
                oTransform.SetTranslation(GetPosition());
                pEffect->SetTransform(oTransform);
            }
        }
    }
    Unk7F0CBAC4(this);
    Despawn();
}

void APickup::Despawn()
{
    SetVisible(TFALSE);
    if (m_fRespawnTime > 0.0f) {
        Hide();
        m_fRespawnTimer = m_fRespawnTime;
        m_uiPickupState = PICKUPSTATE_Respawning;
        m_pPlayer = TNULL;
        SetPosition(m_vSpawnPosition);
    } else {
        Unk7F0C2134(0);
        Hide();
    }
}

void APickup::Drop(ABaseEntity *a_pDropper, const TVector4 &a_rcVelocity)
{
    m_pIgnoredEntity = a_pDropper;
    m_uiPickupState = PICKUPSTATE_Dropping;
    m_vVelocity += a_rcVelocity;
    m_fDelay = lbl_801355B4->m_pData->m_fDropDelay;
}

void APickup::UpdateDrop(TFLOAT a_fDeltaTime)
{
    m_vVelocity.y += a_fDeltaTime * 10.0f;
    TVector4 vMove = m_vVelocity * a_fDeltaTime;
    TFLOAT fDistance = vMove.Magnitude();
    vMove.Normalise();
    TVector4 vNormal;
    TFLOAT fStep;
    APickupCollisionFunctor oFunctor(this);
    TUnk7F082750 *pIgnore = m_pIgnoredEntity->GetCollisionObject();
    TUnk7F082750 *pHit = TUnk7F07DB04::GetSingleton()->Unk7F07C420(GetBasePosition(), GetHalfSize(), vMove, fDistance, vNormal, 0.0f, fStep, pIgnore,
                                                                 &oFunctor, 0x28, -0xB1, 0x27);
    if (pHit) {
        if (m_vVelocity.Magnitude() <= 1.5f) {
            m_vVelocity = TVector4::VEC_ZERO;
            OnDropFinished();
            m_uiPickupState = PICKUPSTATE_Idle;
        } else {
            TFLOAT fSpeed = m_vVelocity.Unk7F299154(vNormal) * 2.0f;
            TVector4 vReflect = vNormal;
            vReflect *= fSpeed;
            m_vVelocity -= vReflect;
            m_vVelocity *= 0.4f;
        }
    }
    APickup::SetPosition(GetPosition() + m_vVelocity * a_fDeltaTime);
}

void APickup::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if ((m_uiPickupFlags & PICKUPFLAG_Disabled) || m_uiPickupState == PICKUPSTATE_Respawning)
        return;
    if (a_rcPacket.m_iUnk0 == 8 || a_rcPacket.m_iUnk0 == 9) {
        APlayerEntity *apPlayers[4];
        lbl_8013558C->Unk7F10E410(apPlayers);
        Collect(apPlayers[0]);
        Unk7F0C2360();
    }
}

void APickup::Collect(ABaseEntity *a_pCollector)
{
    CollectData oData;
    AEntityIOPacket oPacket(21, TNULL);
    TINT iType = m_uiPickupType;
    TINT iAmount = GetAmount();
    oData.m_iPickupType = iType;
    oData.m_iAmount = iAmount;
    oPacket.m_pUnk4 = &oData;
    a_pCollector->HandleEntityIO(this, oPacket);
    OnCollected();
    if (HasUnlockEvent())
        Unk7F0C22DC();
}

void APickup::SetDisabled(TBOOL a_bDisabled)
{
    if (m_pPlayer)
        ReachPlayer();
    if (a_bDisabled)
        m_uiPickupFlags |= PICKUPFLAG_Disabled;
    else
        m_uiPickupFlags &= ~PICKUPFLAG_Disabled;
    if (IsThere())
        SetVisible(a_bDisabled ^ 1);
}

void APickup::Create()
{
    ABaseEntity::Create();
    CreateCollision();
}

void APickup::CreateCollision()
{
    if (!GetCollisionObject())
        m_pCollision = new TUnk7F082750(this, 1, -1);
    m_pCollision->m_iUnk8C = 0;
    SetVisible(TTRUE);
}

void APickup::OnDataLoad()
{
    TFLOAT fRange = lbl_801355B4->m_pData->m_fRange;
    ms_fRangeSq = fRange * fRange;
}

void APickup::SetVisible(TBOOL a_bVisible)
{
    ABaseEntity::SetVisible(a_bVisible);
    m_oShadow.SetFlag2(a_bVisible);
}

void APickup::Splash()
{
    TParticleEffectManager *pManager = TParticleSystem::GetSingleton()->GetEffectManager();
    TINT iEffect = lbl_801355B4->m_iUnk14;
    if (iEffect >= 0) {
        TParticleEffectInstance *pEffect = pManager->StartEffect(pManager->GetEffect(iEffect));
        if (pEffect) {
            TMatrix44 oTransform = TMatrix44::IDENTITY;
            oTransform.SetTranslation(GetPosition());
            oTransform.Translate(0.0f, -GetCollisionObject()->GetHalfSize().y, 0.0f);
            pEffect->SetTransform(oTransform);
        }
    }
    Despawn();
}

void APickup::SetPickupType(TUINT8 a_uiPickupType, TBOOL a_bLoadModel)
{
    m_uiPickupType = a_uiPickupType;
    if (a_bLoadModel == TTRUE)
        LoadModel();
}

inline TUnk7F082750 *APickup::GetCollisionObject() { return m_pCollision; }
inline void APickup::OnDropFinished() {}
inline const TCHAR *APickup::GetModelName() { return ""; }
inline AEntityModelComponent *APickup::GetModelComponent() { return TNULL; }

inline APickupCollisionFunctor::~APickupCollisionFunctor() {}

inline TBOOL APickupCollisionFunctor::HitNonSolidObject(TUnk7F082750 *a_pObject)
{
    if (a_pObject->GetOwner()->IsA(&APropDeathZone::ms_oClass)) {
        m_pPickup->Splash();
        return TTRUE;
    }
    return TFALSE;
}

inline TBOOL APickupCollisionFunctor::HitIgnorableObject(TUnk7F082750 *a_pObject)
{
    return a_pObject->GetOwner() == m_pPickup->m_pIgnoredEntity;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APickup_Stripped()
{
    return -1.0f;
}
