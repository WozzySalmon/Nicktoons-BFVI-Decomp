// Unit 0x7F130970-0x7F130E24: APropFX, which plays a particle effect, with a sound.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "game/AInvisibleEntity.h"
#include "game/AEntityParams.h"
#include "game/AFXCompositionInstance.h"
#include "game/AEntityFlags.h"

class APropFX : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropFX();
    virtual ~APropFX();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    void StopEffect();

    // Bits of m_uiState.
    enum {
        STATE_PLAYED = 1,
        STATE_ON = 2,
        STATE_ONCE = 4
    };

    TUINT32 m_uiState;        // 0xA0
    AFXCompositionInstance m_oEffect;   // 0xB0
    TINT m_iSoundID;          // 0x180
};

TINT FindSound(const TCHAR *a_szName) __asm__("FindSound__FPCc");
void PlaySoundAtPosition(TINT a_iSoundID, const TVector4 *a_pPosition, TFLOAT a_fTrack, TINT a_iDistanceSq) __asm__("PlaySoundAtPosition__FiRC8TVector4if");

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
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_FX;
}

APropFX::~APropFX()
{
    StopEffect();
}

void APropFX::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);

    TBOOL bOnce = TFALSE;
    a_pProperties->GetBoolValue(&bOnce, "StopAfterTriggered");
    if (bOnce == TTRUE)
        m_uiState |= STATE_ONCE;

    TBOOL bOn = TFALSE;
    a_pProperties->GetBoolValue(&bOn, "On");
    if (bOn == TTRUE)
        m_uiState |= STATE_ON;

    const TCHAR *szEffect;
    a_pProperties->GetString(&szEffect, "EffectName");
    m_oEffect.Initialize(szEffect);

    const TCHAR *szSound = TNULL;
    a_pProperties->GetValue(&szSound, "FXSoundID");
    if (TStringManager::String8Length(szSound) != 0)
        m_iSoundID = FindSound(szSound);
}

void APropFX::Tick(TFLOAT a_fDeltaTime)
{
    AInvisibleEntity::Tick(a_fDeltaTime);
    m_oEffect.Update(a_fDeltaTime);

    TUINT32 uiFlags = m_pFlags->m_uFlags & AEntityFlags::LOD_Mask;
    if (uiFlags == 0x400 || uiFlags == 0x800) {
        if (m_uiState & STATE_ON) {
            if (m_oEffect.IsFinished()) {
                if ((m_uiState & (STATE_PLAYED | STATE_ONCE)) != (STATE_PLAYED | STATE_ONCE)) {
                    m_oEffect.TriggerEffect(GetTransform());
                    m_uiState |= STATE_PLAYED;
                    if (m_iSoundID != -1)
                        PlaySoundAtPosition(m_iSoundID, &GetPosition(), -1.0f, -1);
                } else {
                    m_uiState &= ~(STATE_PLAYED | STATE_ON);
                }
            }
        } else if (!m_oEffect.IsFinished()) {
            m_oEffect.Stop();
        }
    }
}

void APropFX::OnLODChanging(TINT a_iLOD)
{
    if (a_iLOD & 0x200) {
        StopEffect();
        m_uiState &= ~STATE_PLAYED;
    }
}

void APropFX::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    switch (a_rPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_Trigger:
        if (!(m_uiState & STATE_ON))
            m_uiState |= STATE_ON;
        else
            m_uiState &= ~STATE_ON;
        break;
    case AEntityIOPacket::MESSAGE_TurnOff:
        m_uiState &= ~STATE_ON;
        break;
    case AEntityIOPacket::MESSAGE_TurnOn:
        m_uiState |= STATE_ON;
        break;
    }
}

void APropFX::StopEffect()
{
    if (!m_oEffect.IsFinished())
        m_oEffect.StopInstant();
}
