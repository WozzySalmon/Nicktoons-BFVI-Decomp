#ifndef TOSHI_T2GUIRENDERER_H
#define TOSHI_T2GUIRENDERER_H

#include "toshi/Defines.h"

class T2GUIMaterial;
class TTexture;

// The GUI's renderer (OpenBarnyard's T2GUIRenderer). Only the calls the game's
// code uses have a known meaning.
class T2GUIRendererBase {
public:
    TUINT8 m_aUnk00[8];
};

class T2GUIRenderer : public T2GUIRendererBase {
public:
    virtual ~T2GUIRenderer();
    virtual T2GUIMaterial *CreateMaterial(TTexture *a_pTexture);
    virtual T2GUIMaterial *CreateMaterial(const TCHAR *a_szTextureName);
    virtual void DestroyMaterial(T2GUIMaterial *a_pMaterial);
    virtual void UnkSlot5();
    virtual void UnkSlot6();
    virtual void UnkSlot7();
    virtual void UnkSlot8();
    virtual void UnkSlot9();
    virtual void UnkSlot10();
    virtual void UnkSlot11();
    virtual void UnkSlot12();
    virtual void UnkSlot13();
    virtual void SetColour(TUINT32 a_uiColour);
    virtual void UnkSlot15();
    virtual void UnkSlot16();
    virtual void RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2);
    virtual void UnkSlot18();
    virtual void UnkSlot19();
    virtual void UnkSlot20();
    virtual void ScaleCoords(TFLOAT &a_rfX, TFLOAT &a_rfY);
};

#endif
