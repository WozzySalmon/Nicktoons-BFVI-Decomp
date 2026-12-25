#ifndef GAME_ASTATICINSTANCESHADER_H
#define GAME_ASTATICINSTANCESHADER_H

#include "toshi/TMaterial.h"
#include "toshi/TMesh.h"
#include "toshi/TShader.h"
#include "toshi/TSingleton.h"

class TTexture;
class AStaticInstanceMesh;

// The shader of models that are drawn many times, its material and its mesh.
// Code in game/AStaticInstanceShader.cpp.
class AStaticInstanceShader : public TShader, public TSingleton<AStaticInstanceShader> {
    TDECLARE_CLASS();

public:
    virtual ~AStaticInstanceShader();
    virtual const TCHAR *GetShaderPrefix() { return "si_"; }
    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual AStaticInstanceMesh *CreateMesh(const TCHAR *a_szName) = 0;
};

class AStaticInstanceMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    virtual ~AStaticInstanceMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    TTexture *m_aTextures[4];
    BLENDMODE m_eBlendMode;
};

inline TBOOL AStaticInstanceMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

inline TBOOL AStaticInstanceMaterial::Create()
{
    return TMaterial::Create();
}

class AStaticInstanceMesh : public TMesh {
    TDECLARE_CLASS();

public:
    virtual ~AStaticInstanceMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnused10;
};

#endif
