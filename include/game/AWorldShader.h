#ifndef GAME_AWORLDSHADER_H
#define GAME_AWORLDSHADER_H

#include "game/AMesh.h"
#include "toshi/TMaterial.h"
#include "toshi/TShader.h"
#include "toshi/TSingleton.h"

class AWorldMaterial;
class AWorldMesh;
class TTexture;

// The shader of the world's models, its material and its mesh. Code in
// game/AWorldShader.cpp.
class AWorldShader : public TShader, public TSingleton<AWorldShader> {
    TDECLARE_CLASS();

public:
    AWorldShader();
    virtual ~AWorldShader();
    virtual void EnableRenderEnvMap(TBOOL a_bEnable) {}
    virtual TBOOL IsHighEndSkinning() { return TTRUE; }
    virtual void EnableHighEndSkinning(TBOOL a_bEnable) {}
    virtual TBOOL IsCapableHighEndSkinning() { return TTRUE; }
    virtual TBOOL IsLightScattering() { return TFALSE; }
    virtual void SetLightScattering(TBOOL a_bEnable) {}
    virtual TBOOL IsAlphaBlendMaterial() { return TFALSE; }
    virtual void SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) {}
    virtual const TCHAR *GetShaderPrefix() { return "ws_"; }
    virtual AWorldMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual AWorldMesh *CreateMesh(const TCHAR *a_szName) = 0;

    TUINT m_uiUnused10;
    TFLOAT m_fUnused14;
    TUINT m_uiUnused18;
};

class AWorldMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
        BLENDMODE_TRANSLUCENT,
        BLENDMODE_MODULATE,
        BLENDMODE_ADDITIVE,
        BLENDMODE_SUBTRACTIVE = 5,
        BLENDMODE_ZPASS,
        BLENDMODE_NOZWRITE = 8,
        BLENDMODE_NOZWRITEALPHA,
        BLENDMODE_VERTEXALPHA
    };

    AWorldMaterial();
    virtual ~AWorldMaterial();
    virtual TBOOL Create(BLENDMODE a_eBlendMode)
    {
        SetBlendMode(a_eBlendMode, 0);
        return TMaterial::Create();
    }
    virtual void SetBlendMode(BLENDMODE a_eBlendMode, TINT a_iStage);
    virtual void DisableDepthTest(TINT a_iStage) {}
    virtual TBOOL Create() { return TMaterial::Create(); }

    void SetTextureOffset(TINT a_iIndex, TFLOAT a_fU, TFLOAT a_fV);
    void GetTextureOffset(TFLOAT *a_pfU, TFLOAT *a_pfV, TINT a_iIndex);

    TTexture *m_aTextures[4];
    BLENDMODE m_eBlendMode;
    TFLOAT m_afOffsetU[2];
    TFLOAT m_afOffsetV[2];
};

class AWorldMesh : public AMesh {
    TDECLARE_CLASS();

public:
    AWorldMesh();
    virtual ~AWorldMesh();
    virtual void OnDestroy();
};

#endif
