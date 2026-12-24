// A picture that can fade and change its size.
#include <new>
#include "toshi/TMemory.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"

AGUIPicture::AGUIPicture()
{
    m_uiFlags168 = 0;
}

AGUIPicture::~AGUIPicture()
{
}

void AGUIPicture::PlayFade(TBOOL a_bPlaying)
{
    m_oFade.SetPlaying(a_bPlaying);
}

void AGUIPicture::PlayScaling(TBOOL a_bPlaying)
{
    m_oScaling.SetPlaying(a_bPlaying);
}

void AGUIPicture::SetFlag168(TUINT32 a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiFlags168 |= a_uiFlag;
    else
        m_uiFlags168 &= ~a_uiFlag;
}

void AGUIPicture::Tick(TFLOAT a_fDeltaTime)
{
    if (IsFlag168(AGUIText::FLAG170_Animated)) {
        if (IsFlag168(AGUIText::FLAG170_Fades))
            m_oFade.Update(a_fDeltaTime);
        if (IsFlag168(AGUIText::FLAG170_Scales))
            m_oScaling.Update(a_fDeltaTime);
    }
    T2GUIRectangle::Tick(a_fDeltaTime);
}

void AGUIPicture::StartFade(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oFade.Start(a_rcSettings, a_pElement);
}

void AGUIPicture::StartScaling(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement)
{
    m_oScaling.Start(a_rcSettings, a_pElement);
}
