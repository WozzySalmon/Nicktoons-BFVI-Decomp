// Unit 0x7F138700-0x7F139114: APropCoconuke, a coconut that explodes.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMatrix44.h"
#include "toshi/TStringManager.h"
#include "game/TUnk7F013714.h"
#include "game/AEntityIOPacket.h"
#include "game/APropCoconuke.h"
#include "game/AEntityParams.h"
#include "game/APickupableComponent.h"
#include "game/TUnk7F13509CData.h"
#include "game/TUnk80135250.h"

TINT fn_7F0158A8(const TCHAR *a_szName) __asm__("fn_7F0158A8");
TINT fn_7F0159FC(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F0159FC");

TClass *APropCoconuke::GetClass() const { return &ms_oClass; }
TObject *APropCoconuke::CreateTObject() { return (TObject *)new APropCoconuke(); }
TObject *APropCoconuke::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCoconuke(); }
void APropCoconuke::InitialiseClass() {}
void APropCoconuke::DeinitialiseClass() {}
TClass APropCoconuke::ms_oClass("APropCoconuke", &AProp::ms_oClass, APropCoconuke::CreateTObject, APropCoconuke::CreateTObjectInPlace,
                       APropCoconuke::InitialiseClass, APropCoconuke::DeinitialiseClass, 0x10000,
                       sizeof(APropCoconuke), 16);

APropCoconuke::APropCoconuke()
    : m_eState(State_Idle), m_bHasEffect(TFALSE), m_bActive(TFALSE), m_iSoundID(-1), m_pUnk250(TNULL)
{
}

APropCoconuke::~APropCoconuke()
{
    delete m_pPickupable;
}

void APropCoconuke::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    a_pProperties->Unk7F0C8E44(&m_fDamageRadius, "DamageRadius");
    a_pProperties->Unk7F0C8D90(&m_iDamage, "Damage");
    a_pProperties->Unk7F0C8D90(&m_iRecoil, "Recoil");
    const TCHAR *szEffect = TNULL;
    a_pProperties->Unk7F0C910C(&szEffect, "ExplosionFX");
    if (TStringManager::String8Length(szEffect) != 0) {
        m_oEffect.Initialize(szEffect);
        m_bHasEffect = TTRUE;
    }
    m_iSoundID = fn_7F0158A8(TUnk7F013714::ms_pSingleton->GetSound(szEffect));
    if (m_iSoundID == -1)
        m_iSoundID = 84;
}

void APropCoconuke::PostCreate()
{
    AProp::PostCreate();
    m_pPickupable = new APickupableComponent(this, m_iDamage, m_iRecoil, m_fDamageRadius);
    m_iUnk60 = 0;
    ((TUnk7F13509CData *)GetCollisionObject())->m_iUnk8C = 0;
    SetVisible(TFALSE);
    Unk7F0C2134(0);
}

void APropCoconuke::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    if (!m_bActive)
        return;
    if (m_pPickupable->m_iState == APickupableComponent::STATE_Dropped)
        Unk7F138CD8();
    switch (m_eState) {
    case State_Triggered:
        if (m_pPickupable->IsThrown() == TTRUE) {
            m_eState = State_Exploding;
            m_pFlags->m_uFlags |= 0x100;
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
            fn_7F0159FC(58, vPosition, -1, -1.0f);
        }
        SetPosition(vPosition);
        break;
    }
    }
    m_pPickupable->Tick(a_fDeltaTime);
    m_oEffect.Update(a_fDeltaTime);
    TBOOL bShow = TFALSE;
    if (m_eState == State_Idle && IsFlagged(1 << 2) && (m_pFlags->m_uFlags & 0xE00) == 0x800)
        bShow = TTRUE;
    Unk7F138F9C(bShow);
}

void APropCoconuke::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (m_eState != State_Falling)
        m_pPickupable->HandleEntityIO(a_pEntity, a_rPacket);
}

void APropCoconuke::Unk7F138CD8()
{
    m_pFlags->m_uFlags &= ~0x100;
    m_eState = State_Idle;
    SetVisible(TFALSE);
    Unk7F0C2134(0);
    TVector4 vPosition = m_oMatrix.GetTranslation();
    vPosition.y -= m_oVec50.y;
    Unk7F138DA4(vPosition);
    m_pPickupable->ResetComponent();
    m_bActive = TFALSE;
}

void APropCoconuke::Unk7F138DA4(const TVector4 &a_rcPosition)
{
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    oMatrix.GetTranslation() = a_rcPosition;
    if (m_bHasEffect && m_oEffect.IsFinished()) {
        m_oEffect.TriggerEffect(oMatrix);
        fn_7F0159FC(m_iSoundID, m_oMatrix.GetTranslation(), -1, -1.0f);
    }
}

void APropCoconuke::Unk7F138EA0(const TVector4 &a_rcPos, const TVector4 &a_rcDir, TFLOAT a_fTime)
{
    SetMatrix(TMatrix44::IDENTITY);
    SetPosition(a_rcPos);
    SetVisible(TTRUE);
    Unk7F0C2134(1);
    m_vVelocity = a_rcDir;
    m_iUnk60 = 0;
    ((TUnk7F13509CData *)GetCollisionObject())->m_iUnk8C = 0;
    m_bActive = TTRUE;
    m_fGroundY = a_fTime;
    m_eState = State_Falling;
}

void APropCoconuke::Unk7F138F9C(TBOOL a_bShow)
{
    if (a_bShow) {
        if (m_pUnk250 == TNULL) {
            m_pUnk250 = lbl_80135250->Unk7F07A63C(0);
            m_pUnk250->m_pOwner = this;
        }
    } else if (m_pUnk250 != TNULL) {
        lbl_80135250->Unk7F07A6D0(m_pUnk250);
        m_pUnk250 = TNULL;
    }
}

TFLOAT APropCoconuke::UnkStripped() { return -1.0f; }
