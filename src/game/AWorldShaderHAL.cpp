// The GameCube version of the world shader, its material and its mesh.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderInterface.h"
#include "game/AWorldShaderHAL.h"
#include "game/AWorldMaterialHAL.h"
#include "game/AWorldMeshHAL.h"
#include "game/GXDraw.h"
#include "game/TTextureResourceHAL.h"

extern TINT g_aiTexMatrices[];
extern TINT g_aiTexCoords[];

// The depth flags of the last material.
static TUINT8 s_uiDepthFlags = 0;

TClass *AWorldShaderHAL::GetClass() const { return &ms_oClass; }
TObject *AWorldShaderHAL::CreateTObject() { return (TObject *)new AWorldShaderHAL(); }
TObject *AWorldShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWorldShaderHAL(); }
void AWorldShaderHAL::InitialiseClass() {}
void AWorldShaderHAL::DeinitialiseClass() {}
TClass AWorldShaderHAL::ms_oClass("AWorldShaderHAL", &AWorldShader::ms_oClass, AWorldShaderHAL::CreateTObject, AWorldShaderHAL::CreateTObjectInPlace,
                       AWorldShaderHAL::InitialiseClass, AWorldShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(AWorldShaderHAL), 16);

TClass *AWorldMaterialHAL::GetClass() const { return &ms_oClass; }
TObject *AWorldMaterialHAL::CreateTObject() { return (TObject *)new AWorldMaterialHAL(); }
TObject *AWorldMaterialHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWorldMaterialHAL(); }
void AWorldMaterialHAL::InitialiseClass() {}
void AWorldMaterialHAL::DeinitialiseClass() {}
TClass AWorldMaterialHAL::ms_oClass("AWorldMaterialHAL", &AWorldMaterial::ms_oClass, AWorldMaterialHAL::CreateTObject, AWorldMaterialHAL::CreateTObjectInPlace,
                       AWorldMaterialHAL::InitialiseClass, AWorldMaterialHAL::DeinitialiseClass, 0x10000,
                       sizeof(AWorldMaterialHAL), 4);

TClass *AWorldMeshHAL::GetClass() const { return &ms_oClass; }
TObject *AWorldMeshHAL::CreateTObject() { return (TObject *)new AWorldMeshHAL(); }
TObject *AWorldMeshHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWorldMeshHAL(); }
void AWorldMeshHAL::InitialiseClass() {}
void AWorldMeshHAL::DeinitialiseClass() {}
TClass AWorldMeshHAL::ms_oClass("AWorldMeshHAL", &AWorldMesh::ms_oClass, AWorldMeshHAL::CreateTObject, AWorldMeshHAL::CreateTObjectInPlace,
                       AWorldMeshHAL::InitialiseClass, AWorldMeshHAL::DeinitialiseClass, 0x10000,
                       sizeof(AWorldMeshHAL), 4);

AWorldShaderHAL::AWorldShaderHAL()
{
    m_vUnusedE0 = TVector4(0.0f, 0.0f, 0.0f, 1.0f);
    m_vUnusedF0 = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
}

AWorldShaderHAL::~AWorldShaderHAL()
{
}

TBOOL AWorldShaderHAL::Create()
{
    m_oDefaultTable.Create(this, -2000);
    m_aBlendTables[0].Create(this, -1500);
    m_aBlendTables[1].Create(this, 4000);
    m_aBlendTables[2].Create(this, 5000);
    m_oMode8Table.Create(this, -4500);
    m_aMode9Tables[0].Create(this, -4490);
    m_aMode9Tables[1].Create(this, -4480);
    m_aMode9Tables[2].Create(this, -4470);
    m_oMode6Table.Create(this, -400);
    m_iUnusedD4 = 0;
    Validate();
    TShader::Create();
    m_pNoMaterial = CreateMaterial("no_mat");
    m_pNoMaterial->Create(0);
    m_bNoInstance = TTRUE;
    return TTRUE;
}

void AWorldShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

AWorldMesh *AWorldShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    AWorldMeshHAL *pMesh = new AWorldMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

AWorldMaterial *AWorldShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    AWorldMaterialHAL *pMaterial = new AWorldMaterialHAL();
    pMaterial->m_pShader = this;
    return pMaterial;
}

void AWorldShaderHAL::Flush()
{
}

void AWorldShaderHAL::StartFlush()
{
    fn_8003E74C(0);
    fn_8003E880(1, 0);
    fn_8003E6C0(1);
    fn_8003E6EC(1);
    s_uiDepthFlags = 3;
    fn_8003E718(1, 3, 1);
    fn_8003E66C(1, 4, 5, 0xF);
}

