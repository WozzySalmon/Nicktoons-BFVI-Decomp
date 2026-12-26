// Registers classes ASkinShaderHAL, ASkinMaterialHAL and ASkinMeshHAL.
#include <new>
#include "dolphin/gxenum.h"
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "toshi/TMesh.h"
#include "toshi/TMaterial.h"
#include "toshi/TShader.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TViewport.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASkinMaterialHAL.h"
#include "game/ASkinMeshHAL.h"
#include "game/GXDraw.h"
#include "toshi/TTextureResourceHAL.h"
#include "toshi/TSkeleton.h"
#include "toshi/TRenderPacket.h"


TMatrix44 s_oSkinMatrix = TMatrix44::IDENTITY;

TClass *ASkinShaderHAL::GetClass() const { return &ms_oClass; }
TObject *ASkinShaderHAL::CreateTObject() { return (TObject *)new ASkinShaderHAL(); }
TObject *ASkinShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASkinShaderHAL(); }
void ASkinShaderHAL::InitialiseClass() {}
void ASkinShaderHAL::DeinitialiseClass() {}
TClass ASkinShaderHAL::ms_oClass("ASkinShaderHAL", &ASkinShader::ms_oClass, ASkinShaderHAL::CreateTObject, ASkinShaderHAL::CreateTObjectInPlace,
                       ASkinShaderHAL::InitialiseClass, ASkinShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASkinShaderHAL), 4);

TClass *ASkinMaterialHAL::GetClass() const { return &ms_oClass; }
TObject *ASkinMaterialHAL::CreateTObject() { return (TObject *)new ASkinMaterialHAL(); }
TObject *ASkinMaterialHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASkinMaterialHAL(); }
void ASkinMaterialHAL::InitialiseClass() {}
void ASkinMaterialHAL::DeinitialiseClass() {}
TClass ASkinMaterialHAL::ms_oClass("ASkinMaterialHAL", &ASkinMaterial::ms_oClass, ASkinMaterialHAL::CreateTObject, ASkinMaterialHAL::CreateTObjectInPlace,
                       ASkinMaterialHAL::InitialiseClass, ASkinMaterialHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASkinMaterialHAL), 4);

TClass *ASkinMeshHAL::GetClass() const { return &ms_oClass; }
TObject *ASkinMeshHAL::CreateTObject() { return (TObject *)new ASkinMeshHAL(); }
TObject *ASkinMeshHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASkinMeshHAL(); }
void ASkinMeshHAL::InitialiseClass() {}
void ASkinMeshHAL::DeinitialiseClass() {}
TClass ASkinMeshHAL::ms_oClass("ASkinMeshHAL", &ASkinMesh::ms_oClass, ASkinMeshHAL::CreateTObject, ASkinMeshHAL::CreateTObjectInPlace,
                       ASkinMeshHAL::InitialiseClass, ASkinMeshHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASkinMeshHAL), 4);

ASkinShaderHAL::ASkinShaderHAL()
{
}

ASkinShaderHAL::~ASkinShaderHAL()
{
}

TBOOL ASkinShaderHAL::Create()
{
    m_oTable0.Create(this, -390);
    m_aTables[0].Create(this, 1000);
    m_aTables[1].Create(this, 4100);
    m_aTables[2].Create(this, 5100);
    m_oTable4.Create(this, -400);
    m_iUnused88 = 0;
    Validate();
    TShader::Create();
    m_pNoMaterial = CreateMaterial("no_mat");
    m_pNoMaterial->Create(ASkinMaterial::BLENDMODE_DEFAULT);
    return TTRUE;
}

void ASkinShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

ASkinMesh *ASkinShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    ASkinMeshHAL *pMesh = new ASkinMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

ASkinMaterial *ASkinShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    ASkinMaterialHAL *pMaterial = new ASkinMaterialHAL();
    pMaterial->m_pShader = this;
    return pMaterial;
}

void ASkinShaderHAL::Flush()
{
}

