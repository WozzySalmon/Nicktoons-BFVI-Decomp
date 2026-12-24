// Unit game/ASpriteShader: ASpriteShader, ASpriteMaterial and ASpriteMesh.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ASpriteShader.h"
#include "toshi/TRenderInterface.h"
#include "game/GXColor.h"
#include "game/TTextureResourceHAL.h"
#include "game/GXDraw.h"

extern const TVector2 lbl_80136360[] __asm__("_8TVector2.VEC_ZERO");

// The transform-enabled flag is bit 26 of m_uiFlags.
TDEFINE_CLASS_NORUNTIME(ASpriteShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ASpriteMaterial, TMaterial, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ASpriteMesh, TMesh, 0x10000, 1);

ASpriteShader::ASpriteShader()
    : m_bTransformChanged(TFALSE), m_itCurrentMesh(TNULL)
{
    TVector2 vUnk;
    m_iNumIndices = 0;
    m_iNumVertices = 0;
    m_pLineMaterial = TNULL;
    m_pFillMaterial = TNULL;
    m_uiMaxVertices = 0x28;
    m_uiMeshFlags = 100;
    m_uiMaxIndices = 0x28;
    m_fUnk18 = 1.0f;
    m_uiFlags = ((m_uiFlags & 0x7FFFFFFF) | 0x70000000) & 0xF3FFFFFF | 0x02000000;
    m_pInitialMeshAllocation = TNULL;
    m_uiUnk14 = 4;
    m_uiUnk1C = 4;
    m_uiUnk28 = 4;
    m_uiUnk20 = 5;
    m_uiUnk24 = 0;
    m_pMaterial = TNULL;
    m_uiColour = 0xFFFFFFFF;
    m_vUnk34 = vUnk;
    m_vUnk3C = vUnk;
    m_mTransform = TMatrix44::IDENTITY;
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

void ASpriteShader::OnDestroy()
{
    TShader::OnDestroy();
}

void ASpriteShader::SetTransformEnabled(TINT a_iEnable)
{
    ((ASpriteShaderFlags *)&m_uiFlags)->m_bTransformEnabled = a_iEnable;
}

void ASpriteShader::SetMaterial(ASpriteMaterial *a_pMaterial)
{
    if (m_pMaterial != a_pMaterial)
        m_pMaterial = a_pMaterial;
}

void ASpriteShader::SetTransform(const TMatrix44 &a_rcTransform)
{
    m_bTransformChanged = TTRUE;
    m_mTransform = a_rcTransform;
}

void ASpriteShader::RenderTriangle(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                                const TVector2 &a_rUV2, const TVector2 &a_rPos3, const TVector2 &a_rUV3, TFLOAT a_fZ)
{
    RenderTriangle(a_rPos1.x, a_rPos1.y, a_rPos2.x, a_rPos2.y, a_rPos3.x, a_rPos3.y, a_fZ, a_rUV1.x, a_rUV1.y,
                a_rUV2.x, a_rUV2.y, a_rUV3.x, a_rUV3.y);
}

void ASpriteShader::RenderTriangle(const TFLOAT a_fX1, const TFLOAT a_fY1, const TFLOAT a_fX2, const TFLOAT a_fY2,
                                const TFLOAT a_fX3, const TFLOAT a_fY3, const TFLOAT a_fZ, const TFLOAT a_fU1,
                                const TFLOAT a_fV1, const TFLOAT a_fU2, const TFLOAT a_fV2, const TFLOAT a_fU3,
                                const TFLOAT a_fV3)
{
    GXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    ConvertMatrixToGX(&oModelView, &oTransform);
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

    TTextureResourceHAL *pTexture = (TTextureResourceHAL *)m_pMaterial->m_pTextures[0];
    fn_8003E6C0(1);
    if (pTexture != TNULL) {
        pTexture->Bind(0, 0);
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
    GXRegisters *pRegisters = (GXRegisters *)0xCC000000;
    pRegisters->m_oFIFO.m_fValue = a_fX1;
    pRegisters->m_oFIFO.m_fValue = a_fY1;
    pRegisters->m_oFIFO.m_fValue = a_fZ;
    pRegisters->m_oFIFO.m_uiValue = uiColour;
    pRegisters->m_oFIFO.m_fValue = a_fU1;
    pRegisters->m_oFIFO.m_fValue = a_fV1;
    pRegisters->m_oFIFO.m_fValue = a_fX2;
    pRegisters->m_oFIFO.m_fValue = a_fY2;
    pRegisters->m_oFIFO.m_fValue = a_fZ;
    pRegisters->m_oFIFO.m_uiValue = uiColour;
    pRegisters->m_oFIFO.m_fValue = a_fU2;
    pRegisters->m_oFIFO.m_fValue = a_fV2;
    pRegisters->m_oFIFO.m_fValue = a_fX3;
    pRegisters->m_oFIFO.m_fValue = a_fY3;
    pRegisters->m_oFIFO.m_fValue = a_fZ;
    pRegisters->m_oFIFO.m_uiValue = uiColour;
    pRegisters->m_oFIFO.m_fValue = a_fU3;
    pRegisters->m_oFIFO.m_fValue = a_fV3;
    fn_8003E718(1, 3, 0);
}

void ASpriteShader::RenderRectangle(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                                const TVector2 &a_rUV2, TFLOAT a_fZ)
{
    RenderRectangle(a_rPos1.x, a_rPos1.y, a_rPos2.x, a_rPos2.y, a_fZ, a_rUV1.x, a_rUV1.y, a_rUV2.x, a_rUV2.y);
}

void ASpriteShader::RenderRectangle(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ,
                                TFLOAT a_fU1, TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2)
{
    GXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;
    a_fZ = -10.0f;
    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    GXColor oWhite = { 0xFF, 0xFF, 0xFF, 0xFF };
    fn_8003C760(4, oWhite);
    fn_8003C848(5, oWhite);
    ConvertMatrixToGX(&oModelView, &oTransform);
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

    TTextureResourceHAL *pTexture = (TTextureResourceHAL *)m_pMaterial->m_pTextures[0];
    if (pTexture != TNULL) {
        pTexture->Bind(0, 0);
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

void ASpriteShader::RenderTriStrip(const TVector2 *a_pPositions, const TVector2 *a_pUVs, TINT a_iNumVertices)
{
    GXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    ConvertMatrixToGX(&oModelView, &oTransform);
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

    TTextureResourceHAL *pTexture = (TTextureResourceHAL *)m_pMaterial->m_pTextures[0];
    if (pTexture != TNULL) {
        pTexture->Bind(0, 0);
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

void ASpriteShader::RenderLine(const TVector2 &a_rFrom, const TVector2 &a_rTo, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    RenderLineImpl(a_rFrom.x, a_rFrom.y, a_rTo.x, a_rTo.y, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    RenderLineImpl(a_fX1, a_fY1, a_fX2, a_fY2, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderOutlineRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    TFLOAT fMinX = a_rMin.x;
    TFLOAT fMinY = a_rMin.y;
    TFLOAT fMaxX = a_rMax.x;
    TFLOAT fMaxY = a_rMax.y;
    RenderLineImpl(fMinX, fMinY, fMaxX, fMinY, a_fZ);
    RenderLineImpl(fMaxX, fMinY, fMaxX, fMaxY, a_fZ);
    RenderLineImpl(fMaxX, fMaxY, fMinX, fMaxY, a_fZ);
    RenderLineImpl(fMinX, fMaxY, fMinX, fMinY, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderFilledRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pFillMaterial);
    RenderRectangle(a_rMin, lbl_80136360[0], a_rMax, lbl_80136360[0], a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderLineImpl(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ)
{
    GXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    ConvertMatrixToGX(&oModelView, &oTransform);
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

    GXRegisters *pRegisters = (GXRegisters *)0xCC000000;
    pRegisters->m_oFIFO.m_fValue = a_fX1;
    pRegisters->m_oFIFO.m_fValue = a_fY1;
    pRegisters->m_oFIFO.m_fValue = a_fZ;
    pRegisters->m_oFIFO.m_uiValue = uiColour;
    pRegisters->m_oFIFO.m_fValue = a_fX2;
    pRegisters->m_oFIFO.m_fValue = a_fY2;
    pRegisters->m_oFIFO.m_fValue = a_fZ;
    pRegisters->m_oFIFO.m_uiValue = uiColour;
    fn_8003E718(1, 3, 1);
}

void ASpriteShader::BeginMeshGeneration()
{
    m_iNumIndices = 0;
    m_itCurrentMesh = m_lMeshes.End();
    m_iNumVertices = 0;
}

void ASpriteShader::EndMeshGeneration()
{
    if (m_itCurrentMesh != m_lMeshes.End()) {
        ASpriteMesh *pMesh = GetCurrentMesh();
        pMesh->Unlock((TUINT16)m_iNumVertices, (TUINT16)m_iNumIndices);
        if (pMesh->m_uiNumIndices != 0) {
            pMesh->Validate();
            pMesh->Render();
        }
    }
}

ASpriteMesh *ASpriteShader::GetCurrentMesh()
{
    return m_itCurrentMesh->m_pMesh;
}

ASpriteMaterial::ASpriteMaterial()
    : m_ePrimitiveType(0), m_eBlendMode(0)
{
}

ASpriteMaterial::~ASpriteMaterial() {}

void ASpriteMaterial::SetBlendMode(TINT a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
}

void ASpriteMaterial::SetPrimitiveType(TINT a_ePrimitiveType)
{
    m_ePrimitiveType = a_ePrimitiveType;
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

TBOOL ASpriteMesh::Lock(void *a_pLockBuffer)
{
    return TTRUE;
}

void ASpriteMesh::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
}
