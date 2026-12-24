// Unit 0x7F18DC14-0x7F18DEBC: T2GUIRectangle (include/game/T2GUIRectangle.h), the
// picture of the GUI.

#include <new>
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUI.h"

T2GUIRectangle::T2GUIRectangle() : m_pMaterial(TNULL)
{
}

T2GUIRectangle::~T2GUIRectangle()
{
}

void T2GUIRectangle::Unk7F18DC94(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fWidth = a_fWidth;
    m_fHeight = a_fHeight;
}

// Left out by the original linker: only its constants are in .rodata (in
// Nicktoons Unite! it is still there).
static TSTRIPPED void T2GUIRectangle_SetMaterial(T2GUIRectangle *a_pPicture, T2GUIMaterial *a_pMaterial)
{
    a_pPicture->m_pMaterial = a_pMaterial;
    a_pPicture->m_aUV[0].Set(0.0f, 0.0f);
    a_pPicture->m_aUV[1].Set(1.0f, 0.0f);
    a_pPicture->m_aUV[2].Set(1.0f, 1.0f);
    a_pPicture->m_aUV[3].Set(0.0f, 1.0f);
}

void T2GUIRectangle::Unk7F18DCA0(const T2GUITextureSection *a_pSection, TBOOL a_bSetSize)
{
    m_pMaterial = a_pSection->m_pMaterial;
    const TFLOAT *pfUV = &a_pSection->m_afUV[1];
    TVector2 *pUV = m_aUV;
    for (TINT i = 0; i < 4; i++) {
        pUV->Set(pfUV[-1], pfUV[0]);
        pUV++;
        pfUV += 2;
    }
    if (a_bSetSize)
        SetDimensions((TFLOAT)(a_pSection->m_iRight - a_pSection->m_iLeft), (TFLOAT)(a_pSection->m_iBottom - a_pSection->m_iTop));
}

// The vector helpers the rectangle is worked out with (as inline functions
// their loads of the size come before the stores of the rectangle).
static inline void AddVector(TVector2 &a_rDst, const TVector2 &a_rSrc)
{
    a_rDst.x += a_rSrc.x;
    a_rDst.y += a_rSrc.y;
}

static inline void MultiplyVector(TVector2 &a_rDst, TFLOAT a_fScale)
{
    a_rDst.x *= a_fScale;
    a_rDst.y *= a_fScale;
}

void T2GUIRectangle::Render()
{
    T2GUIRenderer *pRenderer = lbl_80135760->Unk7F18BAC4();
    pRenderer->SetMaterial(m_pMaterial);
    pRenderer->SetColour(m_uiColour);
    TVector2 *pSize = (TVector2 *)&m_fWidth;
    TVector2 vecMin;
    vecMin = *pSize;
    MultiplyVector(vecMin, -0.5f);
    TVector2 vecMax;
    vecMax = vecMin;
    AddVector(vecMax, *pSize);
    pRenderer->RenderRectangle(vecMin, vecMax, m_aUV[0], m_aUV[2]);
    T2GUIElement::Render();
}

static inline void Swap(TFLOAT &a_rfA, TFLOAT &a_rfB)
{
    TFLOAT fTemp = a_rfA;
    a_rfA = a_rfB;
    a_rfB = fTemp;
}

void T2GUIRectangle::Unk7F18DE74()
{
    Swap(m_aUV[0].x, m_aUV[1].x);
    Swap(m_aUV[2].x, m_aUV[3].x);
}

void T2GUIRectangle::Unk7F18DE98()
{
    Swap(m_aUV[0].y, m_aUV[2].y);
    Swap(m_aUV[1].y, m_aUV[3].y);
}
