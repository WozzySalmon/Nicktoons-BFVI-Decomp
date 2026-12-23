// Unit 0x7F138700-0x7F139114: APropCoconuke, a coconut that explodes.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMatrix44.h"
#include "toshi/TStringManager.h"
#include "game/AEntityIOPacket.h"
#include "game/APropCoconuke.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F11B5E0.h"
#include "game/TUnk7F13509CData.h"

class TUnk7F013714 {
public:
    const TCHAR *Unk7F013948(const TCHAR *a_szName) __asm__("fn_7F013948");
};

// What an entity that can be aimed at has.
class TUnk7F07A63C {
public:
    TUINT8 m_aUnk00[0x8];
    void *m_pOwner; // 0x8
};

class TUnk7F07A63COwner {
public:
    TUnk7F07A63C *Unk7F07A63C(TINT a_iUnk) __asm__("fn_7F07A63C");
    void Unk7F07A6D0(TUnk7F07A63C *a_pUnk) __asm__("fn_7F07A6D0");
};

extern TUnk7F013714 *lbl_801350C8 __asm__("lbl_801350C8");
extern TUnk7F07A63COwner *lbl_80135250 __asm__("lbl_80135250");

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
    delete m_pExplosion;
}

void APropCoconuke::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AProp::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C8E44(&m_fDamageRadius, "DamageRadius");
    a_pProperties->Unk7F0C8D90(&m_iDamage, "Damage");
    a_pProperties->Unk7F0C8D90(&m_iRecoil, "Recoil");
    const TCHAR *szEffect = TNULL;
    a_pProperties->Unk7F0C910C(&szEffect, "ExplosionFX");
    if (TStringManager::String8Length(szEffect) != 0) {
        m_oEffect.Unk7F09350C(szEffect);
        m_bHasEffect = TTRUE;
    }
    m_iSoundID = fn_7F0158A8(lbl_801350C8->Unk7F013948(szEffect));
    if (m_iSoundID == -1)
        m_iSoundID = 84;
}

void APropCoconuke::Unk7F0C27F4()
{
    AProp::Unk7F0C27F4();
    m_pExplosion = new TUnk7F11B5E0(this, m_fDamageRadius, m_iDamage, m_iRecoil);
    m_iUnk60 = 0;
    ((TUnk7F13509CData *)Unk7F0C2974())->m_iUnk8C = 0;
    Unk7F0CC2B0(TFALSE);
    Unk7F0C2134(0);
}

void APropCoconuke::Unk7F0CC0A4(TFLOAT a_fDeltaTime)
{
    AProp::Unk7F0CC0A4(a_fDeltaTime);
    if (!m_bActive)
        return;
    if (m_pExplosion->m_iState == TUnk7F11B5E0::State_Done)
        Unk7F138CD8();
    switch (m_eState) {
    case State_Triggered:
        if (m_pExplosion->IsExploding() == TTRUE) {
            m_eState = State_Exploding;
            m_pUnk70->m_Values[0] |= 0x100;
        }
        break;
    case State_Idle:
        if (m_pExplosion->IsBusy() == TTRUE)
            m_eState = State_Triggered;
        break;
    case State_Falling: {
        {
            TVector4 vGravity = TVector4(0.0f, 19.6f, 0.0f) * a_fDeltaTime;
            m_vVelocity += vGravity;
        }
        TVector4 vPosition = m_oTransform.GetTranslation() + m_vVelocity * a_fDeltaTime;
        if (!(vPosition.y <= m_fGroundY)) {
            vPosition.y = m_fGroundY;
            m_eState = State_Idle;
            fn_7F0159FC(58, vPosition, -1, -1.0f);
        }
        Unk7F0C2838(vPosition);
        break;
    }
    }
    m_pExplosion->Unk7F0C4B8C(a_fDeltaTime);
    m_oEffect.Unk7F093CCC(a_fDeltaTime);
    TBOOL bShow = TFALSE;
    if (m_eState == State_Idle && m_pUnk70->IsSet(2) && (m_pUnk70->m_Values[0] & 0xE00) == 0x800)
        bShow = TTRUE;
    Unk7F138F9C(bShow);
}

void APropCoconuke::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (m_eState != State_Falling)
        m_pExplosion->Unk7F0C4B9C(a_pEntity, a_rPacket);
}

void APropCoconuke::Unk7F138CD8()
{
    m_pUnk70->m_Values[0] &= ~0x100;
    m_eState = State_Idle;
    Unk7F0CC2B0(TFALSE);
    Unk7F0C2134(0);
    TVector4 vPosition = m_oTransform.GetTranslation();
    vPosition.y -= m_vUnk50.y;
    Unk7F138DA4(vPosition);
    m_pExplosion->Unk7F0C4B90();
    m_bActive = TFALSE;
}

void APropCoconuke::Unk7F138DA4(const TVector4 &a_rcPosition)
{
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    oMatrix.GetTranslation() = a_rcPosition;
    if (m_bHasEffect && m_oEffect.IsActive()) {
        m_oEffect.Unk7F093670(oMatrix);
        fn_7F0159FC(m_iSoundID, m_oTransform.GetTranslation(), -1, -1.0f);
    }
}

void APropCoconuke::Unk7F138EA0(const TVector4 &a_rcPos, const TVector4 &a_rcDir, TFLOAT a_fTime)
{
    Unk7F0C289C(TMatrix44::IDENTITY);
    Unk7F0C2838(a_rcPos);
    Unk7F0CC2B0(TTRUE);
    Unk7F0C2134(1);
    m_vVelocity = a_rcDir;
    m_iUnk60 = 0;
    ((TUnk7F13509CData *)Unk7F0C2974())->m_iUnk8C = 0;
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
