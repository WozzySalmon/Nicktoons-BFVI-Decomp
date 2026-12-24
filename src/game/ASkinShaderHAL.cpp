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


extern TMatrix44 lbl_800CFD90 __asm__("_9TMatrix44.IDENTITY");
TMatrix44 s_oSkinMatrix __asm__("lbl_800CB0C0") = lbl_800CFD90;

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
    m_iUnk88 = 0;
    Validate();
    TShader::Create();
    m_pUnk8C = CreateMaterial("no_mat");
    m_pUnk8C->Create(0);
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
    fn_8003E6C0(1);
    fn_8003E880(1, 0);
    fn_8003E6C0(1);
    fn_8003E6EC(1);
    fn_8003E718(1, 3, 1);
    fn_8003E66C(1, 4, 5, 0xF);
    GXColor oColour = { 0xFF, 0xFF, 0xFF, 0xFF };
    fn_8003C848(4, oColour);
}

void ASkinShaderHAL::EndFlush()
{
    fn_8003E30C(1);
    fn_8003B04C(1);
    fn_8003E30C(1);
    fn_8003E718(1, 3, 1);
    fn_8003E66C(1, 4, 5, 0xF);
    fn_8003E0A0(6, 0xA, 1, 0, 0);
    fn_8003E6C0(1);
    fn_8003E6EC(1);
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

void ASkinMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnk)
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

