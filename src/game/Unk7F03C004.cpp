// AStaticInstanceShader, AStaticInstanceMaterial and AStaticInstanceMesh
// (the static instance shader, its material and its mesh), in one file.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TMesh.h"
#include "toshi/TShader.h"
#include "game/AModelLoader.h"

class TShader;
class TMaterial;
class TTexture;
class TRegMaterial;
class AModelLoader;
class AStaticInstanceMesh;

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

class AStaticInstanceMesh : public TMesh {
    TDECLARE_CLASS();

public:
    virtual ~AStaticInstanceMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnk10;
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
