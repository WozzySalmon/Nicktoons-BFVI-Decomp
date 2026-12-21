// ASkinShader, ASkinMaterial and ASkinMesh (the skin shader, its material and
// its mesh), in one file.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"

class TVector3;
class TTexture;
class TRegMaterial;
class TMaterial;

class AModelLoader {
public:
    static void DestroyMaterial(TMaterial *a_pMaterial);
};

class TShader : public TObject {
public:
    static TClass ms_oClass;

    TShader() __asm__("__7TShader");
    virtual ~TShader();
    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush() = 0;
    virtual void EndFlush() = 0;
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual const TCHAR *GetShaderPrefix() = 0;
    virtual void Render(void *a_pRenderPacket) = 0;

    TUINT32 m_State;
    TShader *m_pNextShader;
};

class TMaterial : public TObject {
public:
    enum {
        FLAGS_BLENDING = 8,
    };

    static TClass ms_oClass;

    TMaterial() __asm__("__9TMaterial");
    virtual ~TMaterial();
    virtual void OnDestroy();
    virtual TBOOL Create();
    virtual void PreRender();
    virtual void PostRender();

    TUINT32 m_Flags;
    TShader *m_pShader;
    TRegMaterial *m_pRegMaterial;
    TUINT32 m_iNumTextures;
    TTexture *m_pTextures[6];
    TCHAR m_szName[0x20];
};

class TMesh : public TObject {
public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    static TClass ms_oClass;

    TMesh()
    {
        m_pMaterial = TNULL;
        m_pOwnerShader = TNULL;
        m_State = 0;
    }
    virtual ~TMesh() {}
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual TBOOL Create();
    virtual TBOOL Render();
    virtual void OnDestroy() { m_State &= ~State_Created; }

    TMaterial *m_pMaterial;
    TShader *m_pOwnerShader;
    TUINT32 m_State;
};

class ASkinMaterial;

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
    virtual void *CreateMesh(const TCHAR *a_szName) = 0;
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity) = 0;
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity) = 0;
    virtual void RemoveLight(TINT a_iIndex) = 0;
    virtual void EnableClouds(TBOOL a_bEnable);
    virtual TBOOL IsEnabledClouds();
    virtual TBOOL IsCapablePointLights();
    virtual void SetPointLights(TBOOL a_bEnable);
    virtual TBOOL IsPointLightsEnabled();

    TINT m_iUnk10;
    TINT m_iUnk14;
    TFLOAT m_fUnk18;
    TINT m_iUnk1C;
};

class ASkinMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    ASkinMaterial();
    virtual ~ASkinMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode, TBOOL a_bUnk);
    virtual void Unk7F037CEC(TINT a_iUnk, TINT a_iIndex) __asm__("fn_7F037CEC");

    BLENDMODE m_eBlendMode;
    TINT m_iUnk50;
};

class ASkinMesh : public TMesh {
    TDECLARE_CLASS();

public:
    ASkinMesh();
    virtual ~ASkinMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnk10;
    TMaterial *m_pUnk14;
};

TDEFINE_CLASS_NORUNTIME(ASkinShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASkinMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASkinMesh, TMesh, 0x10000, 1);

ASkinShader::ASkinShader()
    : m_iUnk10(0), m_iUnk14(128), m_fUnk18(1.0f), m_iUnk1C(0)
{
}

ASkinShader::~ASkinShader()
{
}

ASkinMaterial::ASkinMaterial()
    : m_eBlendMode(BLENDMODE_DEFAULT), m_iUnk50(1)
{
}

ASkinMaterial::~ASkinMaterial()
{
}

void ASkinMaterial::SetBlendMode(BLENDMODE a_eBlendMode, TBOOL a_bUnk)
{
    if (a_bUnk != TFALSE)
        return;

    m_eBlendMode = a_eBlendMode;
    m_Flags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_Flags |= FLAGS_BLENDING;
}

ASkinMesh::ASkinMesh()
    : m_uiUnk10(0), m_pUnk14(TNULL)
{
}

ASkinMesh::~ASkinMesh()
{
}

void ASkinMesh::OnDestroy()
{
    AModelLoader::DestroyMaterial(m_pMaterial);
    if (m_pUnk14 != TNULL)
        AModelLoader::DestroyMaterial(m_pUnk14);
    TMesh::OnDestroy();
}

inline const TCHAR *ASkinShader::GetShaderPrefix() { return "ss_"; }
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

inline TBOOL ASkinMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode, TFALSE);
    return TMaterial::Create();
}

inline void ASkinMaterial::Unk7F037CEC(TINT, TINT) {}

inline TBOOL ASkinMaterial::Create()
{
    return TMaterial::Create();
}
