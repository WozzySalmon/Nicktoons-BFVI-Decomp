// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASpriteShader, ASpriteMaterial and ASpriteMesh: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TNodeList.h"

class ASpriteMaterial;
class ASpriteMesh;

class TShader {
public:
    static TClass ms_oClass;
};

class TMaterial : public TObject {
public:
    virtual ~TMaterial();
    static TClass ms_oClass;
};

class TMesh {
public:
    static TClass ms_oClass;
};

class ASpriteMeshNode : public TNodeList<ASpriteMeshNode>::TNode {
public:
    ASpriteMesh *m_pMesh; // 0xC
};

// The transform-enabled flag is bit 26 of m_uiFlags.
struct ASpriteShaderFlags {
    TUINT32 m_uiUnk0 : 5;
    TUINT32 m_bTransformEnabled : 1;
    TUINT32 m_uiUnk6 : 26;
};

class ASpriteShader {
    TDECLARE_CLASS();

public:
    void SetTransformEnabled(TINT a_iEnable);
    void SetMaterial(ASpriteMaterial *a_pMaterial);
    void BeginMeshGeneration();
    ASpriteMesh *Unk7F036308();
    void Unk7F036648(TINT a_iUnk);
    const TCHAR *Unk7F036650();

    TUINT8 m_aUnk4[0x10];                                 // 0x04
    TUINT32 m_uiFlags;                                    // 0x10
    TUINT8 m_aUnk14[0x18];                                // 0x14
    ASpriteMaterial *m_pMaterial;                         // 0x2C
    TUINT32 m_uiColour;                                   // 0x30
    TUINT8 m_aUnk34[0x60];                                // 0x34
    TNodeList<ASpriteMeshNode> m_lMeshes;                 // 0x94
    TNodeList<ASpriteMeshNode>::Iterator m_itCurrentMesh; // 0xA4
    TUINT8 m_aUnkA8[0x30];                                // 0xA8
    TINT m_iNumIndices;                                   // 0xD8
    TINT m_iNumVertices;                                  // 0xDC
    TUINT8 m_aUnkE0[0x1C];                                // 0xE0
};

class ASpriteMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~ASpriteMaterial();
    virtual void SetBlendMode(TINT a_eBlendMode);
    virtual void SetPrimitiveType(TINT a_ePrimitiveType);

    TUINT8 m_aUnk4[0x4C];       // 0x04
    TINT m_ePrimitiveType;      // 0x50
    TINT m_eBlendMode;          // 0x54
};

class ASpriteMesh {
    TDECLARE_CLASS();

public:
    virtual TBOOL Lock(void *a_pLockBuffer);
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices);

    TUINT8 m_aUnk4[0x1C]; // 0x04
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
