// AUsePrompt, a button's picture below an entity.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/ABaseEntity.h"
#include "game/ARenderer.h"
#include "game/AUsePrompt.h"
#include "game/ACollisionManager2.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/AUsePromptManager.h"
#include "toshi/T2GUI.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector2.h"

// How far the pictures are up and to the left.
extern TINT g_iSafeAreaTop;
extern TINT g_iSafeAreaLeft;

AUsePrompt::AUsePrompt()
    : m_pOwner(TNULL), m_oElement(48, 1.0f)
{
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oElement);
    m_oElement.SetGroups(1);
    m_oElement.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_MIDDLECENTER);
    Hide();
}

AUsePrompt::~AUsePrompt()
{
}

void AUsePrompt::Hide()
{
    m_oElement.SetAlpha(0.75f);
    m_oElement.SetVisible(TFALSE);
    m_pOwner = TNULL;
}

void AUsePrompt::Update(TFLOAT a_fDeltaTime)
{
    if (!m_pOwner || (m_pOwner->GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High) {
        m_oElement.Hide();
        return;
    }
    TVector4 vPosition = m_pOwner->GetPosition();
    vPosition.y -= m_pOwner->m_oVec50.y * 2.0f;
    if (!TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->IsPointInsideFrustum(vPosition)) {
        m_oElement.Hide();
        return;
    }
    {
        TVector4 vCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
        TVector4 vDirection = vPosition - vCamera;
        TFLOAT fDistance = vDirection.Magnitude();
        if (!(fDistance > 0.0f))
            return;
        vDirection.Divide(fDistance);
        ACollisionManager2 *pWorld = TSingleton<ACollisionManager2>::ms_pSingleton;
        if (pWorld->CollideRaySolidFast(vCamera, vDirection, fDistance, m_pOwner->GetCollisionObject(), &AUsePromptManager::ms_pSingleton->m_oFunctor, 2, -177, 39)) {
            m_oElement.Hide();
            return;
        }
    }
    m_oElement.Show();
    TVector2 vScreen;
    ARenderer::ms_pSingleton->ConvertWorldToScreenClipped(vPosition, vScreen, 0.0f, 0.0f, 0.0f, 0.0f);
    TRenderInterface::DisplayParams *pDisplay = TRenderInterface::GetSingleton()->GetCurrentDisplayParams();
    TINT iWidth = pDisplay->m_iWidth;
    TINT iHeight = pDisplay->m_iHeight;
    TFLOAT fWidth, fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fDW = iWidth;
    TFLOAT fX = (TINT)vScreen.x * fWidth / fDW;
    TFLOAT fDH = iHeight;
    TFLOAT fY = (TINT)vScreen.y * fHeight / fDH;
    m_oElement.m_oTransform.SetTranslation(fX - g_iSafeAreaLeft, fY - g_iSafeAreaTop);
}

// Left out by the linker; their constants are still there.
static TSTRIPPED TFLOAT AUsePrompt_Stripped(TFLOAT a_fValue) { return (a_fValue + 5.0f) * 0.7f + a_fValue * 20.0f + a_fValue * a_fValue * 1.167f; }
static TSTRIPPED TFLOAT AUsePrompt_Stripped2() { return -1.0f; }
