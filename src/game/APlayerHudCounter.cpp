// What a player has left.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/GUIHelpers.h"
#include "game/APlayerHud.h"
#include "game/APlayerHudCounter.h"

APlayerHudCounter::APlayerHudCounter()
    : m_iNumber(0)
{
}

APlayerHudCounter::~APlayerHudCounter()
{
    for (TINT i = 0; i < NUM_PICTURES; i++)
        m_aPictures[i].RemoveSelf();
    m_oExtra1.RemoveSelf();
    m_oExtra2.RemoveSelf();
}

void APlayerHudCounter::Init()
{
    const APlayerHudData *pData = APlayerHud::ms_pSingleton->m_pData;
    Unk7F0797AC();
    const AAnimatedValueSettings &rScaling = GetScaling();
    TFLOAT fX = 0.0f;
    TFLOAT fY = 0.0f;
    TFLOAT fMaxX = 0.0f;
    TFLOAT fMaxY = 0.0f;
    AddChildTail(&m_oExtra2);
    AddChildTail(&m_oExtra1);
    for (TINT i = 0; i < NUM_PICTURES; i++) {
        T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(GetPicture(i));
        ShowSection(&m_aPictures[i], pSection);
        m_aPictures[i].m_oTransform.Scale(pData->m_oPictureScaling.m_fScale, pData->m_oPictureScaling.m_fScale);
        GetPosition(i, fX, fY);
        m_aPictures[i].m_oTransform.SetTranslation(fX, fY);
        m_aPictures[i].StartScaling(rScaling, &m_aPictures[i]);
        m_aPictures[i].SetAnimated(TTRUE);
        m_aPictures[i].SetAnimFlag(AGUIText::ANIMFLAG_Scales, TTRUE);
        AddChildTail(&m_aPictures[i]);
        fMaxX = TMath::Max(fMaxX, fX + pSection->GetWidth() * pData->m_oPictureScaling.m_fScale);
        fMaxY = TMath::Max(fMaxY, fY + pSection->GetHeight() * pData->m_oPictureScaling.m_fScale);
    }

    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(GetExtra1Picture());
    ShowSection(&m_oExtra1, pSection);
    m_oExtra1.m_oTransform.SetTranslation(pData->m_vExtra1.x, pData->m_vExtra1.y);
    m_oExtra1.m_oTransform.Scale(pData->m_fExtra1Scale, pData->m_fExtra1Scale);
    fMaxX = TMath::Max(fMaxX, pData->m_vExtra1.x + pSection->GetWidth() * pData->m_fExtra1Scale);
    fMaxY = TMath::Max(fMaxY, pData->m_vExtra1.y + pSection->GetHeight() * pData->m_fExtra1Scale);

    T2GUITextureSection *pSection2 = T2GUITextureSectionManager::GetTextureSection(GetExtra2Picture());
    ShowSection(&m_oExtra2, pSection2);
    m_oExtra2.m_oTransform.SetTranslation(pData->m_vExtra2.x, pData->m_vExtra2.y);
    m_oExtra2.m_oTransform.Scale(pData->m_fExtra2Scale, pData->m_fExtra2Scale);
    fMaxX = TMath::Max(fMaxX, pData->m_vExtra2.x + pSection2->GetWidth() * pData->m_fExtra2Scale);
    fMaxY = TMath::Max(fMaxY, pData->m_vExtra2.y + pSection2->GetHeight() * pData->m_fExtra2Scale);
    SetDimensions(fMaxX, fMaxY);
}

void APlayerHudCounter::ResetFades()
{
    for (TINT i = 0; i < NUM_PICTURES; i++)
        ResetFade(&m_aPictures[i]);
    ResetFade(&m_oExtra1);
    ResetFade(&m_oExtra2);
}

void APlayerHudCounter::ResetFade(AGUIPolygon *a_pPicture)
{
    a_pPicture->SetAlpha(1.0f);
    a_pPicture->ResetFade();
    a_pPicture->PlayFade(TFALSE);
}