void ASkinShaderHAL::StartFlush()
{
    GXSetColorUpdate(1);
    GXSetDstAlpha(1, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXColor oColour = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetChanMatColor(GX_COLOR0A0, oColour);
}

void ASkinShaderHAL::EndFlush()
{
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetAlphaCompare(GX_GEQUAL, 0xA, GX_AOP_OR, GX_NEVER, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
}

ASkinMaterialHAL::ASkinMaterialHAL()
    : m_pOrderTable(TNULL)
{
    for (TINT i = 0; i < 4; i++) {
        m_abEnvMaps[i] = 0;
        m_afOffsetU[i] = 0.0f;
        m_afOffsetV[i] = 0.0f;
        m_aiStageModes[i] = STAGE_Modulate;
    }
    m_aiStageModes[0] = STAGE_Default;
}

TBOOL ASkinMaterialHAL::Create(TINT a_eBlendMode)
{
    SetBlendMode(a_eBlendMode, 0);
    return ASkinMaterial::Create(a_eBlendMode);
}

void ASkinMaterialHAL::OnDestroy()
{
    SetOrderTable(TNULL, 0);
    TMaterial::OnDestroy();
}

void ASkinMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnused)
{
    TOrderTable *pOld = m_pOrderTable;
    if (a_pOrderTable != pOld) {
        if (pOld != TNULL)
            pOld->DeregisterMaterial(m_pRegMaterial);
        if (a_pOrderTable != TNULL)
            a_pOrderTable->RegisterMaterial(this);
        m_pOrderTable = a_pOrderTable;
    }
}

void ASkinMaterialHAL::SetBlendMode(TINT a_eBlendMode, TINT a_iStage)
{
    if (a_iStage == 0) {
        switch (a_eBlendMode) {
        case BLENDMODE_DEFAULT:
            SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable0, 0);
            break;
        case BLENDMODE_TRANSLUCENT:
            SetBlendOrderTable();
            break;
        case BLENDMODE_ADDITIVE:
            SetBlendOrderTable();
            break;
        case BLENDMODE_MODULATE:
            SetBlendOrderTable();
            break;
        case BLENDMODE_SUBTRACTIVE:
            SetBlendOrderTable();
            break;
        case BLENDMODE_5:
            SetBlendOrderTable();
            break;
        case BLENDMODE_6:
            SetBlendOrderTable();
            break;
        case BLENDMODE_ZPASS:
            SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable4, 0);
            break;
        default:
            break;
        }
    }
    ASkinMaterial::SetBlendMode(a_eBlendMode, 0);
}

void ASkinMaterialHAL::SetBlendOrderTable()
{
    if (IsFlag(0x40))
        SetOrderTable(static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->GetOrderTable(1), 0);
    else if (IsFlag(0x80))
        SetOrderTable(static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->GetOrderTable(2), 0);
    else
        SetOrderTable(static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->GetOrderTable(0), 0);
}

