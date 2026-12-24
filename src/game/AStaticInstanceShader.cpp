// AStaticInstanceShader, AStaticInstanceMaterial and AStaticInstanceMesh
// (the static instance shader, its material and its mesh), in one file.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TMaterial.h"
#include "toshi/TMesh.h"
#include "toshi/TShader.h"
#include "game/AModelLoader.h"
#include "game/AStaticInstanceShader.h"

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
    m_eFlags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_eFlags |= FLAGS_BLENDING;
}

AStaticInstanceMesh::~AStaticInstanceMesh()
{
}

void AStaticInstanceMesh::OnDestroy()
{
    AModelLoader::DestroyMaterial(m_pMaterial);
    TMesh::OnDestroy();
}
