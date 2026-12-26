// Unit 0x7F0785C0-0x7F078F7C: the location icon
// (include/game/ALocationIcon.h), from Nicktoons Unite!'s game/ALocationIcon.cpp.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ALocationIcon.h"
#include "game/APlayerEntity.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/ARenderer.h"
#include "toshi/T2GUIPolygon.h"
#include "toshi/T2GUIRectangle.h"
#include "game/AGUIManager.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "toshi/TMathConstants.h"


ALocationIcon::ALocationIcon()
{
    m_pOwner = TNULL;
    m_bCanBeSeen = TFALSE;
    m_fScale = 1.0f;
    m_fUnused70 = 0.1f;
    m_iGroups = 1;

    m_pArrow = new T2GUIPolygon();
    m_pArrow->CreateBuffers(4);
    AddChildTail(m_pArrow);
    SetArrowColour(0xFFFFFFFF);

    m_pIcon = new T2GUIRectangle();
    m_pIcon->Create(0.0f, 0.0f);
    m_pIcon->SetColour(0xFFFFFFFF);
    AddChildTail(m_pIcon);

    TVector2 vSize(30.0f, 50.0f);
    m_fSize = vSize.y;
    SetDimensions(vSize.y, vSize.y);
    SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_MIDDLECENTER);
    UpdateShape(0.0f);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(this);
    ShowPictures(TFALSE);
    Hide();
}

ALocationIcon::~ALocationIcon()
{
    m_pArrow->RemoveSelf();
    delete m_pArrow;
    m_pIcon->RemoveSelf();
    delete m_pIcon;
    RemoveSelf();
}

void ALocationIcon::SetIcon(const TCHAR *a_szName)
{
    T2GUITextureSection *pSection;
    if (!m_pArrow->m_pMaterial) {
        pSection = T2GUITextureSectionManager::GetTextureSection("LocationIcon");
        m_pArrow->m_pMaterial = pSection->m_pMaterial;
        TVector2 *pUVs = m_pArrow->m_pUVs;
        pUVs[0].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
        pUVs[1].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
        pUVs[2].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
        pUVs[3].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
    }

    pSection = T2GUITextureSectionManager::GetTextureSection(a_szName);
    m_fIconWidth = (pSection->m_iRight - pSection->m_iLeft) * 0.6f;
    m_fIconHeight = (pSection->m_iBottom - pSection->m_iTop) * 0.6f;
    m_pIcon->Create(m_fIconWidth, m_fIconHeight);
    m_pIcon->SetMaterial(pSection, TFALSE);
}

void ALocationIcon::SetOwner(APlayerEntity *a_pOwner)
{
    m_pOwner = a_pOwner;
    if (!a_pOwner)
        ShowPictures(TFALSE);
    else
        SetIcon(a_pOwner->GetIconSection());
}

void ALocationIcon::UpdateShape(TFLOAT a_fAngle)
{
    TVector2 *pCorners = m_pArrow->m_pPoints;
    pCorners[0].Set(m_fScale * -7.5f, m_fScale * 10.0f);
    pCorners[1].Set(m_fScale * 7.5f, m_fScale * 10.0f);
    pCorners[2].Set(m_fScale * -7.5f, m_fScale * 15.0f + m_fScale * 10.0f);
    pCorners[3].Set(m_fScale * 7.5f, m_fScale * 15.0f + m_fScale * 10.0f);
    for (TINT i = 0; i < 4; i++)
        pCorners[i].Rotate(a_fAngle);
    m_fSize = TMath::Max(m_fScale * 15.0f * 2.0f, (m_fScale * 15.0f + m_fScale * 10.0f) * 2.0f);
    SetDimensions(m_fSize, m_fSize);
    m_pIcon->SetDimensions(m_fIconWidth * m_fScale, m_fIconHeight * m_fScale);
}

void ALocationIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pOwner && m_bCanBeSeen) {
        if (m_bHiddenFrame) {
            SetVisible(TFALSE);
            m_bHiddenFrame = TFALSE;
        } else if (m_pOwner->m_bInDeathZone) {
            SetVisible(TFALSE);
        } else {
            SetVisible(m_bCanBeSeen);
            if ((m_pOwner->GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High) {
                m_fScale = 1.0f;
                UpdateShown(a_fDeltaTime);
            } else {
                m_fScale = 0.8f;
                UpdateHidden(a_fDeltaTime);
            }
        }
    }
}

void ALocationIcon::UpdatePosition()
{
    TVector2 vScreen;
    TVector4 vPos = m_pOwner->GetEyePosition();
    vPos.y -= 0.5f;
    TINT iRegion = ARenderer::ms_pSingleton->ConvertWorldToScreenClipped(vPos, vScreen, m_fSize * 0.5f, m_fSize * 0.5f, m_fSize * 0.5f, m_fSize * 0.5f);
    static TFLOAT s_fQuarterPi = g_fHalfPi * 0.5f;
    switch (iRegion) {
    case ARenderer::REGION_OnScreen:
    case ARenderer::REGION_Bottom:
        UpdateShape(0.0f);
        break;
    case ARenderer::REGION_Left:
        UpdateShape(-g_fHalfPi);
        break;
    case ARenderer::REGION_Right:
        UpdateShape(g_fHalfPi);
        break;
    case ARenderer::REGION_Top:
        UpdateShape(-g_fPi);
        break;
    case ARenderer::REGION_TopLeft:
        UpdateShape(-g_fHalfPi - s_fQuarterPi);
        break;
    case ARenderer::REGION_TopRight:
        UpdateShape(g_fHalfPi + s_fQuarterPi);
        break;
    case ARenderer::REGION_BottomLeft:
        UpdateShape(-s_fQuarterPi);
        break;
    case ARenderer::REGION_BottomRight:
        UpdateShape(s_fQuarterPi);
        break;
    default:
        ShowPictures(TFALSE);
        break;
    }
    TRenderInterface::DisplayParams *pDisplay = TRenderInterface::GetSingleton()->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = fWidth / (TFLOAT)pDisplay->m_iWidth;
    TFLOAT fScaleY = fHeight / (TFLOAT)pDisplay->m_iHeight;
    vScreen.x *= fScaleX;
    vScreen.y *= fScaleY;
    SetTransform(vScreen.x, vScreen.y, 0.0f);
}

void ALocationIcon::UpdateShown(TFLOAT a_fDeltaTime)
{
    ShowPictures(TTRUE);
    UpdatePosition();
}

void ALocationIcon::UpdateHidden(TFLOAT a_fDeltaTime)
{
    ShowPictures(TFALSE);
}

void ALocationIcon::Render()
{
    T2GUIElement::Render();
}

void ALocationIcon::SetArrowColour(TUINT32 a_uiColour)
{
    m_pArrow->SetColour(a_uiColour);
}

void ALocationIcon::ShowPictures(TBOOL a_bVisible)
{
    m_pArrow->SetVisible(a_bVisible);
    m_pIcon->SetVisible(a_bVisible);
}

// The original's last constant, -1.0f, belongs to no function left in the
// file.
static TSTRIPPED TFLOAT ALocationIcon_Stripped() { return -1.0f; }
