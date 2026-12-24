// The world's own light.
#include <new>
#include "game/AWorldLight.h"
#include "toshi/TMemory.h"

AWorldLight *AWorldLight::ms_pSingleton = TNULL;

AWorldLight::AWorldLight()
{
    m_pMain = TNULL;
    ms_pSingleton = this;
    Reset();
}

void AWorldLight::Reset()
{
    m_vDirection.Set(0.47f, -0.74f, 0.47f, 0.0f);
    m_uiColour = 0xFFFFBA00;
}

AWorldLight::~AWorldLight()
{
    Unload();
    ms_pSingleton = TNULL;
}

void AWorldLight::Load(const TCHAR *a_szPath)
{
    Unload();
    m_oTRB.Load(a_szPath, 0);
    m_pMain = (Main *)m_oTRB.GetSymbolAddress("Main");
}

void AWorldLight::Unload()
{
    m_oTRB.Close();
    m_pMain = TNULL;
}

void AWorldLight::SetDirection(const TVector4 &a_rcDirection)
{
    m_vDirection = a_rcDirection;
    m_vDirection.w = 0.0f;
}

void AWorldLight::SetColour(TUINT32 a_uiColour)
{
    m_uiColour = a_uiColour;
}