void ASkinMaterialHAL::SetBlendMode(TINT a_eBlendMode, TINT a_iUnk)
{
    if (a_iUnk == 0) {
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
    fn_8003DEC0(3, oColour0);
    fn_8003DEC0(2, oColour1);
    fn_8003E020(1, 0, 3, 3, 3);
    fn_8003E020(2, 2, 2, 2, 3);

    TINT iNumTextures = m_iNumTextures;
    if (iNumTextures > 1) {
        for (TINT i = 1; i < iNumTextures; i++) {
            TTextureResourceHAL *pTexture = static_cast<TTextureResourceHAL *>(m_pTextures[i]);
            if (pTexture && pTexture->IsUnk10())
                m_iNumTextures = 1;
        }
    }
    fn_8003B04C((TUINT8)iNumTextures);

    TINT iNumStages = 0;
    for (TINT i = 0; i < iNumTextures; i++) {
        TTextureResourceHAL *pTexture = static_cast<TTextureResourceHAL *>(m_pTextures[i]);
        if (pTexture) {
            bAlpha |= pTexture->IsUnk40();
            TBOOL bTwoMaps = pTexture->IsUnk10();
            if (bTwoMaps == TTRUE) {
                pTexture->BindDual(iMap);
                iMap += 2;
            } else {
                pTexture->Bind(iMap, 0);
                iMap++;
            }

            if (m_abUnk75[i] == 1) {
                fn_8003ADCC(i, 0, 1, 0x21, 0, 0x7D);
            } else {
                GXMatrix oMatrix;
                fn_8001F104(&oMatrix, m_afOffsetU[i], m_afOffsetV[i], 0.0f);
                fn_8003EC28(&oMatrix, 0x24, 0);
                fn_8003ADCC(i, 0, 4, 0x24, 0, 0x7D);
            }

            fn_8003DFD8(iStage, 0, 0);
            fn_8003E170(iStage, i, i, 4);

            switch (m_aiStageModes[i]) {
            case 0:
                if (bTwoMaps == TTRUE) {
                    fn_8003DFD8(iStage, 0, 1);
                    fn_8003DFD8(iStage + 1, 0, 2);
                    fn_8003DD68(iStage, 15, 8, 6, 15);
                    fn_8003DDF0(iStage, 0, 0, 0, 0, 0);
                    fn_8003E170(iStage, i, i, 4);
                    fn_8003DD68(iStage + 1, 15, 8, 4, 0);
                    fn_8003DDF0(iStage + 1, 0, 0, 0, 1, 0);
                    fn_8003DDAC(iStage + 1, 7, 6, 4, 7);
                    fn_8003DE58(iStage + 1, 0, 0, 0, 1, 0);
                    fn_8003E170(iStage + 1, i, i + 1, 4);
                    fn_8003DD68(iStage + 2, 15, 10, 0, 15);
                    fn_8003DDF0(iStage + 2, 0, 0, 0, 1, 0);
                    fn_8003DDAC(iStage + 2, 7, 5, 0, 7);
                    fn_8003DE58(iStage + 2, 0, 0, 0, 1, 0);
                    fn_8003E170(iStage + 2, 0xFF, 0xFF, 4);
                    iStage += 3;
                    iNumStages += 3;
                } else {
                    fn_8003DD68(iStage, 15, 8, 10, 15);
                    fn_8003DDF0(iStage, 0, 0, 0, 1, 0);
                    fn_8003DDAC(iStage, 7, 4, 5, 7);
                    fn_8003DE58(iStage, 0, 0, 0, 1, 0);
                    iStage++;
                    iNumStages++;
                }
                break;
            case 1:
                fn_8003DD68(iStage, 15, 8, 0, 15);
                fn_8003DDF0(iStage, 0, 0, 0, 1, 0);
                fn_8003DDAC(iStage, 7, 7, 7, 0);
                fn_8003DE58(iStage, 0, 0, 0, 1, 0);
                iStage++;
                iNumStages++;
                break;
            case 2:
                if (bTwoMaps == TTRUE) {
                    fn_8003DFD8(iStage, 0, 1);
                    fn_8003DFD8(iStage + 1, 0, 2);
                    fn_8003DD68(iStage, 15, 8, 6, 0);
                    fn_8003DDF0(iStage, 0, 0, 0, 0, 0);
                    fn_8003E170(iStage, i, i, 4);
                    fn_8003DD68(iStage + 1, 15, 8, 4, 0);
                    fn_8003DDF0(iStage + 1, 0, 0, 0, 1, 0);
                    fn_8003DDAC(iStage + 1, 7, 6, 4, 0);
                    fn_8003DE58(iStage + 1, 0, 0, 0, 1, 0);
                    fn_8003E170(iStage + 1, i, i + 1, 4);
                    iStage += 2;
                    iNumStages += 2;
                } else {
                    fn_8003DD68(iStage, 15, 8, 12, 0);
                    fn_8003DDF0(iStage, 0, 0, 0, 1, 0);
                    fn_8003DDAC(iStage, 7, 4, 6, 0);
                    fn_8003DE58(iStage, 0, 0, 0, 1, 0);
                    iStage++;
                    iNumStages++;
                }
                break;
            case 3:
                if (bTwoMaps == TTRUE) {
                    fn_8003DFD8(iStage, 0, 1);
                    fn_8003DFD8(iStage + 1, 0, 2);
                    fn_8003DD68(iStage, 15, 8, 6, 0);
                    fn_8003DDF0(iStage, 1, 0, 0, 0, 0);
                    fn_8003E170(iStage, i, i, 4);
                    fn_8003DD68(iStage + 1, 15, 8, 4, 0);
                    fn_8003DDF0(iStage + 1, 0, 0, 0, 1, 0);
                    fn_8003DDAC(iStage + 1, 7, 6, 4, 0);
                    fn_8003DE58(iStage + 1, 0, 0, 0, 1, 0);
                    fn_8003E170(iStage + 1, i, i + 1, 4);
                    iStage += 2;
                    iNumStages += 2;
                } else {
                    fn_8003DD68(iStage, 15, 8, 12, 0);
                    fn_8003DDF0(iStage, 1, 0, 0, 1, 0);
                    fn_8003DDAC(iStage, 7, 7, 7, 0);
                    fn_8003DE58(iStage, 0, 0, 0, 1, 0);
                    iStage++;
                    iNumStages++;
                }
                break;
            case 4:
                fn_8003DD68(iStage, 0, 8, 9, 15);
                fn_8003DDF0(iStage, 0, 0, 0, 1, 0);
                fn_8003DDAC(iStage, 7, 6, 0, 4);
                fn_8003DE58(iStage, 0, 0, 0, 1, 0);
                iStage++;
                iNumStages++;
                break;
            }
        } else {
            iNumStages++;
            fn_8003E170(iStage, 0xFF, 0xFF, 4);
            fn_8003DCDC(iStage, 4);
        }
    }

    fn_8003E30C((TUINT8)iNumStages);

    if (m_eFlags & 1)
        fn_8003BAF4(0);
    else if (m_eFlags & 4)
        fn_8003BAF4(2);
    else
        fn_8003BAF4(1);

    switch (m_eBlendMode) {
    case 0:
        if (bAlpha == true) {
            fn_8003E74C(0);
            m_uiAlphaReference = 1;
            fn_8003E718(1, 3, 1);
        } else {
            m_uiAlphaReference = 0x80;
            fn_8003E74C(1);
        }
        break;
    case 7:
        fn_8003E74C(0);
        fn_8003BAF4(0);
        m_uiAlphaReference = 1;
        fn_8003E718(1, 3, 1);
        fn_8003E66C(0, 4, 5, 0xF);
        fn_8003E6C0(0);
        break;
    case 3:
    case 5:
        fn_8003E74C(0);
        m_uiAlphaReference = 1;
        fn_8003E66C(1, 4, 1, 0xF);
        break;
    case 1:
        fn_8003E74C(0);
        m_uiAlphaReference = 1;
        fn_8003E718(1, 3, 0);
        fn_8003E66C(1, 4, 5, 0xF);
        break;
    case 4:
    case 6:
        fn_8003E74C(0);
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
    pPacket->SetUnk7D(pContext->m_fShadeCoefficient);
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
    fn_8003C6D8(&oLight, oLightColour);
    fn_8003C6C8(&oLight, vDirection.x, vDirection.y, vDirection.z);
    fn_8003C6E4(&oLight, 1);
    fn_8003C760(0, oAmbient);
    fn_8003C760(2, oColour);
    fn_8003C760(1, oAmbient);
    fn_8003C760(3, oColour);

    ASkinMeshData *pData = pMesh->m_pData;
    if (pMaterial->m_eBlendMode == 0) {
        if (uiAlpha <= 0xFD) {
            fn_8003E0A0(6, (TUINT8)(uiAlpha * 0.5f), 1, 0, 0);
            fn_8003E66C(1, 4, 5, 0xF);
        } else {
            fn_8003E0A0(6, 0x80, 1, 0, 0);
            fn_8003E66C(0, 4, 5, 0xF);
        }
    } else {
        fn_8003E0A0(6, pMaterial->m_uiAlphaReference, 1, 0, 0);
    }

    if (pData->m_uiHasColours & 0x80) {
        TINT iColours = 0;
        fn_8003C930(1);
        fn_8003C96C(0, 0, 1, 1, 0, 2, 2);
        fn_8003C96C(2, 0, 1, 1, 0, 2, 2);
        fn_8003A55C();
        fn_80039CD4(0, 1);
        fn_80039CD4(9, pData->m_uiHasColours & 0x7F);
        fn_80039CD4(11, pData->m_uiHasAlpha & 0x7F);
        fn_80039CD4(13, pData->m_uiTexCoordType);
        if (pData->m_uiHasAlpha & 0x80)
            iColours = 3;
        fn_8003A594(0, 9, 1, 3, pData->m_uiPositionFrac);
        fn_8003A594(0, 11, 0, iColours, 0);
        fn_8003A594(0, 13, 1, 3, 8);
        fn_8003ADBC();
        fn_8003AD78(9, pData->m_pPositions, 6);
        fn_8003AD78(11, pData->m_pNormals, 2);
        fn_8003AD78(13, pData->m_pTexCoords, 4);
    } else {
        fn_8003C930(1);
        fn_8003C96C(0, 1, 0, 0, 1, 2, 2);
        fn_8003C96C(2, 1, 0, 0, 0, 2, 2);
        fn_8003A55C();
        fn_80039CD4(0, 1);
        fn_80039CD4(9, pData->m_uiHasColours & 0x7F);
        fn_80039CD4(10, pData->m_uiHasAlpha & 0x7F);
        fn_80039CD4(13, pData->m_uiTexCoordType);
        fn_8003A594(0, 9, 1, 3, pData->m_uiPositionFrac);
        fn_8003A594(0, 10, 0, 1, 6);
        fn_8003A594(0, 13, 1, 3, 8);
        fn_8003ADBC();
        fn_8003AD78(9, pData->m_pPositions, 6);
        fn_8003AD78(10, pData->m_pNormals, 3);
        fn_8003AD78(13, pData->m_pTexCoords, 4);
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
        fn_8001F00C(&aMatrices[i], &oInverse);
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

    fn_80013F64(aMatrices, iNum * sizeof(GXMatrix));
    fn_80013F64(aNormalMatrices, iNum * sizeof(GXMatrix));
    for (TINT i = 0; i < pData->m_iCount; i++) {
        for (TINT j = 0; j < 10; j++) {
            if (pData->m_pEntries[i].m_auiMatrices[j] == 0xFF)
                break;
            TINT iMatrix = pData->m_pEntries[i].m_auiMatrices[j];
            fn_8003EB54(&aMatrices[iMatrix], j * 3);
            fn_8003EBA4(&aNormalMatrices[iMatrix], j * 3);
        }
        fn_8003E96C(pData->m_pEntries[i].m_pDisplayList, pData->m_pEntries[i].m_uiSize);
    }
}

TBOOL ASkinMeshHAL::SetData(void *a_pData)
{
    Validate();
    m_pData = (ASkinMeshData *)a_pData;
    for (TINT i = 0; i < m_pData->m_iCount; i++) {
        ASkinMeshEntry *pEntry = &m_pData->m_pEntries[i];
        fn_80013F34(pEntry->m_pDisplayList, pEntry->m_uiSize);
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
