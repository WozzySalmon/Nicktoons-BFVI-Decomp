#ifndef GAME_A2GUIRENDERER_H
#define GAME_A2GUIRENDERER_H

#include "toshi/T2GUIRenderer.h"
#include "toshi/T2GUITransform.h"

class A2GUIMaterial;

// The renderer of the game's GUI (0x24 bytes; OpenBarnyard's AGUI2Renderer),
// here with Nintendo's GX. Code in game/A2GUIRenderer.cpp.
class A2GUIRenderer : public T2GUIRenderer {
public:
    enum {
        MAX_NUM_TRANSFORMS = 32,
        NUM_CHARS = 0x200
    };

    A2GUIRenderer();
    virtual ~A2GUIRenderer();
    virtual T2GUIMaterial *CreateMaterial(TTexture *a_pTexture);
    virtual T2GUIMaterial *CreateMaterial(const TCHAR *a_szTextureName);
    virtual void DestroyMaterial(T2GUIMaterial *a_pMaterial);
    virtual TTexture *GetTexture(const TCHAR *a_szTextureName);
    virtual TINT GetWidth(T2GUIMaterial *a_pMaterial);
    virtual TINT GetHeight(T2GUIMaterial *a_pMaterial);
    virtual void BeginScene();
    virtual void EndScene();
    virtual void SetMaterial(T2GUIMaterial *a_pMaterial);
    virtual void PushTransform(const T2GUITransform &a_rcTransform, const TVector2 &a_rcAnchorPos, const TVector2 &a_rcPivotPos);
    virtual void PopTransform();
    virtual void SetTransform(const T2GUITransform &a_rcTransform);
    virtual void SetColour(TUINT32 a_uiColour) { m_uiColour = a_uiColour; }
    virtual void RenderRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB, const TVector2 &a_rcUV1, const TVector2 &a_rcUV2);
    virtual void RenderTriStrip(TVector2 *a_pPoints, TVector2 *a_pUVs, TINT a_iCount);
    virtual void RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2);
    virtual void RenderLine(const TVector2 &a_rcA, const TVector2 &a_rcB);
    virtual void RenderOutlineRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB);
    virtual void RenderFilledRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB);
    virtual void ScaleCoords(TFLOAT &a_rfX, TFLOAT &a_rfY);
    virtual void SetScissor(TFLOAT a_fLeft, TFLOAT a_fTop, TFLOAT a_fRight, TFLOAT a_fBottom);
    virtual void ClearScissor();

    // Gives GX the current transform.
    void UpdateTransform();

    T2GUITransform *m_pTransforms; // 0xC
    TINT m_iTransformCount;        // 0x10
    TUINT32 m_uiColour;            // 0x14
    TBOOL m_bIsTransformDirty;     // 0x18
    A2GUIMaterial *m_pMaterial;    // 0x1C: that GX draws with now
    TUINT32 *m_puiCharSet;         // 0x20: for SetCharSet
};

#endif