void AWorldShaderHAL::EndFlush()
{
    fn_8003E6C0(1);
    fn_8003E6EC(1);
}

AWorldMaterialHAL::AWorldMaterialHAL()
    : m_pOrderTable(TNULL)
{
    for (TINT i = 0; i < 4; i++) {
        m_auiUnk74[i] = 1;
        m_afOffsetU[i] = 0.0f;
        m_aiStageModes[i] = 1;
        m_aiDepthTest[i] = 1;
    }
    m_aiStageModes[0] = 0;
    m_uiAlphaReference = 0x80;
}

TBOOL AWorldMaterialHAL::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode, 0);
    return AWorldMaterial::Create(a_eBlendMode);
}

void AWorldMaterialHAL::OnDestroy()
{
    SetOrderTable(TNULL, 0);
    TMaterial::OnDestroy();
}

void AWorldMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnk)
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

void AWorldMaterialHAL::SetBlendMode(BLENDMODE a_eBlendMode, TINT a_iStage)
{
    if (a_iStage == 0) {
        switch (a_eBlendMode) {
        case 0:
            SetOrderTable(&static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->m_oDefaultTable, 0);
            break;
        case 8:
            SetOrderTable(&static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->m_oMode8Table, 0);
            break;
        case 9:
            SetBlendOrderTable2();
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
        case 5:
            SetBlendOrderTable();
            break;
        case 10:
            SetBlendOrderTable();
            break;
        case 6:
            SetOrderTable(&static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->m_oMode6Table, 0);
            break;
        }
    } else {
        switch (a_eBlendMode) {
        case 0:
            m_aiStageModes[a_iStage] = 0;
            break;
        case 2:
            m_aiStageModes[a_iStage] = 1;
            break;
        case 3:
            m_aiStageModes[a_iStage] = 2;
            break;
        case 5:
            m_aiStageModes[a_iStage] = 3;
            break;
        }
    }
    AWorldMaterial::SetBlendMode(a_eBlendMode, a_iStage);
}

void AWorldMaterialHAL::SetBlendOrderTable()
{
    if (IsFlag(0x40))
        SetOrderTable(static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->GetOrderTable(1), 0);
    else if (IsFlag(0x80))
        SetOrderTable(static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->GetOrderTable(2), 0);
    else
        SetOrderTable(static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->GetOrderTable(0), 0);
}

void AWorldMaterialHAL::SetBlendOrderTable2()
{
    if (IsFlag(0x40))
        SetOrderTable(static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->GetOrderTable2(1), 0);
    else if (IsFlag(0x80))
        SetOrderTable(static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->GetOrderTable2(2), 0);
    else
        SetOrderTable(static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->GetOrderTable2(0), 0);
}

