// Unit 0x7F138700-0x7F139114: APropCoconuke, a coconut that explodes.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMatrix44.h"
#include "toshi/TStringManager.h"
#include "game/ADebrisSoundData.h"
#include "game/AEntityIOPacket.h"
#include "game/APropCoconuke.h"
#include "game/AEntityParams.h"
#include "game/APickupableComponent.h"
#include "game/ACollisionObject.h"
#include "game/AUsePromptManager.h"

TINT FindSound(const TCHAR *a_szName) __asm__("FindSound__FPCc");
TINT PlaySoundAtPosition(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq) __asm__("PlaySoundAtPosition__FiRC8TVector4if");

TClass *APropCoconuke::GetClass() const { return &ms_oClass; }
TObject *APropCoconuke::CreateTObject() { return (TObject *)new APropCoconuke(); }
TObject *APropCoconuke::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCoconuke(); }
void APropCoconuke::InitialiseClass() {}
void APropCoconuke::DeinitialiseClass() {}
TClass APropCoconuke::ms_oClass("APropCoconuke", &AProp::ms_oClass, APropCoconuke::CreateTObject, APropCoconuke::CreateTObjectInPlace,
                       APropCoconuke::InitialiseClass, APropCoconuke::DeinitialiseClass, 0x10000,
                       sizeof(APropCoconuke), 16);

APropCoconuke::APropCoconuke()
    : m_eState(State_Idle), m_bHasEffect(TFALSE), m_bActive(TFALSE), m_iSoundID(-1), m_pUsePrompt(TNULL)
{
}

APropCoconuke::~APropCoconuke()
{
    delete m_pPickupable;
}

void APropCoconuke::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    a_pProperties->GetValue(&m_fDamageRadius, "DamageRadius");
    a_pProperties->GetValue(&m_iDamage, "Damage");
    a_pProperties->GetValue(&m_iRecoil, "Recoil");
    const TCHAR *szEffect = TNULL;
    a_pProperties->GetValue(&szEffect, "ExplosionFX");
    if (TStringManager::String8Length(szEffect) != 0) {
        m_oEffect.Initialize(szEffect);
        m_bHasEffect = TTRUE;
    }
    m_iSoundID = FindSound(ADebrisSoundData::ms_pSingleton->GetSound(szEffect));
    if (m_iSoundID == -1)
        m_iSoundID = 84;
}

void APropCoconuke::PostCreate()
{
    AProp::PostCreate();
    m_pPickupable = new APickupableComponent(this, m_iDamage, m_iRecoil, m_fDamageRadius);
    m_iCollisionMask = 0;
    GetCollisionObject()->m_iGroups = 0;
    SetVisible(TFALSE);
    SetHash(0);
}

void APropCoconuke::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    if (!m_bActive)
        return;
    if (m_pPickupable->m_iState == APickupableComponent::STATE_Dropped)
        Explode();
    switch (m_eState) {
    case State_Triggered:
        if (m_pPickupable->IsThrown() == TTRUE) {
            m_eState = State_Exploding;
            m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
        }
        break;
    case State_Idle:
        if (m_pPickupable->IsInUse() == TTRUE)
            m_eState = State_Triggered;
        break;
    case State_Falling: {
        {
            TVector4 vGravity = TVector4(0.0f, 19.6f, 0.0f) * a_fDeltaTime;
            m_vVelocity += vGravity;
        }
        TVector4 vPosition = m_oMatrix.GetTranslation() + m_vVelocity * a_fDeltaTime;
        if (vPosition.y > m_fGroundY) {
            vPosition.y = m_fGroundY;
            m_eState = State_Idle;
            PlaySoundAtPosition(58, vPosition, -1, -1.0f);
        }
        SetPosition(vPosition);
        break;
    }
    }
    m_pPickupable->Tick(a_fDeltaTime);
    m_oEffect.Update(a_fDeltaTime);
    TBOOL bShow = TFALSE;
    if (m_eState == State_Idle && IsFlagged(1 << 2) && (m_pFlags->m_uFlags & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High)
        bShow = TTRUE;
    ShowIcon(bShow);
}

void APropCoconuke::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (m_eState != State_Falling)
        m_pPickupable->HandleEntityIO(a_pEntity, a_rPacket);
}

void APropCoconuke::Explode()
{
    m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_AlwaysUpdate;
    m_eState = State_Idle;
    SetVisible(TFALSE);
    SetHash(0);
    TVector4 vPosition = m_oMatrix.GetTranslation();
    vPosition.y -= m_oVec50.y;
    PlayExplosion(vPosition);
    m_pPickupable->ResetComponent();
    m_bActive = TFALSE;
}

void APropCoconuke::PlayExplosion(const TVector4 &a_rcPosition)
{
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    oMatrix.GetTranslation() = a_rcPosition;
    if (m_bHasEffect && m_oEffect.IsFinished()) {
        m_oEffect.TriggerEffect(oMatrix);
        PlaySoundAtPosition(m_iSoundID, m_oMatrix.GetTranslation(), -1, -1.0f);
    }
}

void APropCoconuke::Drop(const TVector4 &a_rcPos, const TVector4 &a_rcDir, TFLOAT a_fTime)
{
    SetMatrix(TMatrix44::IDENTITY);
    SetPosition(a_rcPos);
    SetVisible(TTRUE);
    SetHash(1);
    m_vVelocity = a_rcDir;
    m_iCollisionMask = 0;
    GetCollisionObject()->m_iGroups = 0;
    m_bActive = TTRUE;
    m_fGroundY = a_fTime;
    m_eState = State_Falling;
}

void APropCoconuke::ShowIcon(TBOOL a_bShow)
{
    if (a_bShow) {
        if (m_pUsePrompt == TNULL) {
            m_pUsePrompt = AUsePromptManager::ms_pSingleton->AddPicture(0);
            m_pUsePrompt->m_pOwner = this;
        }
    } else if (m_pUsePrompt != TNULL) {
        AUsePromptManager::ms_pSingleton->RemovePicture(m_pUsePrompt);
        m_pUsePrompt = TNULL;
    }
}

TFLOAT APropCoconuke::UnkStripped() { return -1.0f; }
