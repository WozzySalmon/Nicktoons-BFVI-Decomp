// AEntityIcon, an icon above an entity.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABaseEntity.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/ARenderer.h"
#include "game/AEntityIcon.h"
#include "game/AGUIManager.h"
#include "toshi/TMath.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "toshi/TMathConstants.h"


AEntityIcon::AEntityIcon()
{
    m_pOwner = TNULL;
    m_fPictureWidth = 0.0f;
    m_fPictureHeight = 0.0f;
    m_bTurns = TTRUE;
    SetGroups(1);
    SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_MIDDLECENTER);
    m_oPicture.CreateBuffers(4);
    m_oPicture.SetColour(0xFFFFFFFF);
    AddChildTail(&m_oPicture);
    Hide();
}

AEntityIcon::~AEntityIcon()
{
    RemoveSelf();
}

void AEntityIcon::SetOwner(ABaseEntity *a_pOwner)
{
    if (m_pOwner == TNULL)
        m_bTurns = TTRUE;
    m_pOwner = a_pOwner;
}

void AEntityIcon::SetIcon(const TCHAR *a_szName)
{
    T2GUIPolygon &rPicture = m_oPicture;
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(a_szName);
    rPicture.m_pMaterial = pSection->m_pMaterial;
    TVector2 *pUVs = rPicture.m_pUVs;
    pUVs[0].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
    pUVs[1].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
    pUVs[2].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
    pUVs[3].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
    m_fPictureWidth = pSection->GetWidth();
    m_fPictureHeight = pSection->GetHeight();
    SetDimensions(m_fPictureWidth, m_fPictureHeight);
    UpdateShape();
    rPicture.m_bHasDimensions = TFALSE;
}

void AEntityIcon::UpdateShape()
{
    TVector2 *pCorners = m_oPicture.m_pPoints;
    pCorners[0].Set(-m_fPictureWidth * 0.5f, -m_fPictureHeight * 0.5f);
    pCorners[1].Set(m_fPictureWidth * 0.5f, -m_fPictureHeight * 0.5f);
    pCorners[2].Set(-m_fPictureWidth * 0.5f, m_fPictureHeight * 0.5f);
    pCorners[3].Set(m_fPictureWidth * 0.5f, m_fPictureHeight * 0.5f);
    if (m_bTurns == TTRUE) {
        for (TINT i = 0; i < 4; i++)
            pCorners[i].Rotate(-g_fHalfPi);
    }
}

void AEntityIcon::Update(TFLOAT a_fDeltaTime)
{
    if (m_pOwner->IsFlagged(AEntityFlags::FLAG_Visible)) {
        if ((m_pOwner->GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High) {
            if (IsVisible()) {
                SetVisible(TFALSE);
                m_oPicture.Hide();
            }
        } else {
            if (!IsVisible()) {
                SetVisible(TTRUE);
                m_oPicture.Show();
            }
            UpdatePosition();
        }
    }
}

void AEntityIcon::UpdatePosition()
{
    TVector2 vScreen;
    TVector4 vPosition = m_pOwner->GetPosition();
    vPosition.y -= m_pOwner->m_oVec50.y;
    TINT iRegion = ARenderer::ms_pSingleton->ConvertWorldToScreenClipped(vPosition, vScreen, 0.0f, 0.0f, 0.0f, 0.0f);
    if (m_bTurns == TTRUE)
        Turn(iRegion);
    TRenderInterface::DisplayParams *pDisplay = TRenderInterface::GetSingleton()->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = fWidth / (TFLOAT)pDisplay->m_iWidth;
    TFLOAT fScaleY = fHeight / (TFLOAT)pDisplay->m_iHeight;
    vScreen.x *= fScaleX;
    vScreen.y *= fScaleY;
    TFLOAT fHalfSize = TMath::Max(m_fPictureHeight, m_fPictureWidth) * 0.5f;
    TFLOAT fX = vScreen.x;
    TFLOAT fY = vScreen.y;
    fX = TMath::Min(fX, fWidth - fHalfSize);
    fX = TMath::Max(fX, fHalfSize);
    fY = TMath::Min(fY, fHeight - fHalfSize);
    fY = TMath::Max(fY, fHalfSize);
    SetTransform(fX, fY, 0.0f);
}

void AEntityIcon::Turn(TINT a_iRegion)
{
    static TFLOAT s_fQuarterPi = g_fHalfPi * 0.5f;
    TFLOAT fAngle = 0.0f;
    switch (a_iRegion) {
    case ARenderer::REGION_OnScreen:
    case ARenderer::REGION_Bottom:
        fAngle = 0.0f;
        break;
    case ARenderer::REGION_Left:
        fAngle = -g_fHalfPi;
        break;
    case ARenderer::REGION_Right:
        fAngle = g_fHalfPi;
        break;
    case ARenderer::REGION_Top:
        fAngle = -g_fPi;
        break;
    case ARenderer::REGION_TopLeft:
        fAngle = -g_fHalfPi - s_fQuarterPi;
        break;
    case ARenderer::REGION_TopRight:
        fAngle = g_fHalfPi + s_fQuarterPi;
        break;
    case ARenderer::REGION_BottomLeft:
        fAngle = -s_fQuarterPi;
        break;
    case ARenderer::REGION_BottomRight:
        fAngle = s_fQuarterPi;
        break;
    }
    UpdateShape();
    TVector2 *pCorners = m_oPicture.m_pPoints;
    for (TINT i = 0; i < 4; i++)
        pCorners[i].Rotate(fAngle);
}