void ASkinMaterialHAL::PreRender()
{
    GXColor oColour0 = { 0xFF, 0xFF, 0, 0 };
    GXColor oColour1 = { 0, 0, 0xFF, 0xFF };

    bool bAlpha = false;
    TINT iMap = 0;
    TINT iStage = 0;
    GXSetTevColor(GX_TEVREG2, oColour0);
    GXSetTevColor(GX_TEVREG1, oColour1);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);

    TINT iNumTextures = m_iNumTextures;
    if (iNumTextures > 1) {
        for (TINT i = 1; i < iNumTextures; i++) {
            TTextureResourceHAL *pTexture = static_cast<TTextureResourceHAL *>(m_pTextures[i]);
            if (pTexture && pTexture->NeedsTwoMaps())
                m_iNumTextures = 1;
        }
    }
    GXSetNumTexGens((TUINT8)iNumTextures);

    TINT iNumStages = 0;
    for (TINT i = 0; i < iNumTextures; i++) {
        TTextureResourceHAL *pTexture = static_cast<TTextureResourceHAL *>(m_pTextures[i]);
        if (pTexture) {
            bAlpha |= pTexture->HasAlpha();
            TBOOL bTwoMaps = pTexture->NeedsTwoMaps();
            if (bTwoMaps == TTRUE) {
                pTexture->BindDual(iMap);
                iMap += 2;
            } else {
                pTexture->Bind(iMap, 0);
                iMap++;
            }

            if (m_abEnvMaps[i] == 1) {
                GXSetTexCoordGen2(i, GX_TG_MTX3x4, GX_TG_NRM, GX_TEXMTX1, 0, GX_PTIDENTITY);
            } else {
                GXMatrix oMatrix;
                PSMTXTrans(&oMatrix, m_afOffsetU[i], m_afOffsetV[i], 0.0f);
                GXLoadTexMtxImm(&oMatrix, GX_TEXMTX2, GX_MTX3x4);
                GXSetTexCoordGen2(i, GX_TG_MTX3x4, GX_TG_TEX0, GX_TEXMTX2, 0, GX_PTIDENTITY);
            }

            GXSetTevSwapMode(iStage, GX_TEV_SWAP0, GX_TEV_SWAP0);
            GXSetTevOrder(iStage, i, i, GX_COLOR0A0);

            switch (m_aiStageModes[i]) {
            case STAGE_Default:
                if (bTwoMaps == TTRUE) {
                    GXSetTevSwapMode(iStage, GX_TEV_SWAP0, GX_TEV_SWAP1);
                    GXSetTevSwapMode(iStage + 1, GX_TEV_SWAP0, GX_TEV_SWAP2);
                    GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_ZERO);
                    GXSetTevColorOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
                    GXSetTevOrder(iStage, i, i, GX_COLOR0A0);
                    GXSetTevColorIn(iStage + 1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C1, GX_CC_CPREV);
                    GXSetTevColorOp(iStage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(iStage + 1, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
                    GXSetTevAlphaOp(iStage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevOrder(iStage + 1, i, i + 1, GX_COLOR0A0);
                    GXSetTevColorIn(iStage + 2, GX_CC_ZERO, GX_CC_RASC, GX_CC_CPREV, GX_CC_ZERO);
                    GXSetTevColorOp(iStage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(iStage + 2, GX_CA_ZERO, GX_CA_RASA, GX_CA_APREV, GX_CA_ZERO);
                    GXSetTevAlphaOp(iStage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevOrder(iStage + 2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
                    iStage += 3;
                    iNumStages += 3;
                } else {
                    GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
                    GXSetTevColorOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(iStage, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
                    GXSetTevAlphaOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    iStage++;
                    iNumStages++;
                }
                break;
            case STAGE_Modulate:
                GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_CPREV, GX_CC_ZERO);
                GXSetTevColorOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                GXSetTevAlphaIn(iStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                GXSetTevAlphaOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                iStage++;
                iNumStages++;
                break;
            case STAGE_Additive:
                if (bTwoMaps == TTRUE) {
                    GXSetTevSwapMode(iStage, GX_TEV_SWAP0, GX_TEV_SWAP1);
                    GXSetTevSwapMode(iStage + 1, GX_TEV_SWAP0, GX_TEV_SWAP2);
                    GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_CPREV);
                    GXSetTevColorOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
                    GXSetTevOrder(iStage, i, i, GX_COLOR0A0);
                    GXSetTevColorIn(iStage + 1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C1, GX_CC_CPREV);
                    GXSetTevColorOp(iStage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(iStage + 1, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_APREV);
                    GXSetTevAlphaOp(iStage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevOrder(iStage + 1, i, i + 1, GX_COLOR0A0);
                    iStage += 2;
                    iNumStages += 2;
                } else {
                    GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
                    GXSetTevColorOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(iStage, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);
                    GXSetTevAlphaOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    iStage++;
                    iNumStages++;
                }
                break;
            case STAGE_Subtractive:
                if (bTwoMaps == TTRUE) {
                    GXSetTevSwapMode(iStage, GX_TEV_SWAP0, GX_TEV_SWAP1);
                    GXSetTevSwapMode(iStage + 1, GX_TEV_SWAP0, GX_TEV_SWAP2);
                    GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_CPREV);
                    GXSetTevColorOp(iStage, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
                    GXSetTevOrder(iStage, i, i, GX_COLOR0A0);
                    GXSetTevColorIn(iStage + 1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C1, GX_CC_CPREV);
                    GXSetTevColorOp(iStage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(iStage + 1, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_APREV);
                    GXSetTevAlphaOp(iStage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevOrder(iStage + 1, i, i + 1, GX_COLOR0A0);
                    iStage += 2;
                    iNumStages += 2;
                } else {
                    GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
                    GXSetTevColorOp(iStage, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(iStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                    GXSetTevAlphaOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    iStage++;
                    iNumStages++;
                }
                break;
            case STAGE_Decal:
                GXSetTevColorIn(iStage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO);
                GXSetTevColorOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                GXSetTevAlphaIn(iStage, GX_CA_ZERO, GX_CA_KONST, GX_CA_APREV, GX_CA_TEXA);
                GXSetTevAlphaOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                iStage++;
                iNumStages++;
                break;
            }
        } else {
            iNumStages++;
            GXSetTevOrder(iStage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
            GXSetTevOp(iStage, GX_PASSCLR);
        }
    }

    GXSetNumTevStages((TUINT8)iNumStages);

    if (m_eFlags & 1)
        GXSetCullMode(GX_CULL_NONE);
    else if (m_eFlags & 4)
        GXSetCullMode(GX_CULL_BACK);
    else
        GXSetCullMode(GX_CULL_FRONT);

    switch (m_eBlendMode) {
    case BLENDMODE_DEFAULT:
        if (bAlpha == true) {
            GXSetZCompLoc(0);
            m_uiAlphaReference = 1;
            GXSetZMode(1, GX_LEQUAL, 1);
        } else {
            m_uiAlphaReference = 0x80;
            GXSetZCompLoc(1);
        }
        break;
    case BLENDMODE_ZPASS:
        GXSetZCompLoc(0);
        GXSetCullMode(GX_CULL_NONE);
        m_uiAlphaReference = 1;
        GXSetZMode(1, GX_LEQUAL, 1);
        GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        GXSetColorUpdate(0);
        break;
    case BLENDMODE_ADDITIVE:
    case BLENDMODE_5:
        GXSetZCompLoc(0);
        m_uiAlphaReference = 1;
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
        break;
    case BLENDMODE_TRANSLUCENT:
        GXSetZCompLoc(0);
        m_uiAlphaReference = 1;
        GXSetZMode(1, GX_LEQUAL, 0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        break;
    case BLENDMODE_SUBTRACTIVE:
    case BLENDMODE_6:
        GXSetZCompLoc(0);
        m_uiAlphaReference = 1;
        break;
    }
}

void ASkinMaterialHAL::PostRender()
{
}

ASkinMeshHAL::ASkinMeshHAL()
    : m_pData(TNULL)
{
}

TBOOL ASkinMeshHAL::Render()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TRenderContext *pContext = pRenderer->GetCurrentContext();
    TRenderPacket *pPacket = m_pMaterial->m_pRegMaterial->AddRenderPacket(this);
    pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);
    pPacket->m_uiSkeletonInstance = (TUINT32)pContext->m_pCurrentSkeletonInstance;
    pPacket->SetAmbientColour(pContext->m_AmbientColor.AsVector3());
    pPacket->SetLightColour(pRenderer->m_LightColour.AsBasisVector3(BASISVECTOR_RIGHT));
    pPacket->SetLightDirection(pRenderer->m_LightDirection.AsBasisVector3(BASISVECTOR_RIGHT));
    pPacket->SetAlpha(pContext->m_fAlphaBlend);
    pPacket->SetShadeCoefficient(pContext->m_fShadeCoefficient);
    s_oSkinMatrix = pContext->m_oWorldViewMatrix;
    return TTRUE;
}

void ASkinShaderHAL::Render(void *a_pRenderPacket)
{
    const TFLOAT fDistance = 1000000.0f;
    TRenderPacket *pPacket = static_cast<TRenderPacket *>(a_pRenderPacket);
    ASkinMeshHAL *pMesh = static_cast<ASkinMeshHAL *>(pPacket->m_pMesh);
    ASkinMaterialHAL *pMaterial = static_cast<ASkinMaterialHAL *>(pPacket->m_pMaterial);
    TUINT8 uiAlpha = pPacket->m_uiAlpha;

    GXLightObj oLight;
    const TVector3 &rAmbient = pPacket->m_vAmbientColour;
    const TVector3 &rLight = pPacket->m_vLightColour;
    GXColor oColour = { 0xFF, 0xFF, 0xFF, uiAlpha };
    GXColor oAmbient = { (TUINT8)(rAmbient.x * 255.0f), (TUINT8)(rAmbient.y * 255.0f), (TUINT8)(rAmbient.z * 255.0f), 0 };
    GXColor oLightColour = { (TUINT8)(rLight.x * 255.0f), (TUINT8)(rLight.y * 255.0f), (TUINT8)(rLight.z * 255.0f), 0 };

    TVector3 vDirection;
    TMatrix44::RotateVector(vDirection, s_oSkinMatrix, pPacket->m_vLightDirection);
    vDirection.x *= fDistance;
    vDirection.y *= fDistance;
    vDirection.z *= fDistance;
    vDirection.y = -vDirection.y;
    vDirection.z = -vDirection.z;
    GXInitLightColor(&oLight, oLightColour);
    GXInitLightPos(&oLight, vDirection.x, vDirection.y, vDirection.z);
    GXLoadLightObjImm(&oLight, GX_LIGHT0);
    GXSetChanAmbColor(GX_COLOR0, oAmbient);
    GXSetChanAmbColor(GX_ALPHA0, oColour);
    GXSetChanAmbColor(GX_COLOR1, oAmbient);
    GXSetChanAmbColor(GX_ALPHA1, oColour);

    ASkinMeshData *pData = pMesh->m_pData;
    if (pMaterial->m_eBlendMode == ASkinMaterial::BLENDMODE_DEFAULT) {
        if (uiAlpha <= 0xFD) {
            GXSetAlphaCompare(GX_GEQUAL, (TUINT8)(uiAlpha * 0.5f), GX_AOP_OR, GX_NEVER, 0);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        } else {
            GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
            GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        }
    } else {
        GXSetAlphaCompare(GX_GEQUAL, pMaterial->m_uiAlphaReference, GX_AOP_OR, GX_NEVER, 0);
    }

    if (pData->m_uiHasColours & 0x80) {
        TINT iColours = 0;
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_PNMTXIDX, GX_DIRECT);
        GXSetVtxDesc(GX_VA_POS, pData->m_uiHasColours & 0x7F);
        GXSetVtxDesc(GX_VA_CLR0, pData->m_uiHasAlpha & 0x7F);
        GXSetVtxDesc(GX_VA_TEX0, pData->m_uiTexCoordType);
        if (pData->m_uiHasAlpha & 0x80)
            iColours = 3;
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, pData->m_uiPositionFrac);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGB, iColours, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
        GXInvalidateVtxCache();
        GXSetArray(GX_VA_POS, pData->m_pPositions, 6);
        GXSetArray(GX_VA_CLR0, pData->m_pNormals, 2);
        GXSetArray(GX_VA_TEX0, pData->m_pTexCoords, 4);
    } else {
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0, 1, GX_SRC_REG, GX_SRC_REG, 1, GX_DF_CLAMP, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, 1, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_CLAMP, GX_AF_NONE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_PNMTXIDX, GX_DIRECT);
        GXSetVtxDesc(GX_VA_POS, pData->m_uiHasColours & 0x7F);
        GXSetVtxDesc(GX_VA_NRM, pData->m_uiHasAlpha & 0x7F);
        GXSetVtxDesc(GX_VA_TEX0, pData->m_uiTexCoordType);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, pData->m_uiPositionFrac);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 6);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
        GXInvalidateVtxCache();
        GXSetArray(GX_VA_POS, pData->m_pPositions, 6);
        GXSetArray(GX_VA_NRM, pData->m_pNormals, 3);
        GXSetArray(GX_VA_TEX0, pData->m_pTexCoords, 4);
    }

    GXMatrix aMatrices[255];
    GXMatrix aNormalMatrices[255];
    const TMatrix44 &rModelView = pPacket->m_oModelViewMatrix;
    TSkeletonInstance *pSkeleton = (TSkeletonInstance *)pPacket->m_uiSkeletonInstance;
    m_pBones = pMesh->m_pData->m_pBones;
    ASkinMeshBones *pBones = m_pBones->m_pBones;
    TINT iNum = m_pBones->m_iCount;
    for (TINT i = 0; i < iNum; i++) {
        ASkinMeshBones *pEntry = &pBones[i];
        GXMatrix oInverse;
        TMatrix44 oMatrix;
        TINT iCount = pEntry->m_uiNumBones;
        if (iCount == 1) {
            oMatrix.Multiply(rModelView, pSkeleton->m_pBones[pEntry->m_auiBones[0]]);
        } else {
            TMatrix44 oWeighted;
            oWeighted.MultiplyScalar(pSkeleton->m_pBones[pEntry->m_auiBones[0]], pEntry->m_afWeights[0]);
            for (TINT j = 1; j < iCount; j++) {
                TMatrix44 oTemp;
                oTemp.MultiplyScalar(pSkeleton->m_pBones[pEntry->m_auiBones[j]], pEntry->m_afWeights[j]);
                oWeighted += oTemp;
            }
            oMatrix.Multiply(rModelView, oWeighted);
        }

        ConvertMatrixToGX(&aMatrices[i], &oMatrix);
        PSMTXInverse(&aMatrices[i], &oInverse);
        aNormalMatrices[i].m_af[0][0] = oInverse.m_af[0][0];
        aNormalMatrices[i].m_af[0][1] = oInverse.m_af[1][0];
        aNormalMatrices[i].m_af[0][2] = oInverse.m_af[2][0];
        aNormalMatrices[i].m_af[1][0] = oInverse.m_af[0][1];
        aNormalMatrices[i].m_af[1][1] = oInverse.m_af[1][1];
        aNormalMatrices[i].m_af[1][2] = oInverse.m_af[2][1];
        aNormalMatrices[i].m_af[2][0] = oInverse.m_af[0][2];
        aNormalMatrices[i].m_af[2][1] = oInverse.m_af[1][2];
        aNormalMatrices[i].m_af[2][2] = oInverse.m_af[2][2];
    }

    DCStoreRange(aMatrices, iNum * sizeof(GXMatrix));
    DCStoreRange(aNormalMatrices, iNum * sizeof(GXMatrix));
    for (TINT i = 0; i < pData->m_iCount; i++) {
        for (TINT j = 0; j < 10; j++) {
            if (pData->m_pEntries[i].m_auiMatrices[j] == 0xFF)
                break;
            TINT iMatrix = pData->m_pEntries[i].m_auiMatrices[j];
            GXLoadPosMtxImm(&aMatrices[iMatrix], j * 3);
            GXLoadNrmMtxImm(&aNormalMatrices[iMatrix], j * 3);
        }
        GXCallDisplayList(pData->m_pEntries[i].m_pDisplayList, pData->m_pEntries[i].m_uiSize);
    }
}

TBOOL ASkinMeshHAL::SetData(void *a_pData)
{
    Validate();
    m_pData = (ASkinMeshData *)a_pData;
    for (TINT i = 0; i < m_pData->m_iCount; i++) {
        ASkinMeshEntry *pEntry = &m_pData->m_pEntries[i];
        DCFlushRange(pEntry->m_pDisplayList, pEntry->m_uiSize);
    }
    m_State |= 1;
    return TTRUE;
}

void ASkinMeshHAL::OnDestroy()
{
    ASkinMesh::OnDestroy();
}

TOrderTable *ASkinShaderHAL::GetOrderTable(TINT a_iIndex)
{
    return &m_aTables[a_iIndex];
}
