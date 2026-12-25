// APickupSolid, the base of the pickups that go away after a while
// (OpenToshi's).
#include <new>
#include "game/APickupSolid.h"
#include "toshi/TTextureNames.h"

TDEFINE_CLASS_NORUNTIME(APickupSolid, APickup, 0x10000, 1);

APickupSolid::APickupSolid(TINT a_iPickupType, TINT a_iShadow, TFLOAT a_fUnused) : APickup(a_iPickupType, a_iShadow, 0)
{
    m_fDyingTime = 3.0f;
    m_fDyingTimer = 0.0f;
    m_fFlashTimer = 0.0f;
    m_uiFlashes = 5;
    m_uiPickupFlags |= SOLIDFLAG_Opaque;
}

void APickupSolid::Show()
{
    m_uiPickupFlags &= ~SOLIDFLAG_Dying;
    m_uiPickupFlags |= SOLIDFLAG_Opaque;
    m_fDyingTime = 3.0f;
    m_fDyingTimer = 0.0f;
    m_fFlashTimer = 0.0f;
    m_uiFlashes = 5;
    SetAlpha(1.0f);
    APickup::Show();
}

void APickupSolid::Tick(TFLOAT a_fDeltaTime)
{
    APickup::Tick(a_fDeltaTime);
    if (m_uiPickupFlags & SOLIDFLAG_Dying) {
        m_fDyingTimer -= a_fDeltaTime;
        if (m_fDyingTimer <= 0.0f) {
            switch (m_uiPickupState) {
            case PICKUPSTATE_Idle:
                m_uiPickupState = PICKUPSTATE_Fading;
                break;
            case PICKUPSTATE_Fading:
                UpdateFlashes(a_fDeltaTime);
                break;
            }
        }
    }
}

void APickupSolid::Drop(ABaseEntity *a_pEntity, const TVector4 &a_rcVelocity)
{
    APickup::Drop(a_pEntity, a_rcVelocity);
    Unk7F13CA20();
}

void APickupSolid::OnCollected()
{
    APickup::OnCollected();
    Unk7F13CA24();
}

void APickupSolid::OnDropFinished()
{
    Unk7F13CA24();
}

void APickupSolid::StartDying()
{
    m_uiPickupFlags |= SOLIDFLAG_Dying;
    m_fDyingTimer = m_fDyingTime = GetDyingTime();
    m_uiFlashes = GetNumFlashes();
    m_fFlashTimer = 0.1f;
}

void APickupSolid::UpdateFlashes(TFLOAT a_fDeltaTime)
{
    if (m_uiFlashes != 0) {
        m_fFlashTimer -= a_fDeltaTime;
        if (m_uiPickupFlags & SOLIDFLAG_Opaque) {
            SetAlpha(1.0f);
            if (m_fFlashTimer <= 0.0f) {
                m_uiPickupFlags &= ~SOLIDFLAG_Opaque;
                m_fFlashTimer = 0.1f;
            }
        } else {
            SetAlpha(0.1f);
            if (m_fFlashTimer <= 0.0f) {
                m_uiPickupFlags |= SOLIDFLAG_Opaque;
                m_fFlashTimer = 0.1f;
                m_uiFlashes--;
            }
        }
    } else {
        SetVisible(TFALSE);
        SetHash(0);
        Hide();
    }
}

void APickupSolid::Unk7F13CA20() {}

void APickupSolid::Unk7F13CA24() {}

inline TINT APickupSolid::GetAmount() { return 0; }
inline TFLOAT APickupSolid::GetDyingTime() { return 0.0f; }
inline TINT APickupSolid::GetNumFlashes() { return 0; }
inline void APickupSolid::SetAlpha(TFLOAT a_fAlpha) { m_fAlpha = a_fAlpha; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APickupSolid_Stripped()
{
    return -1.0f;
}
