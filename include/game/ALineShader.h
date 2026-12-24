#ifndef GAME_ALINESHADER_H
#define GAME_ALINESHADER_H

#include "toshi/TMaterial.h"
#include "toshi/TMesh.h"
#include "toshi/TObject.h"
#include "toshi/TShader.h"
#include "toshi/TSingleton.h"

class ALineShader;
class TVector3;

template <> class TSingleton<ALineShader> {
public:
    TSingleton();
    ~TSingleton();

    static ALineShader *ms_pSingleton __asm__("lbl_80135168");
};

// Draws coloured lines (code in game/ALineShader.cpp).
class ALineShader : public TShader, public TSingleton<ALineShader> {
    TDECLARE_CLASS();

public:
    ALineShader();
    virtual ~ALineShader();
    virtual TBOOL Create();

    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual TMesh *CreateMesh(const TCHAR *a_szName) = 0;
    virtual void FlushLines() {}
    virtual void AddLines(const TVector3 *a_pStarts, const TVector3 *a_pEnds, const TUINT32 *a_pStartColours,
                          const TUINT32 *a_pEndColours, TINT a_iNumLines) = 0;
    virtual void AddLineDirect(const TVector3 &a_rcStart, const TVector3 &a_rcEnd, TUINT32 a_uiStartColour,
                               TUINT32 a_uiEndColour) = 0;
    virtual void AddTriangle(const TVector3 *a_pVertices, TUINT32 a_uiColour) = 0;
    virtual void Unk18() {}
    virtual const TCHAR *GetShaderPrefix() { return ""; }
};

inline TSingleton<ALineShader>::TSingleton() { ms_pSingleton = static_cast<ALineShader *>(this); }
inline TSingleton<ALineShader>::~TSingleton() { ms_pSingleton = TNULL; }

class ALineMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    ALineMaterial();
    virtual ~ALineMaterial();
};

class ALineMesh : public TMesh {
    TDECLARE_CLASS();

public:
    ALineMesh();
    virtual ~ALineMesh();
    virtual TBOOL Render() { return TTRUE; }
};

#endif
