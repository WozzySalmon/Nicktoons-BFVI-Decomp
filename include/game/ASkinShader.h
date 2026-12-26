#ifndef GAME_ASKINSHADER_H
#define GAME_ASKINSHADER_H

#include "toshi/TMaterial.h"
#include "toshi/TMesh.h"
#include "toshi/TShader.h"
#include "toshi/TSingleton.h"

class ASkinMaterial;
class ASkinMesh;
class TVector3;

// The shader of skinned models, its material and its mesh. Code in
// game/ASkinShader.cpp.
class ASkinShader : public TShader, public TSingleton<ASkinShader> {
    TDECLARE_CLASS();

public:
    ASkinShader();
    virtual ~ASkinShader();

    virtual const TCHAR *GetShaderPrefix();
    virtual void EnableRenderEnvMap(TBOOL a_bEnable);
    virtual TBOOL IsHighEndSkinning();
    virtual void EnableHighEndSkinning(TBOOL a_bEnable);
    virtual TBOOL IsCapableHighEndSkinning();
    virtual TBOOL IsLightScattering();
    virtual void SetLightScattering(TBOOL a_bEnable);
    virtual TBOOL IsAlphaBlendMaterial();
    virtual void SetAlphaBlendMaterial(TBOOL a_bEnable);
    virtual ASkinMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASkinMesh *CreateMesh(const TCHAR *a_szName) = 0;
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity) = 0;
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity) = 0;
    virtual void RemoveLight(TINT a_iIndex) = 0;
    virtual void EnableClouds(TBOOL a_bEnable);
    virtual TBOOL IsEnabledClouds();
    virtual TBOOL IsCapablePointLights();
    virtual void SetPointLights(TBOOL a_bEnable);
    virtual TBOOL IsPointLightsEnabled();

    TINT m_iUnused10;
    TINT m_iUnused14;
    TFLOAT m_fUnused18;
    TINT m_iUnused1C;
};

class ASkinMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
        BLENDMODE_TRANSLUCENT,
        BLENDMODE_MODULATE,
        BLENDMODE_ADDITIVE,
        BLENDMODE_SUBTRACTIVE,
        BLENDMODE_5,
        BLENDMODE_6,
        BLENDMODE_ZPASS
    };

    ASkinMaterial();
    virtual ~ASkinMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode, TBOOL a_bStage);
    virtual void EnableEnvMap(TINT a_iUnused, TINT a_iIndex);

    BLENDMODE m_eBlendMode;
    TINT m_iUnused50;
};

class ASkinMesh : public TMesh {
    TDECLARE_CLASS();

public:
    ASkinMesh();
    virtual ~ASkinMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnused10;
    TMaterial *m_pOwnMaterial;
};

inline void ASkinShader::EnableRenderEnvMap(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsHighEndSkinning() { return TTRUE; }
inline void ASkinShader::EnableHighEndSkinning(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsCapableHighEndSkinning() { return TTRUE; }
inline TBOOL ASkinShader::IsLightScattering() { return TFALSE; }
inline void ASkinShader::SetLightScattering(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsAlphaBlendMaterial() { return TFALSE; }
inline void ASkinShader::SetAlphaBlendMaterial(TBOOL a_bEnable) {}
inline void ASkinShader::EnableClouds(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsEnabledClouds() { return TFALSE; }
inline TBOOL ASkinShader::IsCapablePointLights() { return TFALSE; }
inline void ASkinShader::SetPointLights(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsPointLightsEnabled() { return TFALSE; }
inline const TCHAR *ASkinShader::GetShaderPrefix() { return "ss_"; }

inline TBOOL ASkinMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode, TFALSE);
    return TMaterial::Create();
}

inline void ASkinMaterial::EnableEnvMap(TINT, TINT) {}

inline TBOOL ASkinMaterial::Create()
{
    return TMaterial::Create();
}

#endif
