#ifndef GAME_ASPRITESHADERHAL_H
#define GAME_ASPRITESHADERHAL_H

#include "game/ASpriteShader.h"

// The GameCube version of the sprite shader (0x100 bytes). Code in
// game/ASpriteShaderHAL.cpp.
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
    virtual ASpriteMesh *CreateMesh(TINT a_iUnused);
    virtual ASpriteMesh *CreateMeshPool(TINT a_iNumMeshes, TUINT32 *a_puiStride);
    virtual void Unk7F036B5C(TINT a_iUnused);
    virtual void Unk7F036B60(TINT a_iUnused);
    virtual void Unk7F036B64(TINT a_iUnused);
    virtual void Unk7F036B68(TINT a_iUnused);
    virtual void Unk7F036B6C(TINT a_iUnused);
    virtual void Unk7F036B70(TINT a_iUnused1, TINT a_iUnused2);
    virtual void Unk7F036B74(TINT a_iUnused1, TINT a_iUnused2);
    virtual void Unk7F036B78(TINT a_iUnused);
    virtual void Unk7F036BA4(TINT a_iUnused);
    virtual void Unk7F036B7C(TINT a_iUnused);
    virtual void SetMaterial(ASpriteMaterial *a_pMaterial);
    virtual void Unk7F036BA0();
    virtual void Unk7F036BA8();
    virtual void Unk7F036BAC();
    virtual void BeginMeshGeneration();
    virtual void EndMeshGeneration();
};

#endif
