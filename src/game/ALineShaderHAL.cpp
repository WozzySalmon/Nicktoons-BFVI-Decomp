// Unit 0x7F037284-0x7F037874: ALineShaderHAL, ALineMaterialHAL and ALineMeshHAL.
#include <new>
#include "dolphin/gxenum.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector3.h"
#include "toshi/TViewport.h"
#include "game/ALineShader.h"
#include "game/GXDraw.h"

class ALineShaderHAL : public ALineShader {
    TDECLARE_CLASS();

public:
    virtual ~ALineShaderHAL() {};

    ALineShaderHAL();

    virtual void StartFlush();
    virtual void EndFlush();
    virtual void AddTriangle(const TVector3 *a_pVertices, TUINT32 a_uiColour);
    virtual void AddLines(const TVector3 *a_pStarts, const TVector3 *a_pEnds, const TUINT32 *a_pStartColours,
                          const TUINT32 *a_pEndColours, TINT a_iNumLines);

    virtual void OnDestroy();
    virtual TBOOL Create();
    virtual void Render(void *a_pRenderPacket);
    virtual TMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual TMesh *CreateMesh(const TCHAR *a_szName);
    virtual void AddLineDirect(const TVector3 &a_rcStart, const TVector3 &a_rcEnd, TUINT32 a_uiStartColour,
                               TUINT32 a_uiEndColour);
};

inline void ALineShaderHAL::StartFlush() {}
inline void ALineShaderHAL::EndFlush() {}
inline void ALineShaderHAL::AddTriangle(const TVector3 *a_pVertices, TUINT32 a_uiColour) {}
inline void ALineShaderHAL::AddLines(const TVector3 *a_pStarts, const TVector3 *a_pEnds, const TUINT32 *a_pStartColours,
                                     const TUINT32 *a_pEndColours, TINT a_iNumLines) {}

class ALineMaterialHAL : public ALineMaterial {
    TDECLARE_CLASS();

public:
    ALineMaterialHAL() TSTRIPPED; // only used inline
};

class ALineMeshHAL : public ALineMesh {
    TDECLARE_CLASS();

public:
    ALineMeshHAL() TSTRIPPED; // only used inline
};

inline ALineMaterialHAL::ALineMaterialHAL() {}
inline ALineMeshHAL::ALineMeshHAL() {}

TClass *ALineShaderHAL::GetClass() const { return &ms_oClass; }
TObject *ALineShaderHAL::CreateTObject() { return (TObject *)new ALineShaderHAL(); }
TObject *ALineShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ALineShaderHAL(); }
void ALineShaderHAL::InitialiseClass() {}
void ALineShaderHAL::DeinitialiseClass() {}
TClass ALineShaderHAL::ms_oClass("ALineShaderHAL", &ALineShader::ms_oClass, ALineShaderHAL::CreateTObject, ALineShaderHAL::CreateTObjectInPlace,
                       ALineShaderHAL::InitialiseClass, ALineShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(ALineShaderHAL), 4);

TDEFINE_CLASS(ALineMaterialHAL, ALineMaterial, 0x10000, 4);

TDEFINE_CLASS(ALineMeshHAL, ALineMesh, 0x10000, 4);

ALineShaderHAL::ALineShaderHAL() {}

TBOOL ALineShaderHAL::Create()
{
    if (!ALineShader::Create())
        return TFALSE;
    return TTRUE;
}

void ALineShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

TMaterial *ALineShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    return TNULL;
}

void ALineShaderHAL::Render(void *a_pRenderPacket)
{
}

TMesh *ALineShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    return TNULL;
}

void ALineShaderHAL::AddLineDirect(const TVector3 &a_rcStart, const TVector3 &a_rcEnd, TUINT32 a_uiStartColour,
                                   TUINT32 a_uiEndColour)
{
    GXMatrix oModelView;
    ConvertMatrixToGX(&oModelView, &TRenderInterface::GetSingleton()->GetCurrentContext()->m_oModelViewMatrix);
    GXLoadPosMtxImm(&oModelView, GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetCullMode(GX_CULL_NONE);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
    GXPosition3f32(a_rcStart.x, a_rcStart.y, a_rcStart.z);
    GXColor1u32(a_uiStartColour);
    GXPosition3f32(a_rcEnd.x, a_rcEnd.y, a_rcEnd.z);
    GXColor1u32(a_uiEndColour);
}
