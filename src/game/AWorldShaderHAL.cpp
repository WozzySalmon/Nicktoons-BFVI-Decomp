// The GameCube version of the world shader, its material and its mesh.
#include <new>
#include "dolphin/gxenum.h"
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderInterface.h"
#include "game/AWorldShaderHAL.h"
#include "game/AWorldMaterialHAL.h"
#include "game/AWorldMeshHAL.h"
#include "game/GXDraw.h"
#include "toshi/TTextureResourceHAL.h"

// GX_TEXMTX0 to GX_TEXMTX7 and GX_TEXCOORD0 to GX_TEXCOORD7.
TINT g_aiTexMatrices[] = { 30, 33, 36, 39, 42, 45, 48, 51 };
TINT g_aiTexCoords[] = { 0, 1, 2, 3, 4, 5, 6, 7 };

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
    m_pNoMaterial->Create(AWorldMaterial::BLENDMODE_DEFAULT);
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
    GXSetZCompLoc(0);
    GXSetDstAlpha(1, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    s_uiDepthFlags = 3;
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
}

void AWorldShaderHAL::EndFlush()
{
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
}

AWorldMaterialHAL::AWorldMaterialHAL()
    : m_pOrderTable(TNULL)
{
    for (TINT i = 0; i < 4; i++) {
        m_auiUnused74[i] = 1;
        m_afOffsetU[i] = 0.0f;
        m_aiStageModes[i] = STAGE_Modulate;
        m_aiDepthTest[i] = 1;
    }
    m_aiStageModes[0] = STAGE_Default;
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

void AWorldMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnused)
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
        case BLENDMODE_DEFAULT:
            SetOrderTable(&static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->m_oDefaultTable, 0);
            break;
        case BLENDMODE_NOZWRITE:
            SetOrderTable(&static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->m_oMode8Table, 0);
            break;
        case BLENDMODE_NOZWRITEALPHA:
            SetBlendOrderTable2();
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
        case BLENDMODE_VERTEXALPHA:
            SetBlendOrderTable();
            break;
        case BLENDMODE_ZPASS:
            SetOrderTable(&static_cast<AWorldShaderHAL *>(AWorldShader::ms_pSingleton)->m_oMode6Table, 0);
            break;
        }
    } else {
        switch (a_eBlendMode) {
        case BLENDMODE_DEFAULT:
            m_aiStageModes[a_iStage] = STAGE_Default;
            break;
        case BLENDMODE_MODULATE:
            m_aiStageModes[a_iStage] = STAGE_Modulate;
            break;
        case BLENDMODE_ADDITIVE:
            m_aiStageModes[a_iStage] = STAGE_Additive;
            break;
        case BLENDMODE_SUBTRACTIVE:
            m_aiStageModes[a_iStage] = STAGE_Subtractive;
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
    GXSetTevColor(GX_TEVREG2, s_oColour0);
    GXSetTevColor(GX_TEVREG1, s_oColour1);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);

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
                pTexture->BindToMap(iMap);
                iMap++;
            }

            GXMatrix oMatrix;
            PSMTXTrans(&oMatrix, m_afOffsetU[i], m_afOffsetV[i], 0.0f);
            GXLoadTexMtxImm(&oMatrix, g_aiTexMatrices[i], GX_MTX2x4);
            GXSetTexCoordGen2(g_aiTexCoords[i], GX_TG_MTX2x4, GX_TG_TEX0, g_aiTexMatrices[i], 0, GX_PTIDENTITY);
            GXSetTevSwapMode(iStage, GX_TEV_SWAP0, GX_TEV_SWAP0);
            GXSetTevOrder(iStage, g_aiTexCoords[i], i, GX_COLOR0A0);

            switch (m_aiStageModes[i]) {
            case STAGE_Default:
            case STAGE_Instanced:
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
            case STAGE_TwoTextures:
                if (bTwoMaps == TTRUE) {
                    GXColor oColour0 = { 0x80, 0x80, 0, 0 };
                    GXColor oColour1 = { 0, 0, 0x80, 0x80 };
                    GXSetTevColor(GX_TEVREG2, oColour0);
                    GXSetTevColor(GX_TEVREG1, oColour1);
                    GXSetTevSwapMode(iStage, GX_TEV_SWAP0, GX_TEV_SWAP1);
                    GXSetTevSwapMode(iStage + 1, GX_TEV_SWAP0, GX_TEV_SWAP2);
                    GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_ZERO);
                    GXSetTevColorOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
                    GXSetTevOrder(iStage, i, i, GX_COLOR0A0);
                    GXSetTevColorIn(iStage + 1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C1, GX_CC_ZERO);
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
                    GXColor oColour = { 0x80, 0x80, 0x80, 0x80 };
                    TINT iColour = i == 0 ? 15 : 0;
                    TINT iAlpha = i == 0 ? 7 : 0;
                    GXSetTevColor(GX_TEVREG0, oColour);
                    GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, iColour);
                    GXSetTevColorOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(iStage, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, iAlpha);
                    GXSetTevAlphaOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    iStage++;
                    iNumStages++;
                    GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_ONE, GX_CC_ZERO);
                    GXSetTevColorOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(iStage, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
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
                    iStage++;
                    iNumStages++;
                    GXSetTevColorIn(iStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C1, GX_CC_CPREV);
                    GXSetTevColorOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(iStage, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_APREV);
                    GXSetTevAlphaOp(iStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevOrder(iStage, i, i + 1, GX_COLOR0A0);
                    iStage++;
                    iNumStages++;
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
                GXSetTevAlphaIn(iStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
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

    GXSetNumChans(1);
    if (m_aiStageModes[0] == STAGE_Instanced) {
        GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_REG, GX_SRC_REG, 1, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_REG, GX_SRC_VTX, 1, GX_DF_NONE, GX_AF_NONE);
    } else {
        GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_REG, GX_SRC_VTX, 1, GX_DF_NONE, GX_AF_NONE);
    }
    GXSetNumTevStages((TUINT8)iNumStages);

    if (m_eFlags & 1)
        GXSetCullMode(GX_CULL_NONE);
    else if (m_eFlags & 4)
        GXSetCullMode(GX_CULL_BACK);
    else
        GXSetCullMode(GX_CULL_FRONT);

    if (m_aiDepthTest[0]) {
        SetDepthFlags(3);
    } else {
        ClearDepthFlags(1);
        SetDepthFlags(2);
    }

    GXSetZCompLoc(0);
    switch (m_eBlendMode) {
    case BLENDMODE_DEFAULT:
        GXSetZCompLoc(bAlpha == true ? 0 : 1);
        m_uiAlphaReference = 0x80;
        break;
    case BLENDMODE_ADDITIVE:
        m_uiAlphaReference = 1;
        ClearDepthFlags(2);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
        break;
    case BLENDMODE_TRANSLUCENT:
        m_uiAlphaReference = 1;
        ClearDepthFlags(2);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        break;
    case BLENDMODE_VERTEXALPHA:
        m_uiAlphaReference = 1;
        SetDepthFlags(2);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        break;
    case BLENDMODE_MODULATE:
        m_uiAlphaReference = 1;
        ClearDepthFlags(2);
        break;
    case BLENDMODE_NOZWRITE:
        m_uiAlphaReference = 0x80;
        ClearDepthFlags(2);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        break;
    case BLENDMODE_NOZWRITEALPHA:
        m_uiAlphaReference = 0;
        ClearDepthFlags(2);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        break;
    case BLENDMODE_SUBTRACTIVE:
        m_uiAlphaReference = 0;
        ClearDepthFlags(2);
        break;
    case BLENDMODE_ZPASS:
        GXSetCullMode(GX_CULL_NONE);
        m_uiAlphaReference = 1;
        SetDepthFlags(2);
        GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        GXSetColorUpdate(0);
        break;
    default:
        GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_OR, GX_NEVER, 0);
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
    GXCallDisplayList(m_pDisplayList, m_uiDisplayListSize);
}

