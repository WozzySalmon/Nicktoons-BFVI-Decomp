// Unit game/Unk7F034D04: ASpriteShader, ASpriteMaterial and ASpriteMesh.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TNodeList.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector2.h"
#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TSingleton.h"
#include "toshi/TRenderInterface.h"

class ASpriteMaterial;
class ASpriteMesh;
class ASpriteShader;
class TShader;
class TMaterial;
class TMesh;

template <> class TSingleton<ASpriteShader> {
public:
    TSingleton();
    ~TSingleton();

    static ASpriteShader *ms_pSingleton __asm__("lbl_80135160");
};

class TUnk7F18585C {
public:
    TINT Unk7F185DE8(TINT a_iUnk0, TINT a_iUnk1);
};

union GXFIFOData {
    TFLOAT m_fValue;
    TUINT32 m_uiValue;
};

struct GXFIFO {
    TUINT8 m_aUnk[0x8000];
    GXFIFOData m_oData;
};

struct GXColor {
    TUINT8 r, g, b, a;
};

struct TUnk30 {
    TFLOAT m_af[3][4];
};

static inline void GXPosition3f32(const TFLOAT a_fX, const TFLOAT a_fY, const TFLOAT a_fZ)
{
    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    pFIFO->m_oData.m_fValue = a_fX;
    pFIFO->m_oData.m_fValue = a_fY;
    pFIFO->m_oData.m_fValue = a_fZ;
}

static inline void GXColor1u32(const TUINT32 a_uiColour)
{
    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    pFIFO->m_oData.m_uiValue = a_uiColour;
}

static inline void GXTexCoord2f32(const TFLOAT a_fS, const TFLOAT a_fT)
{
    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    pFIFO->m_oData.m_fValue = a_fS;
    pFIFO->m_oData.m_fValue = a_fT;
}

