// TUnk7F07A9E0, an icon above an entity.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABaseEntity.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F02EB14.h"
#include "game/TUnk7F07A9E0.h"
#include "game/TUnk80135224.h"
#include "toshi/TMath.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"

extern const TFLOAT lbl_80136CAC; // pi
extern const TFLOAT lbl_80136CB0; // half pi
extern TUnk7F02EB14 *lbl_80135138 __asm__("lbl_80135138");
extern TUnk80135224 *lbl_80135224;

TUnk7F07A9E0::TUnk7F07A9E0()
{
    m_pOwner = TNULL;
    m_fPictureWidth = 0.0f;
    m_fPictureHeight = 0.0f;
    m_bTurns = TTRUE;
    SetUnk50(1);
    SetAnchors(0, 4);
    m_oPicture.Unk7F18DA20(4);
    m_oPicture.SetColour(0xFFFFFFFF);
    AddChildTail(&m_oPicture);
    Hide();
}

TUnk7F07A9E0::~TUnk7F07A9E0()
{
    RemoveSelf();
}

void TUnk7F07A9E0::Unk7F07AAEC(ABaseEntity *a_pOwner)
{
    if (m_pOwner == TNULL)
        m_bTurns = TTRUE;
    m_pOwner = a_pOwner;
}

void TUnk7F07A9E0::SetIcon(const TCHAR *a_szName)
{
    TUnk7F18D968 &rPicture = m_oPicture;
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

void TUnk7F07A9E0::UpdateShape()
{
    TVector2 *pCorners = m_oPicture.m_pPoints;
    pCorners[0].Set(-m_fPictureWidth * 0.5f, -m_fPictureHeight * 0.5f);
    pCorners[1].Set(m_fPictureWidth * 0.5f, -m_fPictureHeight * 0.5f);
    pCorners[2].Set(-m_fPictureWidth * 0.5f, m_fPictureHeight * 0.5f);
    pCorners[3].Set(m_fPictureWidth * 0.5f, m_fPictureHeight * 0.5f);
    if (m_bTurns == TTRUE) {
        for (TINT i = 0; i < 4; i++)
            pCorners[i].Rotate(-lbl_80136CB0);
    }
}

void TUnk7F07A9E0::Update(TFLOAT a_fDeltaTime)
{
    if (m_pOwner->IsFlagged(4)) {
        if ((m_pOwner->GetFlags() & 0xE00) == 0x800) {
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

void TUnk7F07A9E0::UpdatePosition()
{
    TVector2 vScreen;
    TVector4 vPosition = m_pOwner->GetPosition();
    vPosition.y -= m_pOwner->m_oVec50.y;
    TINT iRegion = lbl_80135138->Unk7F0303D8(vPosition, vScreen, 0.0f, 0.0f, 0.0f, 0.0f);
    if (m_bTurns == TTRUE)
        Turn(iRegion);
    TRenderInterface::DisplayParams *pDisplay = TRenderInterface::GetSingleton()->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    lbl_80135224->Unk7F0676B4()->GetDimensions(fWidth, fHeight);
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

void TUnk7F07A9E0::Turn(TINT a_iRegion)
{
    static TFLOAT s_fQuarterPi = lbl_80136CB0 * 0.5f;
    TFLOAT fAngle = 0.0f;
    switch (a_iRegion) {
    case 0:
    case 4:
        fAngle = 0.0f;
        break;
    case 1:
        fAngle = -lbl_80136CB0;
        break;
    case 2:
        fAngle = lbl_80136CB0;
        break;
    case 3:
        fAngle = -lbl_80136CAC;
        break;
    case 5:
        fAngle = -lbl_80136CB0 - s_fQuarterPi;
        break;
    case 6:
        fAngle = lbl_80136CB0 + s_fQuarterPi;
        break;
    case 7:
        fAngle = -s_fQuarterPi;
        break;
    case 8:
        fAngle = s_fQuarterPi;
        break;
    }
    UpdateShape();
    TVector2 *pCorners = m_oPicture.m_pPoints;
    for (TINT i = 0; i < 4; i++)
        pCorners[i].Rotate(fAngle);
}
