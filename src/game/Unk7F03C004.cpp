// AStaticInstanceShader, AStaticInstanceMaterial and AStaticInstanceMesh
// (the static instance shader, its material and its mesh), in one file.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"

class TShader;
class TMaterial;
class TTexture;
class TRegMaterial;
class AModelLoader;
class AStaticInstanceMesh;

class TShader : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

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

class AStaticInstanceShader : public TShader, public TSingleton<AStaticInstanceShader> {
    TDECLARE_CLASS();

public:
    virtual ~AStaticInstanceShader();
    virtual const TCHAR *GetShaderPrefix() { return "si_"; }
    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual AStaticInstanceMesh *CreateMesh(const TCHAR *a_szName) = 0;
};

class TMaterial : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        FLAGS_BLENDING = 8,
        FLAGS_CREATED = 0x10,
    };

    virtual ~TMaterial();
    virtual void OnDestroy();
    virtual TBOOL Create();
    virtual void PreRender();
    virtual void PostRender();

    TUINT32 m_Flags;
    TShader *m_pShader;
    TRegMaterial *m_pRegMaterial;
    TUINT32 m_iNumTex;
    TTexture *m_pTextures[6];
    TCHAR m_szName[0x20];
};

class AStaticInstanceMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    virtual ~AStaticInstanceMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    TTexture *m_aTextures[4];
    BLENDMODE m_eBlendMode;
};

inline TBOOL AStaticInstanceMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

inline TBOOL AStaticInstanceMaterial::Create()
{
    return TMaterial::Create();
}

class TMesh : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    virtual ~TMesh() {}
    virtual TBOOL Validate()
    {
        m_State |= State_Validated;
        return TTRUE;
    }
    virtual void Invalidate() { m_State &= ~State_Validated; }
    virtual TBOOL Create()
    {
        m_State |= State_Created;
        return TTRUE;
    }
    virtual TBOOL Render() { return TTRUE; }
    virtual void OnDestroy() { m_State &= ~State_Created; }

    TMaterial *m_pMaterial;
    TShader *m_pOwnerShader;
    TUINT32 m_State;
};

class AStaticInstanceMesh : public TMesh {
    TDECLARE_CLASS();

public:
    virtual ~AStaticInstanceMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnk10;
};

class AModelLoader {
public:
    static void DestroyMaterial(TMaterial *a_pMaterial);
};

TDEFINE_CLASS_NORUNTIME(AStaticInstanceShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AStaticInstanceMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(AStaticInstanceMesh, TMesh, 0x10000, 1);

AStaticInstanceShader::~AStaticInstanceShader()
{
}

AStaticInstanceMaterial::~AStaticInstanceMaterial()
{
}

void AStaticInstanceMaterial::SetBlendMode(BLENDMODE a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
    m_Flags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_Flags |= FLAGS_BLENDING;
}

AStaticInstanceMesh::~AStaticInstanceMesh()
{
}

void AStaticInstanceMesh::OnDestroy()
{
    AModelLoader::DestroyMaterial(m_pMaterial);
    TMesh::OnDestroy();
}
