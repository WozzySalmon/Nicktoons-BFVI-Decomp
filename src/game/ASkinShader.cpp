// ASkinShader, ASkinMaterial and ASkinMesh (the skin shader, its material and
// its mesh), in one file.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AModelLoader.h"
#include "game/ASkinShader.h"

TDEFINE_CLASS_NORUNTIME(ASkinShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASkinMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASkinMesh, TMesh, 0x10000, 1);

ASkinShader::ASkinShader()
    : m_iUnused10(0), m_iUnused14(128), m_fUnused18(1.0f), m_iUnused1C(0)
{
}

ASkinShader::~ASkinShader()
{
}

ASkinMaterial::ASkinMaterial()
    : m_eBlendMode(BLENDMODE_DEFAULT), m_iUnused50(1)
{
}

ASkinMaterial::~ASkinMaterial()
{
}

void ASkinMaterial::SetBlendMode(BLENDMODE a_eBlendMode, TBOOL a_bStage)
{
    if (a_bStage != TFALSE)
        return;

    m_eBlendMode = a_eBlendMode;
    m_eFlags &= ~FLAGS_BLENDING;
    if (a_eBlendMode != BLENDMODE_DEFAULT)
        m_eFlags |= FLAGS_BLENDING;
}

ASkinMesh::ASkinMesh()
    : m_uiUnused10(0), m_pOwnMaterial(TNULL)
{
}

ASkinMesh::~ASkinMesh()
{
}

void ASkinMesh::OnDestroy()
{
    AModelLoader::DestroyMaterial(m_pMaterial);
    if (m_pOwnMaterial != TNULL)
        AModelLoader::DestroyMaterial(m_pOwnMaterial);
    TMesh::OnDestroy();
}
