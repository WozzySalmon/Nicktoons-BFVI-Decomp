// The moving line under a chosen text button.
#include <new>
#include "toshi/TMemory.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/AGUIUnderline.h"
#include "game/AGUIManager.h"

AGUIUnderline::AGUIUnderline()
    : m_pElement(TNULL)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pUnk58;
    AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk5F4[0]));
    AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk5F4[1]));
    AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk5F4[2]));
    AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk5F4[3]));
    SetDelay(pData->m_fUnk604);
    m_bFixedSize = TTRUE;
}

AGUIUnderline::~AGUIUnderline()
{
}

void AGUIUnderline::SetElement(T2GUIElement *a_pElement)
{
    m_pElement = a_pElement;
}

void AGUIUnderline::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pElement) {
        TFLOAT fWidth, fHeight;
        m_pElement->GetDimensions(fWidth, fHeight);
        SetFixedSize(fWidth, AGUIManager::ms_pSingleton->m_pUnk58->m_fUnk60C);
    }
    AGUIAnimatedPicture::Tick(a_fDeltaTime);
}
