// Unit 0x7F14AA7C-0x7F14ADCC: APathfindingComponent, as in OpenToshi.
#include <new>
#include "toshi/TMemory.h"
#include "game/APathfindingComponent.h"
#include "game/AAINavigator.h"
#include "game/AAIPathFinder.h"
#include "game/AAISteer.h"

void APathfindingComponent::Obstruction::Reset()
{
    m_pObject = TNULL;
    m_vNormal = TVector4::VEC_ZERO;
}

APathfindingComponent::APathfindingComponent(ABaseEntity *a_pEntity, AGndMotorComponent *a_pMotor)
    : AEntityComponent(a_pEntity), m_pMotor(a_pMotor), m_iCollisionFlags(0), m_uiFlags(0), m_fJumpSpeed(0.0f)
{
    m_pMoveProbe = new AAIMoveProbe(a_pEntity);
    m_pSteer = new AAISteer(a_pEntity);
    m_pPathFinder = new AAIPathFinder(a_pEntity);
    m_pNavigator = new AAINavigator(a_pEntity);
    m_oObstruction.Reset();
}

APathfindingComponent::~APathfindingComponent()
{
    if (m_pMoveProbe)
        delete m_pMoveProbe;
    if (m_pSteer)
        delete m_pSteer;
    if (m_pPathFinder)
        delete m_pPathFinder;
    if (m_pNavigator)
        delete m_pNavigator;
}

void APathfindingComponent::ResetComponent()
{
    m_pMoveProbe->ResetComponent();
    m_pSteer->ResetComponent();
    m_pPathFinder->ResetComponent();
    m_pNavigator->ResetComponent();
}

void APathfindingComponent::Tick(TFLOAT a_fDeltaTime)
{
    m_pMoveProbe->Tick(a_fDeltaTime);
    m_pSteer->Tick(a_fDeltaTime);
    m_pPathFinder->Tick(a_fDeltaTime);
    m_pNavigator->Tick(a_fDeltaTime);
}

// The original's last constant, -1.0f, is read by no code: a constant of a
// function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT APathfindingComponent_StrippedConstant()
{
    return -1.0f;
}
