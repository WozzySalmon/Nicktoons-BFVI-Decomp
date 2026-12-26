// A picture that changes with time.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/AGUIAnimatedPicture.h"

AGUIAnimatedPicture::AGUIAnimatedPicture()
    : m_iCurrent(0), m_fDelay(1.0f), m_fTime(0.0f), m_fFixedWidth(0.0f), m_fFixedHeight(0.0f), m_bFixedSize(TFALSE)
{
    m_oPicture.CreateBuffers(4);
    AddChildTail(&m_oPicture);
}

AGUIAnimatedPicture::~AGUIAnimatedPicture()
{
    m_oPicture.RemoveSelf();
}

void AGUIAnimatedPicture::AddSection(T2GUITextureSection *a_pSection)
{
    m_oSections.Size();
    m_oSections.PushBack(a_pSection);
}

void AGUIAnimatedPicture::Tick(TFLOAT a_fDeltaTime)
{
    m_fTime -= a_fDeltaTime;
    if (m_fTime <= 0.0f) {
        m_fTime += m_fDelay;
        ShowCurrentSection();
        m_iCurrent++;
        TMath::Wrap(m_iCurrent, 0, m_oSections.Size() - 1);
    }
    T2GUIElement::Tick(a_fDeltaTime);
}

void AGUIAnimatedPicture::ShowCurrentSection()
{
    m_oPicture.SetMaterial(m_oSections.At(m_iCurrent)->m_pMaterial);
    TFLOAT fWidth, fHeight;
    if (m_bFixedSize == TTRUE) {
        fWidth = m_fFixedWidth;
        fHeight = m_fFixedHeight;
    } else {
        fWidth = m_oSections.At(m_iCurrent)->GetWidth();
        fHeight = m_oSections.At(m_iCurrent)->GetHeight();
    }

    TFLOAT fHalfWidth = fWidth * 0.5f;
    TFLOAT fHalfHeight = fHeight * 0.5f;
    T2GUIPolygon &rPicture = m_oPicture;
    TVector2 *pPoints = rPicture.m_pPoints;
    pPoints[0].Set(-fHalfWidth, -fHalfHeight);
    pPoints[1].Set(fHalfWidth, -fHalfHeight);
    pPoints[2].Set(-fHalfWidth, fHalfHeight);
    pPoints[3].Set(fHalfWidth, fHalfHeight);
    TVector2 *pUVs = rPicture.m_pUVs;
    pUVs[0].Set(m_oSections.At(m_iCurrent)->m_afUV[0], m_oSections.At(m_iCurrent)->m_afUV[1]);
    pUVs[1].Set(m_oSections.At(m_iCurrent)->m_afUV[2], m_oSections.At(m_iCurrent)->m_afUV[3]);
    pUVs[2].Set(m_oSections.At(m_iCurrent)->m_afUV[6], m_oSections.At(m_iCurrent)->m_afUV[7]);
    pUVs[3].Set(m_oSections.At(m_iCurrent)->m_afUV[4], m_oSections.At(m_iCurrent)->m_afUV[5]);
    rPicture.m_bHasDimensions = TFALSE;
    SetDimensions(fWidth, fHeight);
}

void AGUIAnimatedPicture::SetDelay(TFLOAT a_fDelay)
{
    m_fDelay = a_fDelay;
}

void AGUIAnimatedPicture::SetFixedSize(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fFixedWidth = a_fWidth;
    m_fFixedHeight = a_fHeight;
}
