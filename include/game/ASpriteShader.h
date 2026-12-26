#ifndef GAME_ASPRITESHADER_H
#define GAME_ASPRITESHADER_H

#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TMaterial.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMesh.h"
#include "toshi/TNodeList.h"
#include "toshi/TObject.h"
#include "toshi/TShader.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector2.h"
#include "toshi/TVertexPoolResourceInterface.h"

class ASpriteMaterial;
class ASpriteMesh;
class ASpriteShader;

template <> class TSingleton<ASpriteShader> {
public:
    TSingleton();
    ~TSingleton();

    static ASpriteShader *ms_pSingleton;
};

class ASpriteMeshNode : public TNodeList<ASpriteMeshNode>::TNode {
public:
    ASpriteMeshNode(ASpriteMesh *a_pMesh) : m_pMesh(a_pMesh) {}

    ASpriteMesh *m_pMesh; // 0xC
};

struct ASpriteShaderFlags {
    TUINT32 m_uiLowBits : 5;
    TUINT32 m_bTransformEnabled : 1;
    TUINT32 m_uiHighBits : 26;
};

// Both pools' lock buffers in one.
struct ASpriteMeshLockBuffer {
    TVertexPoolResourceInterface::LockBuffer m_oVertices; // 0x0
    TIndexPoolResourceInterface::LockBuffer m_oIndices;   // 0x28
};

// OpenToshi's sprite shader (code in game/ASpriteShader.cpp).
class ASpriteShader : public TShader, public TSingleton<ASpriteShader> {
    TDECLARE_CLASS();

public:
    ASpriteShader();
    virtual ~ASpriteShader();

    virtual void OnDestroy();
    virtual TBOOL Create();

    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASpriteMesh *CreateMesh(TINT a_iUnused) = 0;
    virtual ASpriteMesh *CreateMeshPool(TINT a_iNumMeshes, TUINT32 *a_puiStride) = 0;
    virtual void Unk7F036B5C(TINT a_iUnused) = 0;
    virtual void Unk7F036B60(TINT a_iUnused) = 0;
    virtual void Unk7F036B64(TINT a_iUnused) = 0;
    virtual void Unk7F036B68(TINT a_iUnused) = 0;
    virtual void Unk7F036B6C(TINT a_iUnused) = 0;

    virtual void SetTransformEnabled(TINT a_iEnable);

    virtual void Unk7F036B70(TINT a_iUnused1, TINT a_iUnused2) = 0;
    virtual void Unk7F036B74(TINT a_iUnused1, TINT a_iUnused2) = 0;
    virtual void Unk7F036B78(TINT a_iUnused) = 0;
    virtual void Unk7F036BA4(TINT a_iUnused) = 0;
    virtual void Unk7F036B7C(TINT a_iUnused) = 0;

    virtual void SetMaterial(ASpriteMaterial *a_pMaterial);
    virtual void SetColour(TINT a_uiColour) { m_uiColour = a_uiColour; }
    virtual void Unk7F036BA0() = 0;

    virtual void SetTransform(const TMatrix44 &a_rcTransform);
    virtual void RenderTriangle(const TFLOAT a_fX1, const TFLOAT a_fY1, const TFLOAT a_fX2, const TFLOAT a_fY2,
                             const TFLOAT a_fX3, const TFLOAT a_fY3, const TFLOAT a_fZ, const TFLOAT a_fU1,
                             const TFLOAT a_fV1, const TFLOAT a_fU2, const TFLOAT a_fV2, const TFLOAT a_fU3,
                             const TFLOAT a_fV3);
    virtual void RenderTriangle(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                             const TVector2 &a_rUV2, const TVector2 &a_rPos3, const TVector2 &a_rUV3, TFLOAT a_fZ);
    virtual void RenderRectangle(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ, TFLOAT a_fU1,
                             TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2);
    virtual void RenderRectangle(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                             const TVector2 &a_rUV2, TFLOAT a_fZ);
    virtual void RenderTriStrip(const TVector2 *a_pPositions, const TVector2 *a_pUVs, TINT a_iNumVertices);
    virtual void RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ);
    virtual void RenderLine(const TVector2 &a_rFrom, const TVector2 &a_rTo, TFLOAT a_fZ);
    virtual void RenderOutlineRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ);
    virtual void RenderFilledRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ);
    virtual void Unk7F036BA8() = 0;
    virtual void Unk7F036BAC() = 0;

    virtual void BeginMeshGeneration();
    virtual void EndMeshGeneration();
    virtual const TCHAR *GetShaderPrefix() { return ""; }

    void RenderLineImpl(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ);

    ASpriteMesh *GetCurrentMesh();

    TUINT32 m_uiFlags;                                    // 0x10
    TUINT32 m_uiUnused14;                                    // 0x14
    TFLOAT m_fUnused18;                                      // 0x18
    TUINT32 m_uiUnused1C;                                    // 0x1C
    TUINT32 m_uiUnused20;                                    // 0x20
    TUINT32 m_uiUnused24;                                    // 0x24
    TUINT32 m_uiUnused28;                                    // 0x28
    ASpriteMaterial *m_pMaterial;                         // 0x2C
    TUINT32 m_uiColour;                                   // 0x30
    TVector2 m_vUnused34;                                    // 0x34
    TVector2 m_vUnused3C;                                    // 0x3C
    TMatrix44 m_mTransform;                               // 0x50
    TBOOL m_bTransformChanged;                            // 0x90
    TNodeList<ASpriteMeshNode> m_lMeshes;                 // 0x94
    TNodeList<ASpriteMeshNode>::Iterator m_itCurrentMesh; // 0xA4
    ASpriteMeshLockBuffer m_oLockBuffer;                  // 0xA8
    TINT m_iNumIndices;                                   // 0xD8
    TINT m_iNumVertices;                                  // 0xDC
    ASpriteMaterial *m_pLineMaterial;                     // 0xE0
    ASpriteMaterial *m_pFillMaterial;                     // 0xE4
    TUINT32 m_uiMeshFlags;                                // 0xE8
    TUINT16 m_uiMaxVertices;                              // 0xEC
    TUINT16 m_uiMaxIndices;                               // 0xEE
    ASpriteMesh *m_pInitialMeshAllocation;                // 0xF0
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
    // m_eBlendMode
    enum {
        BLENDMODE_DEFAULT = 0,
        BLENDMODE_TRANSLUCENT,
        BLENDMODE_ADDITIVE = 3,
        BLENDMODE_OPAQUE = 6
    };

    ASpriteMaterial();
    virtual ~ASpriteMaterial();
    virtual void SetBlendMode(TINT a_eBlendMode);
    virtual void SetPrimitiveType(TINT a_ePrimitiveType);

    TUINT32 m_auiUnused48[1];    // 0x4C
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

    TUINT32 m_uiFlags;                            // 0x10
    TUINT16 m_uiNumVertices;                     // 0x14
    TUINT16 m_uiNumIndices;                      // 0x16
    TVertexPoolResourceInterface *m_pVertexPool; // 0x18
    TIndexPoolResourceInterface *m_pIndexPool;   // 0x1C
};

#endif
