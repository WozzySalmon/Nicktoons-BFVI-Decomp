// Unit 0x7F0785C0-0x7F078F7C: the location icon
// (include/game/TUnk7F0785C0.h), from Nicktoons Unite!'s game/Unk7F21B410.cpp.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/TUnk7F0785C0.h"
#include "game/APlayerEntity.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F02EB14.h"
#include "game/TUnk7F18D968.h"
#include "game/TUnk7F18DC14.h"
#include "game/TUnk80135224.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"

extern const TFLOAT lbl_80136CAC; // pi
extern const TFLOAT lbl_80136CB0; // half pi
extern TUnk7F02EB14 *lbl_80135138 __asm__("lbl_80135138");
extern TUnk80135224 *lbl_80135224;

TUnk7F0785C0::TUnk7F0785C0()
{
    m_pOwner = TNULL;
    m_bUnk74 = TFALSE;
    m_fScale = 1.0f;
    m_fUnk70 = 0.1f;
    m_iUnk50 = 1;

    m_pArrow = new TUnk7F18D968();
    m_pArrow->Unk7F18DA20(4);
    AddChildTail(m_pArrow);
    SetArrowColour(0xFFFFFFFF);

    m_pIcon = new TUnk7F18DC14();
    m_pIcon->Unk7F18DC94(0.0f, 0.0f);
    m_pIcon->SetColour(0xFFFFFFFF);
    AddChildTail(m_pIcon);

    TVector2 vSize(30.0f, 50.0f);
    m_fSize = vSize.y;
    SetDimensions(vSize.y, vSize.y);
    SetAnchors(0, 4);
    UpdateShape(0.0f);
    lbl_80135224->Unk7F0676B4()->AddChildTail(this);
    ShowPictures(TFALSE);
    Hide();
}

TUnk7F0785C0::~TUnk7F0785C0()
{
    m_pArrow->RemoveSelf();
    delete m_pArrow;
    m_pIcon->RemoveSelf();
    delete m_pIcon;
    RemoveSelf();
}

void TUnk7F0785C0::SetIcon(const TCHAR *a_szName)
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
    m_pIcon->Unk7F18DC94(m_fIconWidth, m_fIconHeight);
    m_pIcon->Unk7F18DCA0(pSection, TFALSE);
}

void TUnk7F0785C0::SetOwner(APlayerEntity *a_pOwner)
{
    m_pOwner = a_pOwner;
    if (!a_pOwner)
        ShowPictures(TFALSE);
    else
        SetIcon(a_pOwner->Unk92());
}

void TUnk7F0785C0::UpdateShape(TFLOAT a_fAngle)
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

void TUnk7F0785C0::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pOwner && m_bUnk74) {
        if (m_bUnk78) {
            SetVisible(TFALSE);
            m_bUnk78 = TFALSE;
        } else if (m_pOwner->m_iUnk200) {
            SetVisible(TFALSE);
        } else {
            SetVisible(m_bUnk74);
            if ((m_pOwner->GetFlags() & 0xE00) != 0x800) {
                m_fScale = 1.0f;
                Unk7F078E60(a_fDeltaTime);
            } else {
                m_fScale = 0.8f;
                Unk7F078E98(a_fDeltaTime);
            }
        }
    }
}

void TUnk7F0785C0::UpdatePosition()
{
    TVector2 vScreen;
    TVector4 vPos = m_pOwner->GetEyePosition();
    vPos.y -= 0.5f;
    TINT iRegion = lbl_80135138->Unk7F0303D8(vPos, vScreen, m_fSize * 0.5f, m_fSize * 0.5f, m_fSize * 0.5f, m_fSize * 0.5f);
    static TFLOAT s_fQuarterPi = lbl_80136CB0 * 0.5f;
    switch (iRegion) {
    case 0:
    case 4:
        UpdateShape(0.0f);
        break;
    case 1:
        UpdateShape(-lbl_80136CB0);
        break;
    case 2:
        UpdateShape(lbl_80136CB0);
        break;
    case 3:
        UpdateShape(-lbl_80136CAC);
        break;
    case 5:
        UpdateShape(-lbl_80136CB0 - s_fQuarterPi);
        break;
    case 6:
        UpdateShape(lbl_80136CB0 + s_fQuarterPi);
        break;
    case 7:
        UpdateShape(-s_fQuarterPi);
        break;
    case 8:
        UpdateShape(s_fQuarterPi);
        break;
    default:
        ShowPictures(TFALSE);
        break;
    }
    TRenderInterface::DisplayParams *pDisplay = TRenderInterface::GetSingleton()->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    lbl_80135224->Unk7F0676B4()->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = fWidth / (TFLOAT)pDisplay->m_iWidth;
    TFLOAT fScaleY = fHeight / (TFLOAT)pDisplay->m_iHeight;
    vScreen.x *= fScaleX;
    vScreen.y *= fScaleY;
    SetTransform(vScreen.x, vScreen.y, 0.0f);
}

void TUnk7F0785C0::Unk7F078E60(TFLOAT a_fDeltaTime)
{
    ShowPictures(TTRUE);
    UpdatePosition();
}

void TUnk7F0785C0::Unk7F078E98(TFLOAT a_fDeltaTime)
{
    ShowPictures(TFALSE);
}

void TUnk7F0785C0::Render()
{
    TUnk7F18BD34::Render();
}

void TUnk7F0785C0::SetArrowColour(TUINT32 a_uiColour)
{
    m_pArrow->SetColour(a_uiColour);
}

void TUnk7F0785C0::ShowPictures(TBOOL a_bVisible)
{
    m_pArrow->SetVisible(a_bVisible);
    m_pIcon->SetVisible(a_bVisible);
}

// The original's last constant, -1.0f, belongs to no function left in the
// file.
static TSTRIPPED TFLOAT TUnk7F0785C0_Stripped() { return -1.0f; }
