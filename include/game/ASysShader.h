#ifndef GAME_ASYSSHADER_H
#define GAME_ASYSSHADER_H

#include "toshi/TMaterial.h"
#include "toshi/TMesh.h"
#include "toshi/TShader.h"
#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TVertexPoolResourceInterface.h"

class TTexture;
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
        BLENDMODE_TRANSLUCENT,
        BLENDMODE_2,
        BLENDMODE_ADDITIVE,
        BLENDMODE_4,
        BLENDMODE_5
    };

    ASysMaterial();
    virtual ~ASysMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    TTexture *m_pTexture;   // 0x4C
    TUINT m_uiUnused50;        // 0x50
    TUINT m_uiUnused54;        // 0x54
    TUINT m_uiUnused58;        // 0x58
    BLENDMODE m_eBlendMode; // 0x5C
    TVector4 m_vUnused60;      // 0x60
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
    virtual TBOOL Create(void *a_pUnused, const TCHAR *a_szSomeString);
    virtual TBOOL Lock(LockBuffer &a_rLockBuffer);
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices);
    virtual TVertexPoolResourceInterface *GetVertexPool();
    virtual TIndexPoolResourceInterface *GetIndexPool();
    virtual void SetZBias(TINT a_iZBias) = 0;

    TBOOL CreateResource();
    void DestroyResources();
    TBOOL Unk7F033CB8();

    TUINT16 GetMaxVertices() const TSTRIPPED;

    FLAGS m_uiFlags;                             // 0x10
    TUINT16 m_uiMaxVertices;                     // 0x14
    TUINT16 m_uiMaxIndices;                      // 0x16
    TString8 m_SomeString;                       // 0x18
    TVertexPoolResourceInterface *m_pVertexPool; // 0x24
    TIndexPoolResourceInterface *m_pIndexPool;   // 0x28
    TBOOL m_bUnused1;                            // 0x2C
    TBOOL m_bUnused2;                            // 0x30
};

inline TUINT16 ASysMesh::GetMaxVertices() const
{
    return m_uiMaxVertices;
}

#endif
