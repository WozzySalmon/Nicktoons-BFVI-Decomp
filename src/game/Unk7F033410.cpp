// The world's own light.
#include <new>
#include "game/TUnk7F033410.h"
#include "toshi/TMemory.h"

TUnk7F033410 *TUnk7F033410::ms_pSingleton = TNULL;

TUnk7F033410::TUnk7F033410()
{
    m_pMain = TNULL;
    ms_pSingleton = this;
    Reset();
}

void TUnk7F033410::Reset()
{
    m_vDirection.Set(0.47f, -0.74f, 0.47f, 0.0f);
    m_uiColour = 0xFFFFBA00;
}

TUnk7F033410::~TUnk7F033410()
{
    Unload();
    ms_pSingleton = TNULL;
}

void TUnk7F033410::Load(const TCHAR *a_szPath)
{
    Unload();
    m_oTRB.Load(a_szPath, 0);
    m_pMain = (Main *)m_oTRB.GetSymbolAddress("Main");
}

void TUnk7F033410::Unload()
{
    m_oTRB.Close();
    m_pMain = TNULL;
}

void TUnk7F033410::SetDirection(const TVector4 &a_rcDirection)
{
    m_vDirection = a_rcDirection;
    m_vDirection.w = 0.0f;
}

void TUnk7F033410::SetColour(TUINT32 a_uiColour)
{
    m_uiColour = a_uiColour;
}
