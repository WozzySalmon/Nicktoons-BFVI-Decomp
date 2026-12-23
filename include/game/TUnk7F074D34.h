#ifndef GAME_TUNK7F074D34_H
#define GAME_TUNK7F074D34_H

#include "toshi/T2GUIRenderer.h"

class T2GUIMaterial;
class TTexture;
class TVector2;
class T2GUITransform;

// The renderer of the game's GUI (0x24 bytes). Code in game/Unk7F074D34.cpp.
class TUnk7F074D34 : public T2GUIRenderer {
public:
    TUnk7F074D34() __asm__("fn_7F074D34");
    virtual ~TUnk7F074D34();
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
    virtual void UnkSlot13();
    virtual void SetColour(TUINT32 a_uiColour);
    virtual void RenderRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB, const TVector2 &a_rcUV1, const TVector2 &a_rcUV2);
    virtual void RenderTriStrip(TVector2 *a_pPoints, TVector2 *a_pUVs, TINT a_iCount);
    virtual void RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2);
    virtual void UnkSlot18();
    virtual void UnkSlot19();
    virtual void UnkSlot20();
    virtual void ScaleCoords(TFLOAT &a_rfX, TFLOAT &a_rfY);
    virtual void SetClip(TFLOAT a_fLeft, TFLOAT a_fTop, TFLOAT a_fRight, TFLOAT a_fBottom);
    virtual void ResetClip();

    TUINT8 m_aUnkC[0x18];
};

#endif
