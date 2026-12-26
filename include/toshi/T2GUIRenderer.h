#ifndef TOSHI_T2GUIRENDERER_H
#define TOSHI_T2GUIRENDERER_H

#include "toshi/Defines.h"

class T2GUIMaterial;
class TTexture;
class TVector2;
class T2GUITransform;

// The GUI's renderer (OpenBarnyard's T2GUIRenderer), abstract. Code in
// toshi/T2GUIRenderer.cpp.
class T2GUIRenderer {
public:
    T2GUIRenderer();
    virtual ~T2GUIRenderer();
    virtual T2GUIMaterial *CreateMaterial(TTexture *a_pTexture) = 0;
    virtual T2GUIMaterial *CreateMaterial(const TCHAR *a_szTextureName) = 0;
    virtual void DestroyMaterial(T2GUIMaterial *a_pMaterial) = 0;
    virtual TTexture *GetTexture(const TCHAR *a_szTextureName) = 0;
    virtual TINT GetWidth(T2GUIMaterial *a_pMaterial) = 0;
    virtual TINT GetHeight(T2GUIMaterial *a_pMaterial) = 0;
    virtual void BeginScene() = 0;
    virtual void EndScene() = 0;
    virtual void SetMaterial(T2GUIMaterial *a_pMaterial) = 0;
    virtual void PushTransform(const T2GUITransform &a_rcTransform, const TVector2 &a_rcAnchorPos, const TVector2 &a_rcPivotPos) = 0;
    virtual void PopTransform() = 0;
    virtual void SetTransform(const T2GUITransform &a_rcTransform) = 0;
    virtual void SetColour(TUINT32 a_uiColour) = 0;
    virtual void RenderRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB, const TVector2 &a_rcUV1, const TVector2 &a_rcUV2) = 0;
    virtual void RenderTriStrip(TVector2 *a_pPoints, TVector2 *a_pUVs, TINT a_iCount) = 0;
    virtual void RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2) = 0;
    virtual void RenderLine(const TVector2 &a_rcA, const TVector2 &a_rcB) = 0;
    virtual void RenderOutlineRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB) = 0;
    virtual void RenderFilledRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB) = 0;
    virtual void ScaleCoords(TFLOAT &a_rfX, TFLOAT &a_rfY) = 0;
    virtual void SetScissor(TFLOAT a_fLeft, TFLOAT a_fTop, TFLOAT a_fRight, TFLOAT a_fBottom) = 0;
    virtual void ClearScissor() = 0;

    // The characters T2GUIFont draws white, because they have colours of their
    // own (button pictures?): a bit for each.
    void SetCharSet(TUINT32 *a_puiCharBits, TINT a_iNumChars);
    void AddCharToSet(TWCHAR a_wcChar);
    TBOOL IsCharInSet(TWCHAR a_wcChar) const TSTRIPPED;

    TUINT32 *m_puiCharBits; // 0x0
    TINT m_iNumChars;       // 0x4
};

inline TBOOL T2GUIRenderer::IsCharInSet(TWCHAR a_wcChar) const
{
    if (a_wcChar >= m_iNumChars)
        return TFALSE;
    return (m_puiCharBits[a_wcChar >> 5] >> (a_wcChar & 31)) != 0;
}

#endif
