// Registers classes ASpriteShaderHAL, ASpriteMaterialHAL and ASpriteMeshHAL.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ASpriteShader.h"

class ASpriteShaderHAL : public ASpriteShader {
    TDECLARE_CLASS();

public:
    ASpriteShaderHAL();
    virtual ~ASpriteShaderHAL();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush() {}
    virtual void EndFlush() {}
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

TClass *ASpriteMaterialHAL::GetClass() const { return &ms_oClass; }
TObject *ASpriteMaterialHAL::CreateTObject() { return (TObject *)new ASpriteMaterialHAL(); }
TObject *ASpriteMaterialHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASpriteMaterialHAL(); }
void ASpriteMaterialHAL::InitialiseClass() {}
void ASpriteMaterialHAL::DeinitialiseClass() {}
TClass ASpriteMaterialHAL::ms_oClass("ASpriteMaterialHAL", &ASpriteMaterial::ms_oClass, ASpriteMaterialHAL::CreateTObject, ASpriteMaterialHAL::CreateTObjectInPlace,
                       ASpriteMaterialHAL::InitialiseClass, ASpriteMaterialHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASpriteMaterialHAL), 4);

TClass *ASpriteMeshHAL::GetClass() const { return &ms_oClass; }
TObject *ASpriteMeshHAL::CreateTObject() { return (TObject *)new ASpriteMeshHAL(); }
TObject *ASpriteMeshHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASpriteMeshHAL(); }
void ASpriteMeshHAL::InitialiseClass() {}
void ASpriteMeshHAL::DeinitialiseClass() {}
TClass ASpriteMeshHAL::ms_oClass("ASpriteMeshHAL", &ASpriteMesh::ms_oClass, ASpriteMeshHAL::CreateTObject, ASpriteMeshHAL::CreateTObjectInPlace,
                       ASpriteMeshHAL::InitialiseClass, ASpriteMeshHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASpriteMeshHAL), 4);

ASpriteShaderHAL::ASpriteShaderHAL() {}
ASpriteShaderHAL::~ASpriteShaderHAL() {}

TBOOL ASpriteShaderHAL::Create()
{
    TBOOL bCreated = ASpriteShader::Create();
    if (bCreated) {
        m_pLineMaterial = (ASpriteMaterial *)CreateMaterial("LineMat");
        m_pFillMaterial = (ASpriteMaterial *)CreateMaterial("FillMat");
        m_pLineMaterial->Create();
        m_pFillMaterial->Create();
        m_pLineMaterial->SetPrimitiveType(1);
        m_pLineMaterial->SetBlendMode(1);
        m_pFillMaterial->SetBlendMode(1);
    }
    return bCreated;
}

void ASpriteShaderHAL::OnDestroy()
{
    ASpriteShader::OnDestroy();
}

TBOOL ASpriteShaderHAL::Validate()
{
    if ((m_State & State_Validated))
        return TTRUE;
    return TShader::Validate();
}

void ASpriteShaderHAL::Invalidate()
{
    if ((m_State & State_Validated))
        TShader::Invalidate();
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

void ASpriteShaderHAL::Unk7F036B5C(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B60(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B64(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B68(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B6C(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B70(TINT a_iUnk, TINT a_iUnk2) {}
void ASpriteShaderHAL::Unk7F036B74(TINT a_iUnk, TINT a_iUnk2) {}
void ASpriteShaderHAL::Unk7F036B78(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B7C(TINT a_iUnk) {}

void ASpriteShaderHAL::SetMaterial(ASpriteMaterial *a_pMaterial)
{
    ASpriteShader::SetMaterial(a_pMaterial);
}

void ASpriteShaderHAL::Unk7F036BA0() {}
void ASpriteShaderHAL::Unk7F036BA4(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036BA8() {}
void ASpriteShaderHAL::Unk7F036BAC() {}

void ASpriteShaderHAL::BeginMeshGeneration()
{
    ASpriteShader::BeginMeshGeneration();
}

void ASpriteShaderHAL::EndMeshGeneration()
{
    ASpriteShader::EndMeshGeneration();
}

void ASpriteShaderHAL::Render(void *a_pRenderPacket) {}
void ASpriteShaderHAL::Flush() {}

ASpriteMaterialHAL::ASpriteMaterialHAL()
{
    for (TUINT32 i = 0; i < 1; i++)
        m_auiUnk48[i] = 0;
}

ASpriteMaterialHAL::~ASpriteMaterialHAL() {}
void ASpriteMaterialHAL::PreRender() {}
void ASpriteMaterialHAL::PostRender() {}
ASpriteMeshHAL::ASpriteMeshHAL() {}
ASpriteMeshHAL::~ASpriteMeshHAL() {}

TBOOL ASpriteMeshHAL::Create(TUINT32 a_uiFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices)
{
    m_iUnk10 = a_uiFlags;
    m_State |= State_Created;
    return TTRUE;
}

TBOOL ASpriteMeshHAL::Render() { return TTRUE; }
