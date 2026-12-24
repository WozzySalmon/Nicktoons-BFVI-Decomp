// TUnk7F07A048, a button's picture below an entity.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/ABaseEntity.h"
#include "game/ARenderer.h"
#include "game/TUnk7F07A048.h"
#include "game/ACollisionManager2.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/TUnk80135250.h"
#include "game/T2GUI.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector2.h"

extern ACollisionManager2 *lbl_80135258 __asm__("lbl_80135258");
// How far the pictures are up and to the left.
extern TINT lbl_80135228 __asm__("lbl_80135228");
extern TINT lbl_8013522C __asm__("lbl_8013522C");

TUnk7F07A048::TUnk7F07A048()
    : m_pOwner(TNULL), m_oElement(48, 1.0f)
{
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oElement);
    m_oElement.SetUnk50(1);
    m_oElement.SetAnchors(0, 4);
    Unk7F07A128();
}

TUnk7F07A048::~TUnk7F07A048()
{
}

void TUnk7F07A048::Unk7F07A128()
{
    m_oElement.SetAlpha(0.75f);
    m_oElement.SetVisible(TFALSE);
    m_pOwner = TNULL;
}

void TUnk7F07A048::Update(TFLOAT a_fDeltaTime)
{
    if (!m_pOwner || (m_pOwner->GetFlags() & 0xE00) != 0x800) {
        m_oElement.Hide();
        return;
    }
    TVector4 vPosition = m_pOwner->GetPosition();
    vPosition.y -= m_pOwner->m_oVec50.y * 2.0f;
    if (!lbl_80135134->GetCurrentCamera()->IsPointInsideFrustum(vPosition)) {
        m_oElement.Hide();
        return;
    }
    {
        TVector4 vCamera = lbl_80135134->GetCurrentCamera()->GetMatrix().GetTranslation();
        TVector4 vDirection = vPosition - vCamera;
        TFLOAT fDistance = vDirection.Magnitude();
        if (!(fDistance > 0.0f))
            return;
        vDirection.Divide(fDistance);
        ACollisionManager2 *pWorld = lbl_80135258;
        if (pWorld->CollideRaySolidFast(vCamera, vDirection, fDistance, m_pOwner->GetCollisionObject(), &lbl_80135250->m_oFunctor, 2, -177, 39)) {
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
    lbl_80135760->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fDW = iWidth;
    TFLOAT fX = (TINT)vScreen.x * fWidth / fDW;
    TFLOAT fDH = iHeight;
    TFLOAT fY = (TINT)vScreen.y * fHeight / fDH;
    m_oElement.m_oTransform.SetTranslation(fX - lbl_8013522C, fY - lbl_80135228);
}

// Left out by the linker; their constants are still there.
static TSTRIPPED TFLOAT TUnk7F07A048_Stripped(TFLOAT a_fValue) { return (a_fValue + 5.0f) * 0.7f + a_fValue * 20.0f + a_fValue * a_fValue * 1.167f; }
static TSTRIPPED TFLOAT TUnk7F07A048_Stripped2() { return -1.0f; }
