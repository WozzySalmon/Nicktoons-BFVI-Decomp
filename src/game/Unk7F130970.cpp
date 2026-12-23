// Unit 0x7F130970-0x7F130E24: APropFX, which plays a particle effect, with a sound.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "game/AInvisibleEntity.h"
#include "game/TUnk7F069E78.h"
#include "game/AFXCompositionInstance.h"
#include "game/TUnk7F0CFlags.h"

class APropFX : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropFX();
    virtual ~APropFX();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C27F0(TINT a_iUnk);
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    void StopEffect();

    // Bits of m_uiState.
    enum {
        STATE_PLAYED = 1,
        STATE_ON = 2,
        STATE_ONCE = 4
    };

    TUINT32 m_uiState;        // 0xA0
    TUINT8 m_aUnkA4[0xc];
    AFXCompositionInstance m_oEffect;   // 0xB0
    TINT m_iSoundID;          // 0x180
    TUINT8 m_aUnk184[0xc];
};

TINT fn_7F0158A8(const TCHAR *a_szName) __asm__("fn_7F0158A8");
void fn_7F0159FC(TINT a_iSoundID, const TVector4 *a_pPosition, TFLOAT a_fUnk, TINT a_iUnk) __asm__("fn_7F0159FC");

TClass *APropFX::GetClass() const { return &ms_oClass; }
TObject *APropFX::CreateTObject() { return (TObject *)new APropFX(); }
TObject *APropFX::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropFX(); }
void APropFX::InitialiseClass() {}
void APropFX::DeinitialiseClass() {}
TClass APropFX::ms_oClass("APropFX", &AInvisibleEntity::ms_oClass, APropFX::CreateTObject, APropFX::CreateTObjectInPlace,
                       APropFX::InitialiseClass, APropFX::DeinitialiseClass, 0x10000,
                       sizeof(APropFX), 16);

APropFX::APropFX()
    : m_uiState(0), m_iSoundID(-1)
{
    m_pFlags->m_uFlags |= 0x10000;
}

APropFX::~APropFX()
{
    StopEffect();
}

void APropFX::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AInvisibleEntity::Unk7F0C23A4(a_pProperties);

    TBOOL bOnce = TFALSE;
    a_pProperties->Unk7F0C8EF8(&bOnce, "StopAfterTriggered");
    if (bOnce == TTRUE)
        m_uiState |= STATE_ONCE;

    TBOOL bOn = TFALSE;
    a_pProperties->Unk7F0C8EF8(&bOn, "On");
    if (bOn == TTRUE)
        m_uiState |= STATE_ON;

    const TCHAR *szEffect;
    a_pProperties->Unk7F0C91C0(&szEffect, "EffectName");
    m_oEffect.Initialize(szEffect);

    const TCHAR *szSound = TNULL;
    a_pProperties->Unk7F0C910C(&szSound, "FXSoundID");
    if (TStringManager::String8Length(szSound) != 0)
        m_iSoundID = fn_7F0158A8(szSound);
}

void APropFX::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    AInvisibleEntity::Unk7F0C210C(a_fDeltaTime);
    m_oEffect.Update(a_fDeltaTime);

    TUINT32 uiFlags = m_pFlags->m_uFlags & 0xE00;
    if (uiFlags == 0x400 || uiFlags == 0x800) {
        if (m_uiState & STATE_ON) {
            if (m_oEffect.IsFinished()) {
                if ((m_uiState & (STATE_PLAYED | STATE_ONCE)) != (STATE_PLAYED | STATE_ONCE)) {
                    m_oEffect.TriggerEffect(GetTransform());
                    m_uiState |= STATE_PLAYED;
                    if (m_iSoundID != -1)
                        fn_7F0159FC(m_iSoundID, &GetPosition(), -1.0f, -1);
                } else {
                    m_uiState &= ~(STATE_PLAYED | STATE_ON);
                }
            }
        } else if (!m_oEffect.IsFinished()) {
            m_oEffect.Stop();
        }
    }
}

void APropFX::Unk7F0C27F0(TINT a_iUnk)
{
    if (a_iUnk & 0x200) {
        StopEffect();
        m_uiState &= ~STATE_PLAYED;
    }
}

void APropFX::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    switch (a_rPacket.m_iUnk0) {
    case 1:
        if (!(m_uiState & STATE_ON))
            m_uiState |= STATE_ON;
        else
            m_uiState &= ~STATE_ON;
        break;
    case 11:
        m_uiState &= ~STATE_ON;
        break;
    case 16:
        m_uiState |= STATE_ON;
        break;
    }
}

void APropFX::StopEffect()
{
    if (!m_oEffect.IsFinished())
        m_oEffect.StopInstant();
}
