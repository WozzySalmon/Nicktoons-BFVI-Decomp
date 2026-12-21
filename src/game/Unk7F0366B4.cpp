// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASpriteShaderHAL, ASpriteMaterialHAL and ASpriteMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TNodeList.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector2.h"
#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TIndexPoolResourceInterface.h"

class ASpriteMaterial;
class ASpriteMesh;
class TShader;
class TMaterial;
class TMesh;

class TShader : public TObject {
public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    TBOOL IsValidated() const { return (m_State & State_Validated) != 0; }

    virtual ~TShader();
    virtual void OnDestroy() __asm__("OnDestroy__7TShader");
    virtual void Flush() __asm__("Flush__7TShader");
    virtual void StartFlush() = 0;
    virtual void EndFlush() = 0;
    virtual TBOOL Create() __asm__("Create__7TShader");
    virtual TBOOL Validate() __asm__("Validate__7TShader");
    virtual void Invalidate() __asm__("Invalidate__7TShader");
    virtual const TCHAR *Unk7F036650() = 0;
    virtual void Render(void *a_pRenderPacket) = 0;

    TUINT32 m_State;        // 0x4
    TShader *m_pNextShader; // 0x8

    static TClass ms_oClass;
};

class TMaterial : public TObject {
public:
    TMaterial() __asm__("__9TMaterial");
    virtual ~TMaterial();
    virtual void OnDestroy() __asm__("OnDestroy__9TMaterial");
    virtual TBOOL Create() __asm__("Create__9TMaterial");
    virtual void PreRender() __asm__("PreRender__9TMaterial");
    virtual void PostRender() __asm__("PostRender__9TMaterial");

    void SetFlags(TUINT32 a_eFlags, TBOOL a_bEnable) __asm__("SetFlags__9TMaterialUli");

    TUINT32 m_Flags;       // 0x04
    TShader *m_pShader;    // 0x08
    TUINT8 m_aUnk0C[0x40]; // 0x0C

    static TClass ms_oClass;
};

class TMesh : public TObject {
public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    TMesh()
    {
        m_pMaterial = TNULL;
        m_pOwnerShader = TNULL;
        m_State = 0;
    }
    virtual ~TMesh() {}

    virtual TBOOL Validate() __asm__("Validate__5TMesh");
    virtual void Invalidate() __asm__("Invalidate__5TMesh");
    virtual TBOOL Create() __asm__("Create__5TMesh");
    virtual TBOOL Render() __asm__("Render__5TMesh");
    virtual void OnDestroy() __asm__("OnDestroy__5TMesh");

    TMaterial *m_pMaterial;  // 0x4
    TShader *m_pOwnerShader; // 0x8
    TUINT32 m_State;         // 0xC

    static TClass ms_oClass;
};

class ASpriteMeshNode : public TNodeList<ASpriteMeshNode>::TNode {
public:
    ASpriteMesh *m_pMesh; // 0xC
};

struct ASpriteShaderFlags {
    TUINT32 m_uiUnk0 : 5;
    TUINT32 m_bTransformEnabled : 1;
    TUINT32 m_uiUnk6 : 26;
};

class ASpriteShader : public TShader {
    TDECLARE_CLASS();

public:
    ASpriteShader() __asm__("fn_7F034D70");
    virtual ~ASpriteShader();

    virtual void OnDestroy();
    virtual TBOOL Create() __asm__("fn_7F035038");
    virtual const TCHAR *Unk7F036650();

    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASpriteMesh *CreateMesh(TINT a_iUnk) = 0;
    virtual ASpriteMesh *CreateMeshPool(TINT a_iNumMeshes, TUINT32 *a_puiStride) = 0;
    virtual void Unk7F036B5C(TINT a_iUnk) = 0;
    virtual void Unk7F036B60(TINT a_iUnk) = 0;
    virtual void Unk7F036B64(TINT a_iUnk) = 0;
    virtual void Unk7F036B68(TINT a_iUnk) = 0;
    virtual void Unk7F036B6C(TINT a_iUnk) = 0;

    virtual void SetTransformEnabled(TINT a_iEnable);

    virtual void Unk7F036B70(TINT a_iUnk, TINT a_iUnk2) = 0;
    virtual void Unk7F036B74(TINT a_iUnk, TINT a_iUnk2) = 0;
    virtual void Unk7F036B78(TINT a_iUnk) = 0;
    virtual void Unk7F036BA4(TINT a_iUnk) = 0;
    virtual void Unk7F036B7C(TINT a_iUnk) = 0;

