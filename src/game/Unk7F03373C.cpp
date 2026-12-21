// ASysShader, ASysMaterial and ASysMesh: the simple textured shader, its
// material and its mesh.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TIndexFactoryResourceInterface.h"
#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class TRegMaterial;
class TTexture;

class TShader : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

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
    TDECLARE_CLASS();

public:
    enum {
        FLAGS_BLENDING = 2,
        FLAGS_CREATED = 4,
    };

    TMaterial() __asm__("__9TMaterial");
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

class TMesh : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    TMesh() TSTRIPPED;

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

inline TMesh::TMesh()
{
    m_pMaterial = TNULL;
    m_pOwnerShader = TNULL;
    m_State = 0;
}

class ASysMaterial;
class ASysMesh;

class ASysShader : public TShader, public TSingleton<ASysShader> {
    TDECLARE_CLASS();

public:
    ASysShader();
    virtual ~ASysShader();
    virtual const TCHAR *GetShaderPrefix();
    virtual ASysMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASysMesh *CreateMesh(const TCHAR *a_szName) = 0;
    virtual TBOOL IsLightScattering();
    virtual void SetLightScattering(TBOOL a_bEnabled);
};

class ASysMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    ASysMaterial();
    virtual ~ASysMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    TTexture *m_pTexture;   // 0x4C
    TUINT m_uiUnk50;        // 0x50
    TUINT m_uiUnk54;        // 0x54
    TUINT m_uiUnk58;        // 0x58
    BLENDMODE m_eBlendMode; // 0x5C
    TVector4 m_vUnk60;      // 0x60
};

class ASysMesh : public TMesh {
    TDECLARE_CLASS();

public:
    typedef TUINT32 FLAGS;
    enum {
        FLAGS_VERTICES_STATIC = 0x1,
        FLAGS_VERTICES_DYNAMIC = 0x2,
        FLAGS_VERTICES_DYNAMIC_APPEND = 0x4,
        FLAGS_INDICES_STATIC = 0x8,
        FLAGS_INDICES_DYNAMIC = 0x10,
        FLAGS_INDICES_DYNAMIC_APPEND = 0x20,
        FLAGS_INDICES_TRISTRIP = 0x40,
        FLAGS_LOCKED = 0x8000,
    };

    struct LockBuffer {
        TVertexPoolResourceInterface::LockBuffer VertexLock;
        TIndexPoolResourceInterface::LockBuffer IndexLock;
    };

    ASysMesh();
    virtual ~ASysMesh();

    virtual TBOOL Validate();
    virtual void Invalidate();

    virtual TBOOL CreatePools(FLAGS a_eFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices);
    virtual TBOOL Create(void *a_pUnk, const TCHAR *a_szSomeString);
    virtual TBOOL Lock(LockBuffer &a_rLockBuffer);
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices);
    virtual TVertexPoolResourceInterface *GetVertexPool();
    virtual TIndexPoolResourceInterface *GetIndexPool();
    virtual void SetZBias(TINT a_iZBias) = 0;

    TBOOL CreateResource();
    void DestroyResources();
    TBOOL Unk7F033CB8();

    FLAGS m_uiFlags;                             // 0x10
    TUINT16 m_uiMaxVertices;                     // 0x14
    TUINT16 m_uiMaxIndices;                      // 0x16
    TString8 m_SomeString;                       // 0x18
    TVertexPoolResourceInterface *m_pVertexPool; // 0x24
    TIndexPoolResourceInterface *m_pIndexPool;   // 0x28
    TBOOL m_bFlag1;                              // 0x2C
    TBOOL m_bFlag2;                              // 0x30
};

inline TBOOL ASysShader::IsLightScattering() { return TFALSE; }
inline void ASysShader::SetLightScattering(TBOOL a_bEnabled) {}
inline const TCHAR *ASysShader::GetShaderPrefix() { return ""; }

inline TBOOL ASysMaterial::Create(BLENDMODE a_eBlendMode)
{
    return TMaterial::Create();
}

inline TBOOL ASysMaterial::Create()
{
    return TMaterial::Create();
}

TDEFINE_CLASS_NORUNTIME(ASysShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASysMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASysMesh, TMesh, 0x10000, 1);

ASysShader::ASysShader()
{
}

ASysShader::~ASysShader()
{
}

ASysMaterial::ASysMaterial()
    : m_eBlendMode(BLENDMODE_DEFAULT), m_vUnk60(1.0f, 1.0f, 1.0f, 1.0f)
{
}

ASysMaterial::~ASysMaterial()
{
}

void ASysMaterial::SetBlendMode(BLENDMODE a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
}