void APlayerHudCounter::SetNumber(TINT a_iNumber)
{
    for (TINT i = 0; i < NUM_PICTURES; i++) {
        if (i < a_iNumber)
            m_aPictures[i].SetVisible(TTRUE);
        else
            m_aPictures[i].SetVisible(TFALSE);
        if (a_iNumber > m_iNumber && i >= m_iNumber) {
            SetElementScale(&m_aPictures[i], 0.0f);
            m_aPictures[i].ResetScaling();
            m_aPictures[i].PlayScaling(TTRUE);
        }
    }
    m_iNumber = a_iNumber;
}

AAnimatedValueSettings APlayerHudCounter::GetScaling()
{
    const APlayerHudData *pData = APlayerHud::ms_pSingleton->m_pData;
    AAnimatedValueSettings oSettings;
    oSettings.m_iHasStopValue = 1;
    oSettings.m_iMode = 0;
    oSettings.m_fMax = pData->m_oPictureScaling.m_fMax;
    oSettings.m_fPeriod = pData->m_oPictureScaling.m_fTime;
    oSettings.m_fMin = pData->m_oPictureScaling.m_fMin;
    oSettings.m_fStartValue = pData->m_oPictureScaling.m_fMin;
    oSettings.m_fStopValue = pData->m_oPictureScaling.m_fScale;
    oSettings.m_iCount = 2;
    return oSettings;
}

void APlayerHudCounter::Unk7F0797AC() {}

void APlayerHudCounter::Mirror()
{
    const APlayerHudData *pData = APlayerHud::ms_pSingleton->m_pData;
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    for (TINT i = 0; i < NUM_PICTURES; i++) {
        if (!IsPictureMirrored(&m_aPictures[i])) {
            MirrorPicture(&m_aPictures[i]);
            TFLOAT fX, fY;
            GetPosition(i, fX, fY);
            m_aPictures[i].m_oTransform.SetTranslation(fWidth - fX, fY);
            m_aPictures[i].SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPRIGHT);
        }
    }
    if (!IsPictureMirrored(&m_oExtra1)) {
        MirrorPicture(&m_oExtra1);
        m_oExtra1.m_oTransform.SetTranslation(fWidth - pData->m_vExtra1.x, pData->m_vExtra1.y);
        m_oExtra1.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPRIGHT);
    }
    if (!IsPictureMirrored(&m_oExtra2)) {
        MirrorPicture(&m_oExtra2);
        m_oExtra2.m_oTransform.SetTranslation(fWidth - pData->m_vExtra2.x, pData->m_vExtra2.y);
        m_oExtra2.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPRIGHT);
    }
}

void APlayerHudCounter::ShowSection(AGUIPolygon *a_pPicture, T2GUITextureSection *a_pSection)
{
    TFLOAT fHalfWidth = a_pSection->GetWidth() * 0.5f;
    TFLOAT fHalfHeight = a_pSection->GetHeight() * 0.5f;
    a_pPicture->SetMaterial(a_pSection->m_pMaterial);
    a_pPicture->CreateBuffers(4);
    TVector2 *pPoints = a_pPicture->GetPoints();
    pPoints[0].Set(-fHalfWidth, -fHalfHeight);
    pPoints[1].Set(fHalfWidth, -fHalfHeight);
    pPoints[2].Set(-fHalfWidth, fHalfHeight);
    pPoints[3].Set(fHalfWidth, fHalfHeight);
    TVector2 *pUVs = a_pPicture->m_pUVs;
    pUVs[0].Set(a_pSection->m_afUV[0], a_pSection->m_afUV[1]);
    pUVs[1].Set(a_pSection->m_afUV[2], a_pSection->m_afUV[3]);
    pUVs[2].Set(a_pSection->m_afUV[6], a_pSection->m_afUV[7]);
    pUVs[3].Set(a_pSection->m_afUV[4], a_pSection->m_afUV[5]);
    a_pPicture->m_bHasDimensions = TFALSE;
    a_pPicture->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    a_pPicture->SetAnimated(TTRUE);
}