    virtual void SetMaterial(ASpriteMaterial *a_pMaterial);
    virtual void Unk7F036648(TINT a_iUnk);
    virtual void Unk7F036BA0() = 0;

    virtual void SetTransform(const TMatrix44 &a_rcTransform);
    virtual void Unk7F035254(const TFLOAT a_fX1, const TFLOAT a_fY1, const TFLOAT a_fX2, const TFLOAT a_fY2,
                             const TFLOAT a_fX3, const TFLOAT a_fY3, const TFLOAT a_fZ, const TFLOAT a_fU1,
                             const TFLOAT a_fV1, const TFLOAT a_fU2, const TFLOAT a_fV2, const TFLOAT a_fU3,
                             const TFLOAT a_fV3) __asm__("fn_7F035254");
    virtual void Unk7F0351D8(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                             const TVector2 &a_rUV2, const TVector2 &a_rPos3, const TVector2 &a_rUV3, TFLOAT a_fZ);
    virtual void Unk7F0355F8(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ, TFLOAT a_fU1,
                             TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2) __asm__("fn_7F0355F8");
    virtual void Unk7F03559C(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                             const TVector2 &a_rUV2, TFLOAT a_fZ);
    virtual void Unk7F0359E0(const TVector2 *a_pPositions, const TVector2 *a_pUVs, TINT a_iNumVertices) __asm__("fn_7F0359E0");
    virtual void Unk7F035D94(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ) __asm__("fn_7F035D94");
    virtual void Unk7F035D00(const TVector2 &a_rFrom, const TVector2 &a_rTo, TFLOAT a_fZ);
    virtual void Unk7F035E50(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ) __asm__("fn_7F035E50");
    virtual void Unk7F035F68(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ) __asm__("fn_7F035F68");
    virtual void Unk7F036BA8() = 0;
    virtual void Unk7F036BAC() = 0;

    virtual void BeginMeshGeneration();
    virtual void EndMeshGeneration() __asm__("fn_7F036258");

    void Unk7F036010(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ) __asm__("fn_7F036010");
    ASpriteMesh *Unk7F036308();

    TUINT8 m_aUnkC[4];                                    // 0x0C
    TUINT32 m_uiFlags;                                    // 0x10
    TUINT8 m_aUnk14[0x18];                                // 0x14
    ASpriteMaterial *m_pMaterial;                         // 0x2C
    TUINT32 m_uiColour;                                   // 0x30
    TUINT8 m_aUnk34[0x1C];                                // 0x34
    TMatrix44 m_mTransform;                               // 0x50
    TBOOL m_bTransformChanged;                             // 0x90
    TNodeList<ASpriteMeshNode> m_lMeshes;                 // 0x94
    TNodeList<ASpriteMeshNode>::Iterator m_itCurrentMesh; // 0xA4
    TUINT8 m_aUnkA8[0x30];                                // 0xA8
    TINT m_iNumIndices;                                   // 0xD8
    TINT m_iNumVertices;                                  // 0xDC
    ASpriteMaterial *m_pLineMaterial;                     // 0xE0
    ASpriteMaterial *m_pFillMaterial;                     // 0xE4
    TUINT32 m_uiMeshFlags;                                // 0xE8
    TUINT16 m_uiMaxVertices;                              // 0xEC
    TUINT16 m_uiMaxIndices;                               // 0xEE
    ASpriteMesh *m_pInitialMeshAllocation;                // 0xF0
    TUINT8 m_aUnkF4[0xC];                                 // 0xF4
};

class ASpriteMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    ASpriteMaterial() __asm__("__15ASpriteMaterial");
    virtual ~ASpriteMaterial();
    virtual void SetBlendMode(TINT a_eBlendMode);
    virtual void SetPrimitiveType(TINT a_ePrimitiveType);

    TUINT32 m_auiUnk48[1];    // 0x4C
    TINT m_ePrimitiveType;    // 0x50
    TINT m_eBlendMode;        // 0x54
};

class ASpriteMesh : public TMesh {
    TDECLARE_CLASS();

public:
    ASpriteMesh() __asm__("fn_7F03639C");
    virtual ~ASpriteMesh();

    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual TBOOL Create(TUINT32 a_uiFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices) = 0;
    virtual TBOOL Lock(void *a_pLockBuffer);
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices);

    TUINT32 m_iUnk10;                            // 0x10
    TUINT16 m_uiNumVertices;                     // 0x14
    TUINT16 m_uiNumIndices;                      // 0x16
    TVertexPoolResourceInterface *m_pVertexPool; // 0x18
    TIndexPoolResourceInterface *m_pIndexPool;   // 0x1C
};