ASysMesh::ASysMesh()
    : m_uiFlags(0), m_uiMaxVertices(0), m_uiMaxIndices(0)
{
    m_pVertexPool = TNULL;
    m_pIndexPool = TNULL;
    m_bFlag1 = TFALSE;
    m_bFlag2 = TFALSE;
}

ASysMesh::~ASysMesh()
{
}

TBOOL ASysMesh::Validate()
{
    if (m_State & State_Validated)
        return TTRUE;

    if (m_SomeString.Length() != 0) {
        if (!Unk7F033CB8())
            return TFALSE;
    } else if (!m_pVertexPool || !m_pIndexPool) {
        return TFALSE;
    }

    m_pVertexPool->Validate();
    m_pIndexPool->Validate();
    return TMesh::Validate();
}

void ASysMesh::Invalidate()
{
    if (m_State & State_Validated) {
        DestroyResources();
        TMesh::Invalidate();
    }
}

TBOOL ASysMesh::CreatePools(FLAGS a_eFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices)
{
    m_uiFlags = a_eFlags;
    m_uiMaxVertices = a_uiMaxVertices;
    m_uiMaxIndices = a_uiMaxIndices;

    if (!CreateResource())
        return TFALSE;

    return TMesh::Create();
}

TBOOL ASysMesh::Create(void *a_pUnk, const TCHAR *a_szSomeString)
{
    m_SomeString = a_szSomeString;
    return TMesh::Create();
}

TBOOL ASysMesh::CreateResource()
{
    TUINT16 uiPoolFlags = 0;
    TVertexFactoryResourceInterface *pVertexFactory =
        (TVertexFactoryResourceInterface *)TRenderInterface::GetSingleton()->GetSystemResource(1);

    if (m_uiFlags & FLAGS_VERTICES_STATIC)
        uiPoolFlags = 1;
    else if (m_uiFlags & FLAGS_VERTICES_DYNAMIC)
        uiPoolFlags = 2;
    else if (m_uiFlags & FLAGS_VERTICES_DYNAMIC_APPEND)
        uiPoolFlags = 4;

    m_pVertexPool = pVertexFactory->CreatePoolResource(m_uiMaxVertices, uiPoolFlags);

    uiPoolFlags = 0;
    TIndexFactoryResourceInterface *pIndexFactory =
        (TIndexFactoryResourceInterface *)TRenderInterface::GetSingleton()->GetSystemResource(10);

    TUINT16 uiType = (m_uiFlags & FLAGS_INDICES_TRISTRIP) ? 8 : 0x10;

    if (m_uiFlags & FLAGS_INDICES_STATIC)
        uiPoolFlags = 1;
    else if (m_uiFlags & FLAGS_INDICES_DYNAMIC)
        uiPoolFlags = 2;
    else if (m_uiFlags & FLAGS_INDICES_DYNAMIC_APPEND)
        uiPoolFlags = 4;

    m_pIndexPool = pIndexFactory->CreatePoolResource(m_uiMaxIndices, uiPoolFlags | uiType);

    Validate();
    return TTRUE;
}

void ASysMesh::DestroyResources()
{
    if (m_pVertexPool) {
        TRenderInterface::GetSingleton()->DestroyResource(m_pVertexPool);
        m_pVertexPool = TNULL;
    }

    if (m_pIndexPool) {
        TRenderInterface::GetSingleton()->DestroyResource(m_pIndexPool);
        m_pIndexPool = TNULL;
    }

    m_uiFlags = 0;
    m_uiMaxVertices = 0;
    m_uiMaxIndices = 0;
}

TBOOL ASysMesh::Unk7F033CB8()
{
    return TTRUE;
}

TBOOL ASysMesh::Lock(LockBuffer &a_rLockBuffer)
{
    if (m_pVertexPool->Lock(&a_rLockBuffer.VertexLock) && m_pIndexPool->Lock(&a_rLockBuffer.IndexLock)) {
        m_uiFlags |= FLAGS_LOCKED;
        return TTRUE;
    }

    return TFALSE;
}

void ASysMesh::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
    if (a_uiNumVertices == 0xFFFF)
        a_uiNumVertices = m_pVertexPool->m_uiNumVertices;

    if (a_uiNumIndices == 0xFFFF)
        a_uiNumIndices = m_pIndexPool->m_uiNumIndices;

    m_pVertexPool->Unlock(a_uiNumVertices);
    m_pIndexPool->Unlock(a_uiNumIndices);
    m_uiFlags &= ~FLAGS_LOCKED;
}

TVertexPoolResourceInterface *ASysMesh::GetVertexPool()
{
    return m_pVertexPool;
}

TIndexPoolResourceInterface *ASysMesh::GetIndexPool()
{
    return m_pIndexPool;
}
