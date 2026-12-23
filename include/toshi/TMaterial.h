#ifndef TOSHI_TMATERIAL_H
#define TOSHI_TMATERIAL_H

#include "toshi/TObject.h"

class TRegMaterial;
class TShader;

class TMaterial : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        FLAGS_BLENDING = 8,
        FLAGS_CREATED = 0x10,
    };

    TMaterial();
    virtual ~TMaterial();
    virtual void OnDestroy() __asm__("OnDestroy__9TMaterial");
    virtual TBOOL Create() __asm__("Create__9TMaterial");
    virtual void PreRender() __asm__("PreRender__9TMaterial");
    virtual void PostRender() __asm__("PostRender__9TMaterial");
    void SetName(const TCHAR *a_szName);
    void SetTexture(TINT a_iStage, void *a_pTexture) { m_pTextures[a_iStage] = a_pTexture; }
    void SetTextureNum(TINT a_iNum) { m_iNumTextures = a_iNum; }
    void SetFlags(TUINT32 a_eFlags, TBOOL a_bEnable) __asm__("SetFlags__9TMaterialUli");

    TUINT32 m_eFlags;
    TShader *m_pShader;
    TRegMaterial *m_pRegMaterial;
    TUINT32 m_iNumTextures;
    void *m_pTextures[6];
    TCHAR m_szName[0x20];
};

#endif
