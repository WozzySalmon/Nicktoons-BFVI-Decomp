// Unit 0x7F02E010-0x7F02E5D8: AMovePCCamera (include/game/AMovePCCamera.h).
#include <new>
#include "game/ACharEntity.h"
#include "game/AMovePCCamera.h"
#include "game/AStaticCVars.h"
#include "game/ACollisionManager2.h"
#include "game/AGndMotorComponent.h"
#include "game/APlayerManager.h"
#include "toshi/TMemory.h"

TDEFINE_CLASS(AMovePCCamera, AFreeCamera, 0x10000, 16);

AMovePCCamera::AMovePCCamera() : m_pCharacter(TNULL), m_bWasVisible(TTRUE), m_bMotorEnabled(TTRUE) {}

AMovePCCamera::~AMovePCCamera() {}

void AMovePCCamera::Update(TFLOAT a_fDeltaTime)
{
    UpdateSpeed();
    AFreeCamera::Update(a_fDeltaTime);
    if (m_pCharacter) {
        TVector4 vPosition;
        if (GetTarget(vPosition)) {
            m_pCharacter->SetPosition(vPosition);
            m_pCharacter->SetVisible(TTRUE);
        } else {
            m_pCharacter->SetVisible(TFALSE);
        }
    }
}

void AMovePCCamera::Release()
{
    if (APlayerManager::IsSingletonCreated() == TTRUE) {
        TVector4 vPosition;
        if (GetTarget(vPosition))
            m_pCharacter->SetPosition(vPosition);
        else
            m_pCharacter->SetPosition(GetMatrix().GetTranslation() + GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD) * 1.0f);
        APlayerManager::ms_pSingleton->SetTrapped(0);
        m_pCharacter->GetMotor()->m_bEnabled = m_bMotorEnabled;
        m_pCharacter->SetVisible(m_bWasVisible);
        m_pCharacter = TNULL;
    }
}

TBOOL AMovePCCamera::GetTarget(TVector4 &a_rvPosition)
{
    const TVector4 &rcDirection = GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
    const TVector4 &rcPosition = GetMatrix().GetTranslation();
    TFLOAT fDistance = 100.0f;
    TBOOL bHit = ACollisionManager2::GetSingleton()->CollideRaySolidFast(rcPosition, rcDirection, fDistance, m_pCharacter->GetCollisionObject(), TNULL, 0, -0xB1, 0x27) != TNULL;
    if (bHit) {
    TVector4 vTarget = rcPosition + rcDirection * fDistance;
    a_rvPosition = vTarget;
    a_rvPosition.y -= 0.2f;
        return TTRUE;
    }
    return TFALSE;
}

void AMovePCCamera::UpdateSpeed() { SetSpeed(AStaticCVars::cvMovePCCameraSpeed.GetFloat()); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AMovePCCamera_Stripped()
{
    return -1.0f;
}
