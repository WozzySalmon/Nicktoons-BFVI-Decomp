// Unit 0x7F0CBD78-0x7F0CC468: AVisibleEntity, an entity with a model.
#include <new>
#include "game/AModelInstance.h"
#include "game/AVisibleEntity.h"
#include "game/AAnimationPoseFactory.h"
#include "toshi/TString8.h"

TDEFINE_CLASS_NORUNTIME(AVisibleEntity, ABaseEntity, 0x0, 1);

AVisibleEntity::AVisibleEntity()
    : m_pModelComponent(TNULL), m_pUnk94(TNULL), m_pUnk98(TNULL), m_oUnk9C(this), m_bVisibilityChanged(TTRUE)
{
    AVisibleEntity::SetVisible(TTRUE);
    m_pFlags->m_uFlags |= 0x40000;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}

AVisibleEntity::~AVisibleEntity()
{
    delete m_pUnk94;
    delete m_pModelComponent;
    delete m_pUnk98;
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
    AAnimationPoseList *pPoses = AAnimationPoseFactory::ms_pSingleton->GetPoseList(m_pTypeData->m_strName, m_pModelComponent->m_pModelInstance->m_pUnk44);
    m_pUnk94 = new AEntityPoseController(this, pPoses);
}

void AVisibleEntity::CreateModelComponent()
{
    m_pModelComponent = new AEntityModelComponent(this, GetModelName());
}

void AVisibleEntity::CreateStateComponent()
{
    m_pUnk98 = new AEntityStateComponent(this);
}

void AVisibleEntity::CreateFXBreakpointComponent()
{
    m_oUnk9C.Initialize(GetModelName());
}

void AVisibleEntity::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pUnk94)
        m_pUnk94->Tick(a_fDeltaTime);
    if (m_pModelComponent) {
        if (m_bVisibilityChanged) {
            m_bVisibilityChanged = TFALSE;
            AModelInstance *pModel = m_pModelComponent->m_pModelInstance;
            pModel->SetVisible(IsFlagged(0x4));
        }
        m_pModelComponent->Tick(a_fDeltaTime);
    }
    m_oUnk9C.Tick(a_fDeltaTime);
    if (m_pUnk98)
        m_pUnk98->Tick(a_fDeltaTime);
    ABaseEntity::Tick(a_fDeltaTime);
}

void AVisibleEntity::PreRenderUpdate()
{
    if (IsFlagged(0x8000))
        m_pModelComponent->SetTransform(m_oMatrix);
}

void AVisibleEntity::OnLODChanging(TINT a_iUnk)
{
    if (!(a_iUnk & 0x800)) {
        m_pModelComponent->m_pModelInstance->SetVisible(TFALSE);
    } else {
        AModelInstance *pModel = m_pModelComponent->m_pModelInstance;
        pModel->SetVisible(IsFlagged(0x4));
        if (IsFlagged(0x4))
            m_pModelComponent->SetTransform(m_oMatrix);
    }
}

void AVisibleEntity::SetVisible(TBOOL a_bVisible)
{
    if (a_bVisible)
        m_pFlags->m_uFlags |= 0x4;
    else
        m_pFlags->m_uFlags &= ~0x4;
    if (m_pModelComponent) {
        m_pModelComponent->m_pModelInstance->SetVisible(a_bVisible);
        if (a_bVisible)
            m_pModelComponent->SetTransform(m_oMatrix);
    } else {
        m_bVisibilityChanged = TTRUE;
    }
    m_oUnk9C.SetVisible(a_bVisible);
}

inline AEntityModelComponent *AVisibleEntity::GetModelComponent() { return m_pModelComponent; }
inline AEntityPoseController *AVisibleEntity::GetPoseController() { return m_pUnk94; }
inline AEntityStateComponent *AVisibleEntity::GetStateComponent() { return m_pUnk98; }
inline AFXBreakpointComponent *AVisibleEntity::GetFXBreakpointComponent() { return &m_oUnk9C; }
