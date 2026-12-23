#ifndef TOSHI_T2GUIRENDERER_H
#define TOSHI_T2GUIRENDERER_H

#include "toshi/Defines.h"

class T2GUIMaterial;
class TTexture;
class TVector2;
class T2GUITransform;

// The GUI's renderer (OpenBarnyard's T2GUIRenderer). Only the calls the game's
// code uses have a known meaning.
class T2GUIRendererBase {
public:
    // Whether a character is in the set of m_puiCharBits. T2GUIFont draws
    // those white: they have colours of their own (button pictures?).
    TBOOL IsCharInSet(TINT a_iChar) const
    {
        if (a_iChar >= m_iNumChars)
            return TFALSE;
        return (m_puiCharBits[a_iChar >> 5] >> (a_iChar & 31)) != 0;
    }

    TUINT32 *m_puiCharBits; // 0x0: a bit per character
    TINT m_iNumChars;       // 0x4
};

class T2GUIRenderer : public T2GUIRendererBase {
public:
    virtual ~T2GUIRenderer();
    virtual T2GUIMaterial *CreateMaterial(TTexture *a_pTexture);
    virtual T2GUIMaterial *CreateMaterial(const TCHAR *a_szTextureName);
    virtual void DestroyMaterial(T2GUIMaterial *a_pMaterial);
    virtual void UnkSlot5();
    virtual TINT GetWidth(T2GUIMaterial *a_pMaterial);
    virtual TINT GetHeight(T2GUIMaterial *a_pMaterial);
    virtual void BeginScene();
    virtual void EndScene();
    virtual void SetMaterial(T2GUIMaterial *a_pMaterial);
    virtual void PushTransform(const T2GUITransform &a_rcTransform, const TVector2 &a_rcAnchorPos, const TVector2 &a_rcPivotPos);
    virtual void PopTransform();
    virtual void UnkSlot13();
    virtual void SetColour(TUINT32 a_uiColour);
    virtual void RenderRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB, const TVector2 &a_rcUV1, const TVector2 &a_rcUV2);
    virtual void UnkSlot16();
    virtual void RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2);
    virtual void UnkSlot18();
    virtual void UnkSlot19();
    virtual void UnkSlot20();
    virtual void ScaleCoords(TFLOAT &a_rfX, TFLOAT &a_rfY);
};

#endif