void fn_7F1855A4(TUnk30 *a_pOut, const TMatrix44 *a_pMatrix) __asm__("fn_7F1855A4");
void fn_8003EB54(const TUnk30 *a_pMatrix, TINT a_iType) __asm__("fn_8003EB54");
void fn_8003EBF4(TINT a_iUnk) __asm__("fn_8003EBF4");
void fn_8003BAF4(TINT a_iUnk) __asm__("fn_8003BAF4");
void fn_8003E718(TINT a_i0, TINT a_i1, TINT a_i2) __asm__("fn_8003E718");
void fn_8003A55C() __asm__("fn_8003A55C");
void fn_80039CD4(TINT a_i0, TINT a_i1) __asm__("fn_80039CD4");
void fn_8003A594(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003A594");
void fn_8003E66C(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3) __asm__("fn_8003E66C");
void fn_8003C96C(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TINT a_i6)
    __asm__("fn_8003C96C");
void fn_8003E6C0(TINT a_i0) __asm__("fn_8003E6C0");
void fn_8003C930(TINT a_i0) __asm__("fn_8003C930");
void fn_8003DCDC(TINT a_i0, TINT a_i1) __asm__("fn_8003DCDC");
void fn_8003B04C(TINT a_i0) __asm__("fn_8003B04C");
void fn_8003ADCC(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
    __asm__("fn_8003ADCC");
void fn_8003E170(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3) __asm__("fn_8003E170");
void fn_8003E74C(TINT a_i0) __asm__("fn_8003E74C");
void fn_8003E30C(TINT a_i0) __asm__("fn_8003E30C");
void fn_8003C760(TINT a_i0, GXColor a_oColour) __asm__("fn_8003C760");
void fn_8003C848(TINT a_i0, GXColor a_oColour) __asm__("fn_8003C848");
void fn_8003E0A0(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003E0A0");
void fn_8003B8D4(TINT a_i0, TINT a_i1, TINT a_i2) __asm__("fn_8003B8D4");

extern const TVector2 lbl_80136360[] __asm__("_8TVector2.VEC_ZERO");

class TShader : public TObject {
public:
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

    TUINT8 m_aUnk04[0x10];          // 0x04
    TUnk7F18585C *m_pTextures[6];   // 0x14
    TUINT8 m_aUnk2C[0x24];          // 0x2C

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
    ASpriteMeshNode(ASpriteMesh *a_pMesh) : m_pMesh(a_pMesh) {}

    ASpriteMesh *m_pMesh; // 0xC
};

// The transform-enabled flag is bit 26 of m_uiFlags.
struct ASpriteShaderFlags {
    TUINT32 m_uiUnk0 : 5;
    TUINT32 m_bTransformEnabled : 1;
    TUINT32 m_uiUnk6 : 26;
};

class ASpriteShader : public TShader, public TSingleton<ASpriteShader> {
    TDECLARE_CLASS();

public:
    ASpriteShader();
    virtual ~ASpriteShader();

    virtual void OnDestroy();
    virtual TBOOL Create() __asm__("fn_7F035038");
    virtual const TCHAR *Unk7F036650();

    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASpriteMesh *CreateMesh(TINT a_iUnk) = 0;
    virtual ASpriteMesh *CreateMeshPool(TINT a_iNumMeshes, TUINT32 *a_puiStride) = 0;
    virtual void Unk7F04C430(TINT a_iUnk) = 0;
    virtual void Unk7F04C434(TINT a_iUnk) = 0;
    virtual void Unk7F04C438(TINT a_iUnk) = 0;
    virtual void Unk7F04C43C(TINT a_iUnk) = 0;
    virtual void Unk7F04C440(TINT a_iUnk) = 0;

    virtual void SetTransformEnabled(TINT a_iEnable);

    virtual void Unk7F04C444(TINT a_iUnk, TINT a_iUnk2) = 0;
    virtual void Unk7F04C448(TINT a_iUnk, TINT a_iUnk2) = 0;
    virtual void Unk7F04C44C(TINT a_iUnk) = 0;
    virtual void Unk7F04C4C8(TINT a_iUnk) = 0;
    virtual void Unk7F04C450(TINT a_iUnk) = 0;

    virtual void SetMaterial(ASpriteMaterial *a_pMaterial);
    virtual void Unk7F036648(TINT a_iUnk);
    virtual void Unk7F04C4C4() = 0;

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
    virtual void Unk7F04C4CC() = 0;
    virtual void Unk7F04C4D0() = 0;

    virtual void BeginMeshGeneration();
    virtual void EndMeshGeneration() __asm__("fn_7F036258");

    void Unk7F036010(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ) __asm__("fn_7F036010");

    ASpriteMesh *Unk7F036308();

    TUINT32 m_uiFlags;                                    // 0x10
    TUINT8 m_aUnk14[0x18];                                // 0x14
    ASpriteMaterial *m_pMaterial;                         // 0x2C
    TUINT32 m_uiColour;                                   // 0x30
    TUINT8 m_aUnk34[0x1C];                                // 0x34
    TMatrix44 m_mTransform;                               // 0x50
    TBOOL m_bTransformChanged;                            // 0x90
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

inline TSingleton<ASpriteShader>::TSingleton()
{
    ms_pSingleton = static_cast<ASpriteShader *>(this);
}

inline TSingleton<ASpriteShader>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

class ASpriteMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    ASpriteMaterial();
    virtual ~ASpriteMaterial();
    virtual void SetBlendMode(TINT a_eBlendMode);
    virtual void SetPrimitiveType(TINT a_ePrimitiveType);

    TINT m_ePrimitiveType;    // 0x50
    TINT m_eBlendMode;        // 0x54
};

class ASpriteMesh : public TMesh {
    TDECLARE_CLASS();

public:
    ASpriteMesh();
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

TDEFINE_CLASS_NORUNTIME(ASpriteShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ASpriteMaterial, TMaterial, 0x10000, 1);

ASpriteMaterial::~ASpriteMaterial() {}

TDEFINE_CLASS_NORUNTIME(ASpriteMesh, TMesh, 0x10000, 1);

void ASpriteShader::SetTransformEnabled(TINT a_iEnable)
{
    ((ASpriteShaderFlags *)&m_uiFlags)->m_bTransformEnabled = a_iEnable;
}

void ASpriteShader::SetMaterial(ASpriteMaterial *a_pMaterial)
{
    if (m_pMaterial != a_pMaterial)
        m_pMaterial = a_pMaterial;
}

void ASpriteShader::BeginMeshGeneration()
{
    m_iNumIndices = 0;
    m_itCurrentMesh = m_lMeshes.End();
    m_iNumVertices = 0;
}

ASpriteMesh *ASpriteShader::Unk7F036308()
{
    return m_itCurrentMesh->m_pMesh;
}

void ASpriteShader::Unk7F036648(TINT a_iUnk)
{
    m_uiColour = a_iUnk;
}

extern const TCHAR lbl_80047BFC[] __asm__("lbl_80047BFC");

const TCHAR *ASpriteShader::Unk7F036650()
{
    return lbl_80047BFC;
}

void ASpriteMaterial::SetBlendMode(TINT a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
}

void ASpriteMaterial::SetPrimitiveType(TINT a_ePrimitiveType)
{
    m_ePrimitiveType = a_ePrimitiveType;
}

TBOOL ASpriteMesh::Lock(void *a_pLockBuffer)
{
    return TTRUE;
}

void ASpriteMesh::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
}

void ASpriteShader::OnDestroy()
{
    TShader::OnDestroy();
}

void ASpriteShader::SetTransform(const TMatrix44 &a_rcTransform)
{
    m_bTransformChanged = TTRUE;
    m_mTransform = a_rcTransform;
}

void ASpriteShader::Unk7F0351D8(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                                const TVector2 &a_rUV2, const TVector2 &a_rPos3, const TVector2 &a_rUV3, TFLOAT a_fZ)
{
    Unk7F035254(a_rPos1.x, a_rPos1.y, a_rPos2.x, a_rPos2.y, a_rPos3.x, a_rPos3.y, a_fZ, a_rUV1.x, a_rUV1.y,
                a_rUV2.x, a_rUV2.y, a_rUV3.x, a_rUV3.y);
}

void ASpriteShader::Unk7F03559C(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                                const TVector2 &a_rUV2, TFLOAT a_fZ)
{
    Unk7F0355F8(a_rPos1.x, a_rPos1.y, a_rPos2.x, a_rPos2.y, a_fZ, a_rUV1.x, a_rUV1.y, a_rUV2.x, a_rUV2.y);
}

void ASpriteShader::Unk7F035D00(const TVector2 &a_rFrom, const TVector2 &a_rTo, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    Unk7F036010(a_rFrom.x, a_rFrom.y, a_rTo.x, a_rTo.y, a_fZ);
    SetMaterial(pOldMaterial);
}

ASpriteMaterial::ASpriteMaterial()
    : m_ePrimitiveType(0), m_eBlendMode(0)
{
}

ASpriteMesh::ASpriteMesh()
    : m_iUnk10(0), m_uiNumVertices(0), m_uiNumIndices(0), m_pVertexPool(TNULL), m_pIndexPool(TNULL)
{
}

ASpriteMesh::~ASpriteMesh() {}

TBOOL ASpriteMesh::Validate()
{
    if (m_State & State_Validated)
        return TTRUE;

    if (m_pVertexPool == TNULL || m_pIndexPool == TNULL)
        return TFALSE;

    m_pVertexPool->Validate();
    m_pIndexPool->Validate();
    m_State |= State_Validated;
    return TTRUE;
}

void ASpriteMesh::Invalidate()
{
    if (m_State & State_Validated)
        m_State &= ~State_Validated;
}

ASpriteShader::~ASpriteShader()
{
    ASpriteMaterial *pMaterial = m_pLineMaterial;
    pMaterial->OnDestroy();
    delete pMaterial;
    pMaterial = m_pFillMaterial;
    pMaterial->OnDestroy();
    delete pMaterial;
    TFree(m_pInitialMeshAllocation);
}

TBOOL ASpriteShader::Create()
{
    TBOOL bCreated = TShader::Create();
    if (bCreated) {
        TUINT32 uiStride;
        m_pInitialMeshAllocation = CreateMeshPool(256, &uiStride);
        for (TINT i = 0; i < 256; i++) {
            ASpriteMesh *pMesh = (ASpriteMesh *)((TUINT8 *)m_pInitialMeshAllocation + i * uiStride);
            pMesh->Create(m_uiMeshFlags | 0x4000, m_uiMaxVertices, m_uiMaxIndices);
            m_lMeshes.InsertTail(new ASpriteMeshNode(pMesh));
        }
    }
    return bCreated;
}

void ASpriteShader::Unk7F035254(const TFLOAT a_fX1, const TFLOAT a_fY1, const TFLOAT a_fX2, const TFLOAT a_fY2,
                                const TFLOAT a_fX3, const TFLOAT a_fY3, const TFLOAT a_fZ, const TFLOAT a_fU1,
                                const TFLOAT a_fV1, const TFLOAT a_fU2, const TFLOAT a_fV2, const TFLOAT a_fU3,
                                const TFLOAT a_fV3)
{
    TUnk30 oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    fn_7F1855A4(&oModelView, &oTransform);
    fn_8003EB54(&oModelView, 0);
    fn_8003EBF4(0);
    fn_8003BAF4(0);
    fn_8003E718(0, 3, 0);
    fn_8003A55C();
    fn_80039CD4(9, 1);
    fn_80039CD4(0xB, 1);
    fn_80039CD4(0xD, 1);
    fn_8003A594(0, 9, 1, 4, 0);
    fn_8003A594(0, 0xB, 1, 5, 0);
    fn_8003A594(0, 0xD, 1, 4, 0);
    fn_8003E66C(0, 4, 5, 0xF);
    fn_8003C96C(0, 0, 1, 1, 0, 0, 2);
    fn_8003C96C(2, 0, 1, 1, 0, 0, 2);

    TUnk7F18585C *pTexture = m_pMaterial->m_pTextures[0];
    fn_8003E6C0(1);
    if (pTexture != TNULL) {
        pTexture->Unk7F185DE8(0, 0);
        fn_8003C930(1);
        fn_8003DCDC(0, 0);
        fn_8003B04C(1);
        fn_8003ADCC(0, 1, 4, 0x3C, 0, 0x7D);
        fn_8003E30C(1);
        fn_8003E170(0, 0, 0, 4);
        fn_8003E66C(1, 4, 5, 0xF);
    } else {
        fn_8003C930(1);
        fn_8003B04C(1);
        fn_8003E30C(1);
        fn_8003E170(0, 0xFF, 0xFF, 4);
        fn_8003DCDC(0, 4);
    }

    fn_8003B8D4(0x98, 0, 3);
    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    pFIFO->m_oData.m_fValue = a_fX1;
    pFIFO->m_oData.m_fValue = a_fY1;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = a_fU1;
    pFIFO->m_oData.m_fValue = a_fV1;
    pFIFO->m_oData.m_fValue = a_fX2;
    pFIFO->m_oData.m_fValue = a_fY2;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = a_fU2;
    pFIFO->m_oData.m_fValue = a_fV2;
    pFIFO->m_oData.m_fValue = a_fX3;
    pFIFO->m_oData.m_fValue = a_fY3;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = a_fU3;
    pFIFO->m_oData.m_fValue = a_fV3;
    fn_8003E718(1, 3, 0);
}

void ASpriteShader::Unk7F0355F8(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ,
                                TFLOAT a_fU1, TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2)
{
    TUnk30 oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;
    a_fZ = -10.0f;
    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    GXColor oWhite = { 0xFF, 0xFF, 0xFF, 0xFF };
    fn_8003C760(4, oWhite);
    fn_8003C848(5, oWhite);
    fn_7F1855A4(&oModelView, &oTransform);
    fn_8003EB54(&oModelView, 0);
    fn_8003EBF4(0);
    fn_8003BAF4(0);
    fn_8003A55C();
    fn_80039CD4(9, 1);
    fn_80039CD4(0xB, 1);
    fn_80039CD4(0xD, 1);
    fn_8003A594(0, 9, 1, 4, 0);
    fn_8003A594(0, 0xB, 1, 5, 0);
    fn_8003A594(0, 0xD, 1, 4, 0);
    fn_8003E74C(0);
    fn_8003E0A0(6, 0, 1, 0, 0);
    fn_8003C96C(0, 0, 1, 1, 0, 0, 2);
    fn_8003C96C(2, 0, 1, 1, 0, 0, 2);
    fn_8003E6C0(1);

    switch (m_pMaterial->m_eBlendMode) {
    case 6:
        fn_8003E66C(1, 1, 0, 0xF);
        break;
    case 3:
        fn_8003E66C(1, 4, 1, 0xF);
        break;
    default:
        fn_8003E66C(1, 4, 5, 0xF);
        break;
    }

    TUnk7F18585C *pTexture = m_pMaterial->m_pTextures[0];
    if (pTexture != TNULL) {
        pTexture->Unk7F185DE8(0, 0);
        fn_8003C930(1);
        fn_8003DCDC(0, 0);
        fn_8003B04C(1);
        fn_8003ADCC(0, 1, 4, 0x3C, 0, 0x7D);
        fn_8003E170(0, 0, 0, 4);
    } else {
        fn_8003C930(1);
        fn_8003B04C(0);
        fn_8003E170(0, 0xFF, 0xFF, 4);
        fn_8003DCDC(0, 4);
    }
    fn_8003E718(0, 3, 0);
    fn_8003B8D4(0x98, 0, 4);
    GXPosition3f32(a_fX1, a_fY1, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU1, a_fV1);
    GXPosition3f32(a_fX1, a_fY2, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU1, a_fV2);
    GXPosition3f32(a_fX2, a_fY1, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU2, a_fV1);
    GXPosition3f32(a_fX2, a_fY2, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU2, a_fV2);
    fn_8003E718(1, 3, 0);
    fn_8003E74C(1);
}

void ASpriteShader::Unk7F0359E0(const TVector2 *a_pPositions, const TVector2 *a_pUVs, TINT a_iNumVertices)
{
    TUnk30 oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    fn_7F1855A4(&oModelView, &oTransform);
    fn_8003EB54(&oModelView, 0);
    fn_8003EBF4(0);
    fn_8003BAF4(0);
    fn_8003A55C();
    fn_80039CD4(9, 1);
    fn_80039CD4(0xB, 1);
    fn_80039CD4(0xD, 1);
    fn_8003A594(0, 9, 1, 4, 0);
    fn_8003A594(0, 0xB, 1, 5, 0);
    fn_8003A594(0, 0xD, 1, 4, 0);
    fn_8003E74C(0);
    fn_8003E0A0(6, 0, 1, 0, 0);
    fn_8003C96C(0, 0, 1, 1, 0, 0, 2);
    fn_8003C96C(2, 0, 1, 1, 0, 0, 2);

    switch (m_pMaterial->m_eBlendMode) {
    case 6:
        fn_8003E66C(1, 1, 0, 0xF);
        break;
    case 3:
        fn_8003E66C(1, 4, 1, 0xF);
        break;
    default:
        fn_8003E66C(1, 4, 5, 0xF);
        break;
    }

    TUnk7F18585C *pTexture = m_pMaterial->m_pTextures[0];
    if (pTexture != TNULL) {
        pTexture->Unk7F185DE8(0, 0);
        fn_8003C930(1);
        fn_8003DCDC(0, 0);
        fn_8003B04C(1);
        fn_8003ADCC(0, 1, 4, 0x3C, 0, 0x7D);
        fn_8003E170(0, 0, 0, 4);
    } else {
        fn_8003C930(1);
        fn_8003B04C(0);
        fn_8003E170(0, 0xFF, 0xFF, 4);
        fn_8003DCDC(0, 4);
    }
    fn_8003E718(0, 3, 0);
    fn_8003B8D4(0x98, 0, (TUINT16)a_iNumVertices);

    TFLOAT fZ = -10.0f;
    const TVector2 *pPos = a_pPositions;
    const TVector2 *pUV = a_pUVs;
    for (TINT i = 0; i < a_iNumVertices; i++) {
        GXPosition3f32(pPos->x, pPos->y, fZ);
        GXColor1u32(uiColour);
        GXTexCoord2f32(pUV->x, pUV->y);
        pPos++;
        pUV++;
    }
    fn_8003E718(1, 3, 0);
    fn_8003E74C(1);
}

void ASpriteShader::Unk7F035D94(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    Unk7F036010(a_fX1, a_fY1, a_fX2, a_fY2, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::Unk7F035E50(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    TFLOAT fMinX = a_rMin.x;
    TFLOAT fMinY = a_rMin.y;
    TFLOAT fMaxX = a_rMax.x;
    TFLOAT fMaxY = a_rMax.y;
    Unk7F036010(fMinX, fMinY, fMaxX, fMinY, a_fZ);
    Unk7F036010(fMaxX, fMinY, fMaxX, fMaxY, a_fZ);
    Unk7F036010(fMaxX, fMaxY, fMinX, fMaxY, a_fZ);
    Unk7F036010(fMinX, fMaxY, fMinX, fMinY, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::Unk7F035F68(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pFillMaterial);
    Unk7F03559C(a_rMin, lbl_80136360[0], a_rMax, lbl_80136360[0], a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::Unk7F036010(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ)
{
    TUnk30 oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    fn_7F1855A4(&oModelView, &oTransform);
    fn_8003EB54(&oModelView, 0);
    fn_8003EBF4(0);
    fn_8003BAF4(0);
    fn_8003A55C();
    fn_80039CD4(9, 1);
    fn_80039CD4(0xB, 1);
    fn_8003A594(0, 9, 1, 4, 0);
    fn_8003A594(0, 0xB, 1, 5, 0);
    fn_8003E66C(1, 4, 5, 0xF);
    fn_8003C96C(0, 0, 1, 1, 0, 0, 2);
    fn_8003C96C(2, 0, 1, 1, 0, 0, 2);
    fn_8003C930(1);
    fn_8003B04C(0);
    fn_8003E30C(1);
    fn_8003E170(0, 0xFF, 0xFF, 4);
    fn_8003DCDC(0, 4);
    fn_8003E718(0, 3, 0);
    fn_8003B8D4(0xB0, 0, 2);

    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    pFIFO->m_oData.m_fValue = a_fX1;
    pFIFO->m_oData.m_fValue = a_fY1;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = a_fX2;
    pFIFO->m_oData.m_fValue = a_fY2;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_uiValue = uiColour;
    fn_8003E718(1, 3, 1);
}

void ASpriteShader::EndMeshGeneration()
{
    if (m_itCurrentMesh != m_lMeshes.End()) {
        ASpriteMesh *pMesh = Unk7F036308();
        pMesh->Unlock((TUINT16)m_iNumVertices, (TUINT16)m_iNumIndices);
        if (pMesh->m_uiNumIndices != 0) {
            pMesh->Validate();
            pMesh->Render();
        }
    }
}
