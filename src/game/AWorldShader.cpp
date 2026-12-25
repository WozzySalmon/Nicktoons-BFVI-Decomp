// Registers classes AWorldShader, AWorldMaterial and AWorldMesh.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AModelLoader.h"
#include "game/AWorldShader.h"

TDEFINE_CLASS_NORUNTIME(AWorldShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(AWorldMaterial, TMaterial, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(AWorldMesh, AMesh, 0x10000, 1);

AWorldShader::AWorldShader()
    : m_fUnused14(0.5f), m_uiUnused18(0)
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
        m_afOffsetV[i] = 0.0f;
        m_afOffsetU[i] = 0.0f;
    }

    for (TINT i = 3; i >= 0; i--)
        m_aTextures[i] = TNULL;
}

AWorldMaterial::~AWorldMaterial()
{
}

void AWorldMaterial::SetTextureOffset(TINT a_iIndex, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_afOffsetU[a_iIndex] = a_fUnk1;
    m_afOffsetV[a_iIndex] = a_fUnk2;
}

void AWorldMaterial::GetTextureOffset(TFLOAT *a_pfUnk1, TFLOAT *a_pfUnk2, TINT a_iIndex)
{
    *a_pfUnk1 = m_afOffsetU[a_iIndex];
    *a_pfUnk2 = m_afOffsetV[a_iIndex];
}

void AWorldMaterial::SetBlendMode(BLENDMODE a_eBlendMode, TINT a_iStage)
{
    if (a_iStage != 0)
        return;

    m_eBlendMode = a_eBlendMode;
    m_eFlags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_eFlags |= FLAGS_BLENDING;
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