void AWorldMaterialHAL::PreRender()
{
    static const GXColor s_oColour0 = { 0xFF, 0xFF, 0, 0 };
    static const GXColor s_oColour1 = { 0, 0, 0xFF, 0xFF };

    bool bAlpha = false;
    TINT iMap = 0;
    TINT iStage = 0;
    fn_8003DEC0(3, s_oColour0);
    fn_8003DEC0(2, s_oColour1);
    fn_8003E020(1, 0, 3, 3, 3);
    fn_8003E020(2, 2, 2, 2, 3);
    fn_8003DFD8(0, 0, 0);
    fn_8003DFD8(1, 0, 0);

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
                pTexture->BindToMap(iMap);
                iMap++;
            }

            GXMatrix oMatrix;
            fn_8001F104(&oMatrix, m_afOffsetU[i], m_afOffsetV[i], 0.0f);
            fn_8003EC28(&oMatrix, g_aiTexMatrices[i], 1);
            fn_8003ADCC(g_aiTexCoords[i], 1, 4, g_aiTexMatrices[i], 0, 0x7D);
            fn_8003DFD8(iStage, 0, 0);
            fn_8003E170(iStage, g_aiTexCoords[i], i, 4);

            switch (m_aiStageModes[i]) {
            case 0:
            case 6:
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
            case 5:
                if (bTwoMaps == TTRUE) {
                    GXColor oColour0 = { 0x80, 0x80, 0, 0 };
                    GXColor oColour1 = { 0, 0, 0x80, 0x80 };
                    fn_8003DEC0(3, oColour0);
                    fn_8003DEC0(2, oColour1);
                    fn_8003DFD8(iStage, 0, 1);
                    fn_8003DFD8(iStage + 1, 0, 2);
                    fn_8003DD68(iStage, 15, 8, 6, 15);
                    fn_8003DDF0(iStage, 0, 0, 0, 0, 0);
                    fn_8003E170(iStage, i, i, 4);
                    fn_8003DD68(iStage + 1, 15, 8, 4, 15);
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
                    GXColor oColour = { 0x80, 0x80, 0x80, 0x80 };
                    TINT iColour = i == 0 ? 15 : 0;
                    TINT iAlpha = i == 0 ? 7 : 0;
                    fn_8003DEC0(1, oColour);
                    fn_8003DD68(iStage, 15, 8, 10, iColour);
                    fn_8003DDF0(iStage, 0, 0, 0, 1, 0);
                    fn_8003DDAC(iStage, 7, 4, 5, iAlpha);
                    fn_8003DE58(iStage, 0, 0, 0, 1, 0);
                    iStage++;
                    iNumStages++;
                    fn_8003DD68(iStage, 15, 0, 12, 15);
                    fn_8003DDF0(iStage, 0, 0, 0, 1, 0);
                    fn_8003DDAC(iStage, 7, 0, 1, 7);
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
                    iStage++;
                    iNumStages++;
                    fn_8003DD68(iStage, 15, 8, 4, 0);
                    fn_8003DDF0(iStage, 0, 0, 0, 1, 0);
                    fn_8003DDAC(iStage, 7, 6, 4, 0);
                    fn_8003DE58(iStage, 0, 0, 0, 1, 0);
                    fn_8003E170(iStage, i, i + 1, 4);
                    iStage++;
                    iNumStages++;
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
                fn_8003DDAC(iStage, 7, 7, 7, 0);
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

    fn_8003C930(1);
    if (m_aiStageModes[0] == 6) {
        fn_8003C96C(0, 0, 0, 0, 1, 0, 2);
        fn_8003C96C(2, 0, 0, 1, 1, 0, 2);
    } else {
        fn_8003C96C(0, 0, 1, 1, 1, 0, 2);
        fn_8003C96C(2, 0, 0, 1, 1, 0, 2);
    }
    fn_8003E30C((TUINT8)iNumStages);

    if (m_eFlags & 1)
        fn_8003BAF4(0);
    else if (m_eFlags & 4)
        fn_8003BAF4(2);
    else
        fn_8003BAF4(1);

    if (m_aiDepthTest[0]) {
        SetDepthFlags(3);
    } else {
        ClearDepthFlags(1);
        SetDepthFlags(2);
    }

    fn_8003E74C(0);
    switch (m_eBlendMode) {
    case 0:
        fn_8003E74C(bAlpha == true ? 0 : 1);
        m_uiAlphaReference = 0x80;
        break;
    case 3:
        m_uiAlphaReference = 1;
        ClearDepthFlags(2);
        fn_8003E66C(1, 4, 1, 0xF);
        break;
    case 1:
        m_uiAlphaReference = 1;
        ClearDepthFlags(2);
        fn_8003E66C(1, 4, 5, 0xF);
        break;
    case 10:
        m_uiAlphaReference = 1;
        SetDepthFlags(2);
        fn_8003E66C(1, 4, 5, 0xF);
        break;
    case 2:
        m_uiAlphaReference = 1;
        ClearDepthFlags(2);
        break;
    case 8:
        m_uiAlphaReference = 0x80;
        ClearDepthFlags(2);
        fn_8003E66C(1, 4, 5, 0xF);
        break;
    case 9:
        m_uiAlphaReference = 0;
        ClearDepthFlags(2);
        fn_8003E66C(1, 4, 5, 0xF);
        break;
    case 5:
        m_uiAlphaReference = 0;
        ClearDepthFlags(2);
        break;
    case 6:
        fn_8003BAF4(0);
        m_uiAlphaReference = 1;
        SetDepthFlags(2);
        fn_8003E66C(0, 4, 5, 0xF);
        fn_8003E6C0(0);
        break;
    default:
        fn_8003E0A0(6, 0, 1, 0, 0);
        ClearDepthFlags(2);
        break;
    }
}

void AWorldMaterialHAL::PostRender()
{
}

AWorldMeshHAL::AWorldMeshHAL()
    : m_pData(TNULL)
{
}

TBOOL AWorldMeshHAL::Render()
{
    ClearFlags(8);
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TRenderContext *pContext = pRenderer->GetCurrentContext();
    TRenderPacket *pPacket = m_pMaterial->m_pRegMaterial->AddRenderPacket(this);
    pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);
    pPacket->m_uiSkeletonInstance = (TUINT32)pContext->m_pCurrentSkeletonInstance;
    pPacket->SetAmbientColour(pContext->m_AmbientColor.AsVector3());
    pPacket->SetLightColour(pRenderer->m_LightColour.AsBasisVector3(BASISVECTOR_RIGHT));
    pPacket->SetLightDirection(pRenderer->m_LightDirection.AsBasisVector3(BASISVECTOR_RIGHT));
    pPacket->SetAlpha(pContext->m_fAlphaBlend);
    return TTRUE;
}

