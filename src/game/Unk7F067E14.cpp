// The moving line under a chosen text button.
#include <new>
#include "toshi/TMemory.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F067E14.h"
#include "game/TUnk80135224.h"

TUnk7F067E14::TUnk7F067E14()
    : m_pElement(TNULL)
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk5F4[0]));
    AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk5F4[1]));
    AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk5F4[2]));
    AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk5F4[3]));
    SetDelay(pData->m_fUnk604);
    m_bFixedSize = TTRUE;
}

TUnk7F067E14::~TUnk7F067E14()
{
}

void TUnk7F067E14::SetElement(TUnk7F18BD34 *a_pElement)
{
    m_pElement = a_pElement;
}

void TUnk7F067E14::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pElement) {
        TFLOAT fWidth, fHeight;
        m_pElement->GetDimensions(fWidth, fHeight);
        SetFixedSize(fWidth, TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk60C);
    }
    TUnk7F067F80::Tick(a_fDeltaTime);
}
