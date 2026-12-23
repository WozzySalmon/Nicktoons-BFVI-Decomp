// Unit 0x7F18DEBC-0x7F18DF4C: T2GUIRenderer (include/toshi/T2GUIRenderer.h), the
// abstract base of the GUI renderer.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/T2GUIRenderer.h"

T2GUIRenderer::T2GUIRenderer()
{
    m_puiCharBits = TNULL;
    m_iNumChars = 0;
}

T2GUIRenderer::~T2GUIRenderer()
{
}

void T2GUIRenderer::SetCharSet(TUINT32 *a_puiCharBits, TINT a_iNumChars)
{
    m_puiCharBits = a_puiCharBits;
    m_iNumChars = a_iNumChars;
}

void T2GUIRenderer::AddCharToSet(TWCHAR a_wcChar)
{
    if (a_wcChar < m_iNumChars) {
        TUINT32 uiMask = 1 << (a_wcChar & 31);
        TUINT32 *puiWord = &m_puiCharBits[a_wcChar >> 5];
        *puiWord |= uiMask;
    }
}
