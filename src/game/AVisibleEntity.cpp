// Unit 0x7F0CBD78-0x7F0CC468: AVisibleEntity, an entity with a model.
#include <new>
#include "game/AModelInstance.h"
#include "game/AVisibleEntity.h"
#include "game/AAnimationPoseFactory.h"
#include "toshi/TString8.h"

TDEFINE_CLASS_NORUNTIME(AVisibleEntity, ABaseEntity, 0x0, 1);

AVisibleEntity::AVisibleEntity()
    : m_pModelComponent(TNULL), m_pPoseController(TNULL), m_pStateComponent(TNULL), m_oFXBreakpoints(this), m_bVisibilityChanged(TTRUE)
{
    AVisibleEntity::SetVisible(TTRUE);
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_HasModel;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}

AVisibleEntity::~AVisibleEntity()
{
    delete m_pPoseController;
    delete m_pModelComponent;
    delete m_pStateComponent;
}

void AVisibleEntity::Create()
{
    ABaseEntity::Create();
    CreateModelComponent();
    CreatePoseController();
    CreateStateComponent();
    CreateFXBreakpointComponent();
}

void AVisibleEntity::CreatePoseController()
{
    AAnimationPoseList *pPoses = AAnimationPoseFactory::ms_pSingleton->GetPoseList(m_pTypeData->m_strName, m_pModelComponent->m_pModelInstance->m_pModel);
    m_pPoseController = new AEntityPoseController(this, pPoses);
}

void AVisibleEntity::CreateModelComponent()
{
    m_pModelComponent = new AEntityModelComponent(this, GetModelName());
}

void AVisibleEntity::CreateStateComponent()
{
    m_pStateComponent = new AEntityStateComponent(this);
}

void AVisibleEntity::CreateFXBreakpointComponent()
{
    m_oFXBreakpoints.Initialize(GetModelName());
}

void AVisibleEntity::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pPoseController)
        m_pPoseController->Tick(a_fDeltaTime);
    if (m_pModelComponent) {
        if (m_bVisibilityChanged) {
            m_bVisibilityChanged = TFALSE;
            AModelInstance *pModel = m_pModelComponent->m_pModelInstance;
            pModel->SetVisible(IsFlagged(AEntityFlags::FLAG_Visible));
        }
        m_pModelComponent->Tick(a_fDeltaTime);
    }
    m_oFXBreakpoints.Tick(a_fDeltaTime);
    if (m_pStateComponent)
        m_pStateComponent->Tick(a_fDeltaTime);
    ABaseEntity::Tick(a_fDeltaTime);
}

void AVisibleEntity::PreRenderUpdate()
{
    if (IsFlagged(AEntityFlags::FLAG_Moved))
        m_pModelComponent->SetTransform(m_oMatrix);
}

void AVisibleEntity::OnLODChanging(TINT a_iLOD)
{
    if (!(a_iLOD & 0x800)) {
        m_pModelComponent->m_pModelInstance->SetVisible(TFALSE);
    } else {
        AModelInstance *pModel = m_pModelComponent->m_pModelInstance;
        pModel->SetVisible(IsFlagged(AEntityFlags::FLAG_Visible));
        if (IsFlagged(AEntityFlags::FLAG_Visible))
            m_pModelComponent->SetTransform(m_oMatrix);
    }
}

void AVisibleEntity::SetVisible(TBOOL a_bVisible)
{
    if (a_bVisible)
        m_pFlags->m_uFlags |= AEntityFlags::FLAG_Visible;
    else
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Visible;
    if (m_pModelComponent) {
        m_pModelComponent->m_pModelInstance->SetVisible(a_bVisible);
        if (a_bVisible)
            m_pModelComponent->SetTransform(m_oMatrix);
    } else {
        m_bVisibilityChanged = TTRUE;
    }
    m_oFXBreakpoints.SetVisible(a_bVisible);
}

inline AEntityModelComponent *AVisibleEntity::GetModelComponent() { return m_pModelComponent; }
inline AEntityPoseController *AVisibleEntity::GetPoseController() { return m_pPoseController; }
inline AEntityStateComponent *AVisibleEntity::GetStateComponent() { return m_pStateComponent; }
inline AFXBreakpointComponent *AVisibleEntity::GetFXBreakpointComponent() { return &m_oFXBreakpoints; }