void AWorldShaderHAL::Render(void *a_pRenderPacket)
{
    TRenderPacket *pPacket = static_cast<TRenderPacket *>(a_pRenderPacket);
    AWorldMeshData *pData = static_cast<AWorldMeshHAL *>(pPacket->m_pMesh)->m_pData;
    AWorldMaterialHAL *pMaterial = static_cast<AWorldMaterialHAL *>(pPacket->m_pMaterial);
    TUINT8 uiAlpha = pPacket->m_uiAlpha;
    TVector3 vColour = pPacket->m_vAmbientColour;
    GXColor oColour = { (TUINT8)(vColour.x * 255.0f), (TUINT8)(vColour.y * 255.0f), (TUINT8)(vColour.z * 255.0f), uiAlpha };
    GXSetChanMatColor(GX_COLOR0A0, oColour);

    if (s_uiDepthFlags != pMaterial->m_uiDepthFlags) {
        GXSetZMode((TUINT8)pMaterial->IsDepthFlag(1), GX_LEQUAL, pMaterial->IsDepthFlag(2));
        s_uiDepthFlags = pMaterial->m_uiDepthFlags;
    }

    TINT iColours;
    if (pData->m_uiHasAlpha & 0x80) {
        iColours = 3;
        GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_REG, GX_SRC_VTX, 1, GX_DF_NONE, GX_AF_NONE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    } else {
        iColours = 0;
        GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_REG, GX_SRC_REG, 1, GX_DF_NONE, GX_AF_NONE);
        if (pMaterial->m_eBlendMode == AWorldMaterial::BLENDMODE_DEFAULT) {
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
    }

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, pData->m_uiPositionType);
    GXSetVtxDesc(GX_VA_CLR0, pData->m_uiHasAlpha & 0x7F);
    GXSetVtxDesc(GX_VA_TEX0, pData->m_uiTexCoordType);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, pData->m_uiPositionFrac);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGB, iColours, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
    GXInvalidateVtxCache();
    GXSetArray(GX_VA_POS, pData->m_pPositions, 6);
    GXSetArray(GX_VA_CLR0, pData->m_pColours, 2);
    GXSetArray(GX_VA_TEX0, pData->m_pTexCoords, 4);

    TMatrix44 oOffset = TMatrix44::IDENTITY;
    oOffset.SetTranslation3(pData->m_fX, pData->m_fY, pData->m_fZ);
    pPacket->m_oModelViewMatrix = pPacket->m_oModelViewMatrix * oOffset;
    GXMatrix oModelView;
    ConvertMatrixToGX(&oModelView, &pPacket->m_oModelViewMatrix);
    GXLoadPosMtxImm(&oModelView, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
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
    DCFlushRange(a_pData->m_pDisplayList, a_pData->m_uiDisplayListSize);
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
