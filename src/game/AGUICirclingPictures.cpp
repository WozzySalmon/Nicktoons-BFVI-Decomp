// Two pictures that go round in circles.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AGUICirclingPictures.h"

AGUICirclingPictures::~AGUICirclingPictures()
{
}

void AGUICirclingPictures::Tick(TFLOAT a_fDeltaTime)
{
    m_fAngle1 += a_fDeltaTime * m_fSpeed1;
    m_fAngle2 -= a_fDeltaTime * m_fSpeed2;
    TFLOAT fSin1, fCos1;
    TMath::SinCos(m_fAngle1, fSin1, fCos1);
    TFLOAT fSin2, fCos2;
    TMath::SinCos(m_fAngle2, fSin2, fCos2);
    m_oPicture1.GetTransform().SetTranslation(fCos1 * m_fRadius1, fSin1 * m_fRadius1);
    m_oPicture2.GetTransform().SetTranslation(fCos2 * m_fRadius2, fSin2 * m_fRadius2);
    T2GUIElement::Tick(a_fDeltaTime);
}
