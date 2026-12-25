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
    virtual void OnDestroy();
    virtual TBOOL Create();
    virtual void PreRender() {}
    virtual void PostRender() {}
    void SetName(const TCHAR *a_szName);
    void SetTexture(TINT a_iStage, void *a_pTexture) TSTRIPPED;
    void SetTextureNum(TINT a_iNum) TSTRIPPED;
    void SetFlags(TUINT32 a_eFlags, TBOOL a_bEnable);

    TUINT32 m_eFlags;
    TShader *m_pShader;
    TRegMaterial *m_pRegMaterial;
    TUINT32 m_iNumTextures;
    void *m_pTextures[6];
    TCHAR m_szName[0x20];
};

inline void TMaterial::SetTexture(TINT a_iStage, void *a_pTexture) { m_pTextures[a_iStage] = a_pTexture; }
inline void TMaterial::SetTextureNum(TINT a_iNum) { m_iNumTextures = a_iNum; }

#endif
