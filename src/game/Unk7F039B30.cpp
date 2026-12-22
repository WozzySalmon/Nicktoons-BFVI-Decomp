// Registers classes AWorldShader, AWorldMaterial and AWorldMesh.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TMesh.h"
#include "toshi/TShader.h"
#include "game/AModelLoader.h"

class AWorldShader;
class AWorldMaterial;
class AWorldMesh;
class TTexture;
class TRegMaterial;

class TMaterial : public TObject {
public:
    static TClass ms_oClass;

    enum {
        FLAGS_BLENDING = 8,
        FLAGS_CREATED = 0x10,
    };

    TMaterial() __asm__("__9TMaterial");
    virtual ~TMaterial();
    virtual void OnDestroy() __asm__("OnDestroy__9TMaterial");
    virtual TBOOL Create() __asm__("Create__9TMaterial");
    virtual void PreRender() __asm__("PreRender__9TMaterial");
    virtual void PostRender() __asm__("PostRender__9TMaterial");

    TUINT32 m_Flags;
    TShader *m_pShader;
    TRegMaterial *m_pRegMaterial;
    TUINT32 m_iNumTex;
    TTexture *m_pTextures[6];
    TCHAR m_szName[0x20];
};

class AMesh : public TMesh {
public:
    static TClass ms_oClass;

    AMesh() __asm__("fn_7F0335C8");
    virtual ~AMesh();

    TUINT32 m_uiUnk10;
    TUINT32 m_uiUnk14;
};

class AWorldShader : public TShader, public TSingleton<AWorldShader> {
    TDECLARE_CLASS();

public:
    AWorldShader();
    virtual ~AWorldShader();
    virtual void EnableRenderEnvMap(TBOOL a_bEnable);
    virtual TBOOL IsHighEndSkinning();
    virtual void EnableHighEndSkinning(TBOOL a_bEnable);
    virtual TBOOL IsCapableHighEndSkinning();
    virtual TBOOL IsLightScattering();
    virtual void SetLightScattering(TBOOL a_bEnable);
    virtual TBOOL IsAlphaBlendMaterial();
    virtual void SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial);
    virtual const TCHAR *GetShaderPrefix();
    virtual AWorldMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual AWorldMesh *CreateMesh(const TCHAR *a_szName) = 0;

    TUINT m_uiUnk10;
    TFLOAT m_fUnk14;
    TUINT m_uiUnk18;
};

class AWorldMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    AWorldMaterial();
    virtual ~AWorldMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode, TINT a_iStage);
    virtual void Unk7F039FC4(TINT a_iStage);

    void Unk7F039CD8(TINT a_iIndex, TFLOAT a_fUnk1, TFLOAT a_fUnk2);
    void Unk7F039CF0(TFLOAT *a_pfUnk1, TFLOAT *a_pfUnk2, TINT a_iIndex);

    TTexture *m_aTextures[4];
    BLENDMODE m_eBlendMode;
    TFLOAT m_aUnk60[2];
    TFLOAT m_aUnk68[2];
};

class AWorldMesh : public AMesh {
    TDECLARE_CLASS();

public:
    AWorldMesh();
    virtual ~AWorldMesh();
    virtual void OnDestroy();
};

TDEFINE_CLASS_NORUNTIME(AWorldShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(AWorldMaterial, TMaterial, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(AWorldMesh, AMesh, 0x10000, 1);

AWorldShader::AWorldShader()
    : m_fUnk14(0.5f), m_uiUnk18(0)
{
}

AWorldShader::~AWorldShader()
{
}

AWorldMaterial::AWorldMaterial()
    : m_eBlendMode(BLENDMODE_DEFAULT)
{
    for (TINT i = 0; i < 2; i++)
    {
        m_aUnk68[i] = 0.0f;
        m_aUnk60[i] = 0.0f;
    }

    for (TINT i = 3; i >= 0; i--)
        m_aTextures[i] = TNULL;
}

AWorldMaterial::~AWorldMaterial()
{
}

void AWorldMaterial::Unk7F039CD8(TINT a_iIndex, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_aUnk60[a_iIndex] = a_fUnk1;
    m_aUnk68[a_iIndex] = a_fUnk2;
}

void AWorldMaterial::Unk7F039CF0(TFLOAT *a_pfUnk1, TFLOAT *a_pfUnk2, TINT a_iIndex)
{
    *a_pfUnk1 = m_aUnk60[a_iIndex];
    *a_pfUnk2 = m_aUnk68[a_iIndex];
}

void AWorldMaterial::SetBlendMode(BLENDMODE a_eBlendMode, TINT a_iStage)
{
    if (a_iStage != 0)
        return;

    m_eBlendMode = a_eBlendMode;
    m_Flags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_Flags |= FLAGS_BLENDING;
}

AWorldMesh::AWorldMesh()
{
}

AWorldMesh::~AWorldMesh()
{
}

void AWorldMesh::OnDestroy()
{
    AModelLoader::DestroyMaterial(m_pMaterial);
    m_State &= ~State_Created;
}

TBOOL AWorldMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode, 0);
    return TMaterial::Create();
}

void AWorldShader::EnableRenderEnvMap(TBOOL a_bEnable) {}

TBOOL AWorldShader::IsHighEndSkinning() { return TTRUE; }

void AWorldShader::EnableHighEndSkinning(TBOOL a_bEnable) {}

TBOOL AWorldShader::IsCapableHighEndSkinning() { return TTRUE; }

TBOOL AWorldShader::IsLightScattering() { return TFALSE; }

void AWorldShader::SetLightScattering(TBOOL a_bEnable) {}

TBOOL AWorldShader::IsAlphaBlendMaterial() { return TFALSE; }

void AWorldShader::SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) {}

const TCHAR *AWorldShader::GetShaderPrefix() { return "ws_"; }

void AWorldMaterial::Unk7F039FC4(TINT a_iStage) {}

TBOOL AWorldMaterial::Create()
{
    return TMaterial::Create();
}