void AWorldMeshData::Draw()
{
    fn_8003E96C(m_pDisplayList, m_uiDisplayListSize);
}

void AWorldShaderHAL::Render(void *a_pRenderPacket)
{
    TRenderPacket *pPacket = static_cast<TRenderPacket *>(a_pRenderPacket);
    AWorldMeshData *pData = static_cast<AWorldMeshHAL *>(pPacket->m_pMesh)->m_pData;
    AWorldMaterialHAL *pMaterial = static_cast<AWorldMaterialHAL *>(pPacket->m_pMaterial);
    TUINT8 uiAlpha = pPacket->m_uiAlpha;
    TVector3 vColour = pPacket->m_vAmbientColour;
    GXColor oColour = { (TUINT8)(vColour.x * 255.0f), (TUINT8)(vColour.y * 255.0f), (TUINT8)(vColour.z * 255.0f), uiAlpha };
    fn_8003C848(4, oColour);

    if (s_uiDepthFlags != pMaterial->m_uiDepthFlags) {
        fn_8003E718((TUINT8)pMaterial->IsDepthFlag(1), 3, pMaterial->IsDepthFlag(2));
        s_uiDepthFlags = pMaterial->m_uiDepthFlags;
    }

    TINT iColours;
    if (pData->m_uiHasAlpha & 0x80) {
        iColours = 3;
        fn_8003C96C(2, 0, 0, 1, 1, 0, 2);
        fn_8003E0A0(6, 1, 1, 0, 0);
        fn_8003E66C(1, 4, 5, 0xF);
    } else {
        iColours = 0;
        fn_8003C96C(2, 0, 0, 0, 1, 0, 2);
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
    }

    fn_8003A55C();
    fn_80039CD4(9, pData->m_uiPositionType);
    fn_80039CD4(11, pData->m_uiHasAlpha & 0x7F);
    fn_80039CD4(13, pData->m_uiTexCoordType);
    fn_8003A594(0, 9, 1, 3, pData->m_uiPositionFrac);
    fn_8003A594(0, 11, 0, iColours, 0);
    fn_8003A594(0, 13, 1, 3, 8);
    fn_8003ADBC();
    fn_8003AD78(9, pData->m_pPositions, 6);
    fn_8003AD78(11, pData->m_pColours, 2);
    fn_8003AD78(13, pData->m_pTexCoords, 4);

    TMatrix44 oOffset = TMatrix44::IDENTITY;
    oOffset.SetTranslation3(pData->m_fX, pData->m_fY, pData->m_fZ);
    pPacket->m_oModelViewMatrix = pPacket->m_oModelViewMatrix * oOffset;
    GXMatrix oModelView;
    ConvertMatrixToGX(&oModelView, &pPacket->m_oModelViewMatrix);
    fn_8003EB54(&oModelView, 0);
    fn_8003EBF4(0);
    pData->Draw();
}

void AWorldShaderHAL::ResetUnusedE0()
{
    m_vUnusedE0.Set(0.0f, 0.0f, 0.0f, 1.0f);
}

TBOOL AWorldMeshHAL::Create(AWorldMeshData *a_pData)
{
    Validate();
    m_pData = a_pData;
    fn_80013F34(a_pData->m_pDisplayList, a_pData->m_uiDisplayListSize);
    m_State |= State_Created;
    return TTRUE;
}

void AWorldMeshHAL::OnDestroy()
{
    AWorldMesh::OnDestroy();
}

TOrderTable *AWorldShaderHAL::GetOrderTable(TINT a_iIndex)
{
    return &m_aBlendTables[a_iIndex];
}

TOrderTable *AWorldShaderHAL::GetOrderTable2(TINT a_iIndex)
{
    return &m_aMode9Tables[a_iIndex];
}