class ASpriteShaderHAL : public ASpriteShader {
    TDECLARE_CLASS();

public:
    ASpriteShaderHAL();
    virtual ~ASpriteShaderHAL();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void Render(void *a_pRenderPacket);

    virtual TMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual ASpriteMesh *CreateMesh(TINT a_iUnk);
    virtual ASpriteMesh *CreateMeshPool(TINT a_iNumMeshes, TUINT32 *a_puiStride);
    virtual void Unk7F036B5C(TINT a_iUnk);
    virtual void Unk7F036B60(TINT a_iUnk);
    virtual void Unk7F036B64(TINT a_iUnk);
    virtual void Unk7F036B68(TINT a_iUnk);
    virtual void Unk7F036B6C(TINT a_iUnk);
    virtual void Unk7F036B70(TINT a_iUnk, TINT a_iUnk2);
    virtual void Unk7F036B74(TINT a_iUnk, TINT a_iUnk2);
    virtual void Unk7F036B78(TINT a_iUnk);
    virtual void Unk7F036BA4(TINT a_iUnk);
    virtual void Unk7F036B7C(TINT a_iUnk);
    virtual void SetMaterial(ASpriteMaterial *a_pMaterial);
    virtual void Unk7F036BA0();
    virtual void Unk7F036BA8();
    virtual void Unk7F036BAC();
    virtual void BeginMeshGeneration();
    virtual void EndMeshGeneration();
};

class ASpriteMaterialHAL : public ASpriteMaterial {
    TDECLARE_CLASS();

public:
    ASpriteMaterialHAL();
    virtual ~ASpriteMaterialHAL();

    virtual void PreRender();
    virtual void PostRender();
};

class ASpriteMeshHAL : public ASpriteMesh {
    TDECLARE_CLASS();

public:
    ASpriteMeshHAL();
    virtual ~ASpriteMeshHAL();

    virtual TBOOL Create(TUINT32 a_uiFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices);
    virtual TBOOL Render();
};

TClass *ASpriteShaderHAL::GetClass() const { return &ms_oClass; }
TObject *ASpriteShaderHAL::CreateTObject() { return (TObject *)new ASpriteShaderHAL(); }
TObject *ASpriteShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASpriteShaderHAL(); }
void ASpriteShaderHAL::InitialiseClass() {}
void ASpriteShaderHAL::DeinitialiseClass() {}
TClass ASpriteShaderHAL::ms_oClass("ASpriteShaderHAL", &ASpriteShader::ms_oClass, ASpriteShaderHAL::CreateTObject, ASpriteShaderHAL::CreateTObjectInPlace,
                       ASpriteShaderHAL::InitialiseClass, ASpriteShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASpriteShaderHAL), 16);

ASpriteShaderHAL::~ASpriteShaderHAL() {}

TClass *ASpriteMaterialHAL::GetClass() const { return &ms_oClass; }
TObject *ASpriteMaterialHAL::CreateTObject() { return (TObject *)new ASpriteMaterialHAL(); }
TObject *ASpriteMaterialHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASpriteMaterialHAL(); }
void ASpriteMaterialHAL::InitialiseClass() {}
void ASpriteMaterialHAL::DeinitialiseClass() {}
TClass ASpriteMaterialHAL::ms_oClass("ASpriteMaterialHAL", &ASpriteMaterial::ms_oClass, ASpriteMaterialHAL::CreateTObject, ASpriteMaterialHAL::CreateTObjectInPlace,
                       ASpriteMaterialHAL::InitialiseClass, ASpriteMaterialHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASpriteMaterialHAL), 4);

ASpriteMaterialHAL::~ASpriteMaterialHAL() {}

TClass *ASpriteMeshHAL::GetClass() const { return &ms_oClass; }
TObject *ASpriteMeshHAL::CreateTObject() { return (TObject *)new ASpriteMeshHAL(); }
TObject *ASpriteMeshHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASpriteMeshHAL(); }
void ASpriteMeshHAL::InitialiseClass() {}
void ASpriteMeshHAL::DeinitialiseClass() {}
TClass ASpriteMeshHAL::ms_oClass("ASpriteMeshHAL", &ASpriteMesh::ms_oClass, ASpriteMeshHAL::CreateTObject, ASpriteMeshHAL::CreateTObjectInPlace,
                       ASpriteMeshHAL::InitialiseClass, ASpriteMeshHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASpriteMeshHAL), 4);

