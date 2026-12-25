// Registers classes ASkinShaderHAL, ASkinMaterialHAL and ASkinMeshHAL.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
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
#include "game/TTextureResourceHAL.h"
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
    m_pNoMaterial->Create(0);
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
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXColor oColour = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetChanMatColor(4, oColour);
}

void ASkinShaderHAL::EndFlush()
{
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXSetAlphaCompare(6, 0xA, 1, 0, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
}

ASkinMaterialHAL::ASkinMaterialHAL()
    : m_pOrderTable(TNULL)
{
    for (TINT i = 0; i < 4; i++) {
        m_abUnk75[i] = 0;
        m_afOffsetU[i] = 0.0f;
        m_afOffsetV[i] = 0.0f;
        m_aiStageModes[i] = 1;
    }
    m_aiStageModes[0] = 0;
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
        case 0:
            SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable0, 0);
            break;
        case 1:
            SetBlendOrderTable();
            break;
        case 3:
            SetBlendOrderTable();
            break;
        case 2:
            SetBlendOrderTable();
            break;
        case 4:
            SetBlendOrderTable();
            break;
        case 5:
            SetBlendOrderTable();
            break;
        case 6:
            SetBlendOrderTable();
            break;
        case 7:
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
    GXSetTevColor(3, oColour0);
    GXSetTevColor(2, oColour1);
    GXSetTevSwapModeTable(1, 0, 3, 3, 3);
    GXSetTevSwapModeTable(2, 2, 2, 2, 3);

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

            if (m_abUnk75[i] == 1) {
                GXSetTexCoordGen2(i, 0, 1, 0x21, 0, 0x7D);
            } else {
                GXMatrix oMatrix;
                PSMTXTrans(&oMatrix, m_afOffsetU[i], m_afOffsetV[i], 0.0f);
                GXLoadTexMtxImm(&oMatrix, 0x24, 0);
                GXSetTexCoordGen2(i, 0, 4, 0x24, 0, 0x7D);
            }

            GXSetTevSwapMode(iStage, 0, 0);
            GXSetTevOrder(iStage, i, i, 4);

            switch (m_aiStageModes[i]) {
            case 0:
                if (bTwoMaps == TTRUE) {
                    GXSetTevSwapMode(iStage, 0, 1);
                    GXSetTevSwapMode(iStage + 1, 0, 2);
                    GXSetTevColorIn(iStage, 15, 8, 6, 15);
                    GXSetTevColorOp(iStage, 0, 0, 0, 0, 0);
                    GXSetTevOrder(iStage, i, i, 4);
                    GXSetTevColorIn(iStage + 1, 15, 8, 4, 0);
                    GXSetTevColorOp(iStage + 1, 0, 0, 0, 1, 0);
                    GXSetTevAlphaIn(iStage + 1, 7, 6, 4, 7);
                    GXSetTevAlphaOp(iStage + 1, 0, 0, 0, 1, 0);
                    GXSetTevOrder(iStage + 1, i, i + 1, 4);
                    GXSetTevColorIn(iStage + 2, 15, 10, 0, 15);
                    GXSetTevColorOp(iStage + 2, 0, 0, 0, 1, 0);
                    GXSetTevAlphaIn(iStage + 2, 7, 5, 0, 7);
                    GXSetTevAlphaOp(iStage + 2, 0, 0, 0, 1, 0);
                    GXSetTevOrder(iStage + 2, 0xFF, 0xFF, 4);
                    iStage += 3;
                    iNumStages += 3;
                } else {
                    GXSetTevColorIn(iStage, 15, 8, 10, 15);
                    GXSetTevColorOp(iStage, 0, 0, 0, 1, 0);
                    GXSetTevAlphaIn(iStage, 7, 4, 5, 7);
                    GXSetTevAlphaOp(iStage, 0, 0, 0, 1, 0);
                    iStage++;
                    iNumStages++;
                }
                break;
            case 1:
                GXSetTevColorIn(iStage, 15, 8, 0, 15);
                GXSetTevColorOp(iStage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(iStage, 7, 7, 7, 0);
                GXSetTevAlphaOp(iStage, 0, 0, 0, 1, 0);
                iStage++;
                iNumStages++;
                break;
            case 2:
                if (bTwoMaps == TTRUE) {
                    GXSetTevSwapMode(iStage, 0, 1);
                    GXSetTevSwapMode(iStage + 1, 0, 2);
                    GXSetTevColorIn(iStage, 15, 8, 6, 0);
                    GXSetTevColorOp(iStage, 0, 0, 0, 0, 0);
                    GXSetTevOrder(iStage, i, i, 4);
                    GXSetTevColorIn(iStage + 1, 15, 8, 4, 0);
                    GXSetTevColorOp(iStage + 1, 0, 0, 0, 1, 0);
                    GXSetTevAlphaIn(iStage + 1, 7, 6, 4, 0);
                    GXSetTevAlphaOp(iStage + 1, 0, 0, 0, 1, 0);
                    GXSetTevOrder(iStage + 1, i, i + 1, 4);
                    iStage += 2;
                    iNumStages += 2;
                } else {
                    GXSetTevColorIn(iStage, 15, 8, 12, 0);
                    GXSetTevColorOp(iStage, 0, 0, 0, 1, 0);
                    GXSetTevAlphaIn(iStage, 7, 4, 6, 0);
                    GXSetTevAlphaOp(iStage, 0, 0, 0, 1, 0);
                    iStage++;
                    iNumStages++;
                }
                break;
            case 3:
                if (bTwoMaps == TTRUE) {
                    GXSetTevSwapMode(iStage, 0, 1);
                    GXSetTevSwapMode(iStage + 1, 0, 2);
                    GXSetTevColorIn(iStage, 15, 8, 6, 0);
                    GXSetTevColorOp(iStage, 1, 0, 0, 0, 0);
                    GXSetTevOrder(iStage, i, i, 4);
                    GXSetTevColorIn(iStage + 1, 15, 8, 4, 0);
                    GXSetTevColorOp(iStage + 1, 0, 0, 0, 1, 0);
                    GXSetTevAlphaIn(iStage + 1, 7, 6, 4, 0);
                    GXSetTevAlphaOp(iStage + 1, 0, 0, 0, 1, 0);
                    GXSetTevOrder(iStage + 1, i, i + 1, 4);
                    iStage += 2;
                    iNumStages += 2;
                } else {
                    GXSetTevColorIn(iStage, 15, 8, 12, 0);
                    GXSetTevColorOp(iStage, 1, 0, 0, 1, 0);
                    GXSetTevAlphaIn(iStage, 7, 7, 7, 0);
                    GXSetTevAlphaOp(iStage, 0, 0, 0, 1, 0);
                    iStage++;
                    iNumStages++;
                }
                break;
            case 4:
                GXSetTevColorIn(iStage, 0, 8, 9, 15);
                GXSetTevColorOp(iStage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(iStage, 7, 6, 0, 4);
                GXSetTevAlphaOp(iStage, 0, 0, 0, 1, 0);
                iStage++;
                iNumStages++;
                break;
            }
        } else {
            iNumStages++;
            GXSetTevOrder(iStage, 0xFF, 0xFF, 4);
            GXSetTevOp(iStage, 4);
        }
    }

    GXSetNumTevStages((TUINT8)iNumStages);

    if (m_eFlags & 1)
        GXSetCullMode(0);
    else if (m_eFlags & 4)
        GXSetCullMode(2);
    else
        GXSetCullMode(1);

    switch (m_eBlendMode) {
    case 0:
        if (bAlpha == true) {
            GXSetZCompLoc(0);
            m_uiAlphaReference = 1;
            GXSetZMode(1, 3, 1);
        } else {
            m_uiAlphaReference = 0x80;
            GXSetZCompLoc(1);
        }
        break;
    case 7:
        GXSetZCompLoc(0);
        GXSetCullMode(0);
        m_uiAlphaReference = 1;
        GXSetZMode(1, 3, 1);
        GXSetBlendMode(0, 4, 5, 0xF);
        GXSetColorUpdate(0);
        break;
    case 3:
    case 5:
        GXSetZCompLoc(0);
        m_uiAlphaReference = 1;
        GXSetBlendMode(1, 4, 1, 0xF);
        break;
    case 1:
        GXSetZCompLoc(0);
        m_uiAlphaReference = 1;
        GXSetZMode(1, 3, 0);
        GXSetBlendMode(1, 4, 5, 0xF);
        break;
    case 4:
    case 6:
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
    GXLoadLightObjImm(&oLight, 1);
    GXSetChanAmbColor(0, oAmbient);
    GXSetChanAmbColor(2, oColour);
    GXSetChanAmbColor(1, oAmbient);
    GXSetChanAmbColor(3, oColour);

    ASkinMeshData *pData = pMesh->m_pData;
    if (pMaterial->m_eBlendMode == 0) {
        if (uiAlpha <= 0xFD) {
            GXSetAlphaCompare(6, (TUINT8)(uiAlpha * 0.5f), 1, 0, 0);
            GXSetBlendMode(1, 4, 5, 0xF);
        } else {
            GXSetAlphaCompare(6, 0x80, 1, 0, 0);
            GXSetBlendMode(0, 4, 5, 0xF);
        }
    } else {
        GXSetAlphaCompare(6, pMaterial->m_uiAlphaReference, 1, 0, 0);
    }

    if (pData->m_uiHasColours & 0x80) {
        TINT iColours = 0;
        GXSetNumChans(1);
        GXSetChanCtrl(0, 0, 1, 1, 0, 2, 2);
        GXSetChanCtrl(2, 0, 1, 1, 0, 2, 2);
        GXClearVtxDesc();
        GXSetVtxDesc(0, 1);
        GXSetVtxDesc(9, pData->m_uiHasColours & 0x7F);
        GXSetVtxDesc(11, pData->m_uiHasAlpha & 0x7F);
        GXSetVtxDesc(13, pData->m_uiTexCoordType);
        if (pData->m_uiHasAlpha & 0x80)
            iColours = 3;
        GXSetVtxAttrFmt(0, 9, 1, 3, pData->m_uiPositionFrac);
        GXSetVtxAttrFmt(0, 11, 0, iColours, 0);
        GXSetVtxAttrFmt(0, 13, 1, 3, 8);
        GXInvalidateVtxCache();
        GXSetArray(9, pData->m_pPositions, 6);
        GXSetArray(11, pData->m_pNormals, 2);
        GXSetArray(13, pData->m_pTexCoords, 4);
    } else {
        GXSetNumChans(1);
        GXSetChanCtrl(0, 1, 0, 0, 1, 2, 2);
        GXSetChanCtrl(2, 1, 0, 0, 0, 2, 2);
        GXClearVtxDesc();
        GXSetVtxDesc(0, 1);
        GXSetVtxDesc(9, pData->m_uiHasColours & 0x7F);
        GXSetVtxDesc(10, pData->m_uiHasAlpha & 0x7F);
        GXSetVtxDesc(13, pData->m_uiTexCoordType);
        GXSetVtxAttrFmt(0, 9, 1, 3, pData->m_uiPositionFrac);
        GXSetVtxAttrFmt(0, 10, 0, 1, 6);
        GXSetVtxAttrFmt(0, 13, 1, 3, 8);
        GXInvalidateVtxCache();
        GXSetArray(9, pData->m_pPositions, 6);
        GXSetArray(10, pData->m_pNormals, 3);
        GXSetArray(13, pData->m_pTexCoords, 4);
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
