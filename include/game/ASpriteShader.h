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

    static ASpriteShader *ms_pSingleton __asm__("lbl_80135160");
};

class ASpriteMeshNode : public TNodeList<ASpriteMeshNode>::TNode {
public:
    ASpriteMeshNode(ASpriteMesh *a_pMesh) : m_pMesh(a_pMesh) {}

    ASpriteMesh *m_pMesh; // 0xC
};

struct ASpriteShaderFlags {
    TUINT32 m_uiUnk0 : 5;
    TUINT32 m_bTransformEnabled : 1;
    TUINT32 m_uiUnk6 : 26;
};

// Both pools' lock buffers in one.
struct ASpriteMeshLockBuffer {
    TVertexPoolResourceInterface::LockBuffer m_oVertices; // 0x0
    TIndexPoolResourceInterface::LockBuffer m_oIndices;   // 0x28
};

// OpenToshi's sprite shader (code in game/Unk7F034D04.cpp).
class ASpriteShader : public TShader, public TSingleton<ASpriteShader> {
    TDECLARE_CLASS();

public:
    ASpriteShader();
    virtual ~ASpriteShader();

    virtual void OnDestroy();
    virtual TBOOL Create() __asm__("fn_7F035038");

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
    virtual void Unk7F036648(TINT a_iUnk) { m_uiColour = a_iUnk; }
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
    virtual const TCHAR *GetShaderPrefix() { return ""; }

    void Unk7F036010(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ) __asm__("fn_7F036010");

    ASpriteMesh *Unk7F036308();

    TUINT32 m_uiFlags;                                    // 0x10
    TUINT32 m_uiUnk14;                                    // 0x14
    TFLOAT m_fUnk18;                                      // 0x18
    TUINT32 m_uiUnk1C;                                    // 0x1C
    TUINT32 m_uiUnk20;                                    // 0x20
    TUINT32 m_uiUnk24;                                    // 0x24
    TUINT32 m_uiUnk28;                                    // 0x28
    ASpriteMaterial *m_pMaterial;                         // 0x2C
    TUINT32 m_uiColour;                                   // 0x30
    TVector2 m_vUnk34;                                    // 0x34
    TVector2 m_vUnk3C;                                    // 0x3C
    TUINT8 m_aUnk44[0xC];                                 // 0x44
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

    TUINT32 m_auiUnk48[1];    // 0x4C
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

#endif