void ASpriteShaderHAL::Unk7F036B5C(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B60(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B64(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B68(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B6C(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B70(TINT a_iUnk, TINT a_iUnk2) {}
void ASpriteShaderHAL::Unk7F036B74(TINT a_iUnk, TINT a_iUnk2) {}
void ASpriteShaderHAL::Unk7F036B78(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B7C(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036BA0() {}
void ASpriteShaderHAL::Render(void *a_pRenderPacket) {}
void ASpriteShaderHAL::Flush() {}
void ASpriteShaderHAL::StartFlush() {}
void ASpriteShaderHAL::EndFlush() {}
void ASpriteShaderHAL::Unk7F036BA4(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036BA8() {}
void ASpriteShaderHAL::Unk7F036BAC() {}

void ASpriteMaterialHAL::PreRender() {}
void ASpriteMaterialHAL::PostRender() {}

TBOOL ASpriteMeshHAL::Render() { return TTRUE; }

ASpriteShaderHAL::ASpriteShaderHAL() {}

void ASpriteShaderHAL::OnDestroy()
{
    ASpriteShader::OnDestroy();
}

TBOOL ASpriteShaderHAL::Validate()
{
    if (IsValidated())
        return TTRUE;
    return TShader::Validate();
}

void ASpriteShaderHAL::Invalidate()
{
    if (IsValidated())
        TShader::Invalidate();
}

void ASpriteShaderHAL::SetMaterial(ASpriteMaterial *a_pMaterial)
{
    ASpriteShader::SetMaterial(a_pMaterial);
}

void ASpriteShaderHAL::BeginMeshGeneration()
{
    ASpriteShader::BeginMeshGeneration();
}

void ASpriteShaderHAL::EndMeshGeneration()
{
    ASpriteShader::EndMeshGeneration();
}

ASpriteMeshHAL::ASpriteMeshHAL() {}

ASpriteMeshHAL::~ASpriteMeshHAL() {}

TBOOL ASpriteMeshHAL::Create(TUINT32 a_uiFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices)
{
    m_iUnk10 = a_uiFlags;
    m_State |= State_Created;
    return TTRUE;
}

extern const TCHAR lbl_80047EC8[] __asm__("lbl_80047EC8");
extern const TCHAR lbl_80047ED0[] __asm__("lbl_80047ED0");

TBOOL ASpriteShaderHAL::Create()
{
    TBOOL bCreated = ASpriteShader::Create();
    if (bCreated) {
        m_pLineMaterial = (ASpriteMaterial *)CreateMaterial(lbl_80047EC8);
        m_pFillMaterial = (ASpriteMaterial *)CreateMaterial(lbl_80047ED0);
        m_pLineMaterial->Create();
        m_pFillMaterial->Create();
        m_pLineMaterial->SetPrimitiveType(1);
        m_pLineMaterial->SetBlendMode(1);
        m_pFillMaterial->SetBlendMode(1);
    }
    return bCreated;
}

ASpriteMesh *ASpriteShaderHAL::CreateMesh(TINT a_iUnk)
{
    Validate();
    ASpriteMeshHAL *pMesh = new ASpriteMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

ASpriteMesh *ASpriteShaderHAL::CreateMeshPool(TINT a_iNumMeshes, TUINT32 *a_puiStride)
{
    ASpriteMeshHAL *pMeshes = (ASpriteMeshHAL *)TMalloc(sizeof(ASpriteMeshHAL) * a_iNumMeshes);

    for (TINT i = 0; i < a_iNumMeshes; i++) {
        ASpriteMeshHAL *pMesh = new (&pMeshes[i]) ASpriteMeshHAL();
        pMesh->m_pOwnerShader = this;
    }

    *a_puiStride = sizeof(ASpriteMeshHAL);
    return pMeshes;
}

TMaterial *ASpriteShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    Validate();
    ASpriteMaterialHAL *pMaterial = new ASpriteMaterialHAL();
    pMaterial->m_pShader = this;
    pMaterial->SetFlags(1, TTRUE);
    return pMaterial;
}

ASpriteMaterialHAL::ASpriteMaterialHAL()
{
    for (TUINT32 i = 0; i < 1; i++)
        m_auiUnk48[i] = 0;
}
