// Unit 0x7F185760-0x7F186B9C: a texture's data for GX, and its maker.
#include <new>
#include "dolphin/gxenum.h"
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TUtil.h"
#include "game/GXColor.h"
#include "toshi/TTextureResourceHAL.h"
#include "toshi/TTextureFactoryHAL.h"

// Nintendo's GX library and the data cache functions.
void GXLoadTexObj(void *a_pObj, TINT a_iMap) __asm__("GXLoadTexObj");
void GXLoadTlut(void *a_pObj, TUINT a_uiTlut) __asm__("GXLoadTlut");
void GXInitTexObjCI(void *a_pObj, void *a_pData, TUINT a_uiW, TUINT a_uiH, TUINT a_uiFmt,
                 TUINT a_uiWrapS, TUINT a_ui7C, TINT a_iBit, TUINT a_uiColor) __asm__("GXInitTexObjCI");
void GXSetTevSwapMode(TINT a_iStage, TINT a_iRasSel, TINT a_iTexSel) __asm__("GXSetTevSwapMode");
void GXSetNumTevStages(TINT a_iNumStages) __asm__("GXSetNumTevStages");
void GXInitTexObj(void *a_pObj, void *a_pData, TUINT a_uiW, TUINT a_uiH, TUINT a_uiFmt,
                 TUINT a_uiWrapS, TUINT a_ui7C, TINT a_iBit) __asm__("GXInitTexObj");
void GXInitTlutObj(void *a_pObj, void *a_pData, TUINT a_uiFormat, TUINT a_ui6C) __asm__("GXInitTlutObj");
void GXInitTexObjLOD(void *a_pObj, TUINT a_uiMinFilter, TUINT a_uiMagFilter, TFLOAT a_f8C, TFLOAT a_fMaxLOD,
                 TFLOAT a_fLODBias, TINT a_iBit0, TINT a_iBit1, TUINT a_uiMaxAniso) __asm__("GXInitTexObjLOD");
void GXSetTevColor(TINT a_iId, GXColor a_oColor) __asm__("GXSetTevColor");
void GXSetTevSwapModeTable(TINT a_iTable, TINT a_iRed, TINT a_iGreen, TINT a_iBlue, TINT a_iAlpha) __asm__("GXSetTevSwapModeTable");
void GXSetTevColorIn(TINT a_iStage, TINT a_iA, TINT a_iB, TINT a_iC, TINT a_iD) __asm__("GXSetTevColorIn");
void GXSetTevColorOp(TINT a_iStage, TINT a_iOp, TINT a_iBias, TINT a_iScale, TINT a_iClamp, TINT a_iOutReg) __asm__("GXSetTevColorOp");
void GXSetTevOrder(TINT a_iStage, TINT a_iCoord, TINT a_iMap, TINT a_iColor) __asm__("GXSetTevOrder");
void GXSetTevAlphaIn(TINT a_iStage, TINT a_iA, TINT a_iB, TINT a_iC, TINT a_iD) __asm__("GXSetTevAlphaIn");
void GXSetTevAlphaOp(TINT a_iStage, TINT a_iOp, TINT a_iBias, TINT a_iScale, TINT a_iClamp, TINT a_iOutReg) __asm__("GXSetTevAlphaOp");
void DCFlushRange(void *a_pData, TUINT a_uiSize) __asm__("DCFlushRange");
void DCInvalidateRange(void *a_pData, TUINT a_uiSize) __asm__("DCInvalidateRange");

TTextureFactoryHAL *g_pTextureFactory = TNULL;

TTextureResourceHAL::~TTextureResourceHAL()
{
    if (!(m_uiFlags & FLAG_ForeignData)) {
        if (m_pData)
            TFree(m_pData);
        if (m_pPalette1)
            TFree(m_pPalette1);
        if (m_pPalette2)
            TFree(m_pPalette2);
    }
}

void TTextureResourceHAL::Delete()
{
    delete this;
}

void TTextureResourceHAL::SetWrap(TUINT a_uiWrapS, TUINT a_uiWrapT)
{
    m_uiWrapS = a_uiWrapS;
    m_uiWrapT = a_uiWrapT;
    InitTexObjects();
}

void TTextureResourceHAL::SetFilter(TUINT a_uiMagFilter, TUINT a_uiMinFilter)
{
    m_uiMagFilter = a_uiMagFilter;
    m_uiMinFilter = a_uiMinFilter;
    InitTexObjects();
}

TTextureResourceHAL::TTextureResourceHAL(TUINT a_uiFormat, TUINT a_uiPaletteFormat, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiFlags,
                             TUINT a_uiNumMipLevels, void *a_pData, void *a_pPalette1, void *a_pPalette2)
{
    m_iPaletteFormat = a_uiPaletteFormat;
    m_pData = TNULL;
    m_uiTlut = 0;
    m_pPalette1 = TNULL;
    m_pPalette2 = TNULL;
    m_uiPaletteEntries = 0;
    m_iFormat = a_uiFormat;
    m_uiWrapS = GX_REPEAT;
    m_uiWrapT = GX_REPEAT;
    m_uiMaxAniso = 0;
    if ((TUINT)(a_uiFormat - GX_TF_C4) <= 2U)
        a_uiFlags |= FLAG_Indexed;
    if (a_uiNumMipLevels != 0 && a_uiFormat != GX_TF_CMPR)
        a_uiFlags |= FLAG_Mipmaps;
    m_uiFlags = a_uiFlags | FLAG_Unlocked;
    m_auiSize98[0] = (TUINT16)a_uiWidth;
    m_auiSize98[1] = (TUINT16)a_uiHeight;
    m_uiNumMipLevels = a_uiNumMipLevels;
    m_uiMagFilter = GX_LINEAR;
    m_uiMinFilter = a_uiNumMipLevels != 0 ? GX_LIN_MIP_NEAR : GX_LINEAR;
    m_fMinLOD = 0.0f;
    m_fMaxLOD = (TFLOAT)(a_uiNumMipLevels + 1);
    m_fLODBias = 0.0f;
    if (a_uiFlags & FLAG_Clamp) {
        m_uiWrapS = GX_CLAMP;
        m_uiWrapT = GX_CLAMP;
    }

    TUINT uiBytes = GetBitsPerTexel(a_uiFormat);
    TUINT uiW = a_uiWidth, uiH = a_uiHeight;
    AlignToTile(&uiW, &uiH, uiBytes);
    TUINT uiSize = (uiW * uiH * uiBytes) >> 3;
    {
        TUINT16 uiMipW = m_auiSize98[0];
        TUINT16 uiMipH = m_auiSize98[1];
        for (TUINT i = 0; i < a_uiNumMipLevels; i++) {
            uiSize = (uiSize + 0x1f) & ~0x1f;
            uiMipW >>= 1;
            uiMipH >>= 1;
            uiMipW = TMath::Max(uiMipW, (TUINT16)1);
            uiMipH = TMath::Max(uiMipH, (TUINT16)1);
            uiW = uiMipW;
            uiH = uiMipH;
            AlignToTile(&uiW, &uiH, uiBytes);
            uiSize += (uiW * uiH * uiBytes) >> 3;
        }
    }
    m_uiSize = uiSize;
    if (a_pData == TNULL) {
        m_pData = (TUINT8 *)TMemalign(0x20, uiSize, TNULL);
    } else {
        m_pData = (TUINT8 *)a_pData;
        m_uiFlags |= FLAG_ForeignData;
        if (m_uiFlags & FLAG_Indexed) {
            m_pPalette1 = a_pPalette1;
            m_pPalette2 = a_pPalette2;
            switch ((TINT)m_iFormat) {
                case GX_TF_C4: m_uiPaletteEntries = 0x10; break;
                case GX_TF_C8: m_uiPaletteEntries = 0x100; break;
                case GX_TF_C14X2: m_uiPaletteEntries = 0x4000; break;
            }
        }
        DCFlushRange(m_pData, m_uiSize);
    }
    InitTexObjects();
    if (m_iFormat == GX_TF_RGB5A3 || m_iFormat == GX_TF_RGBA8 || m_iFormat == GX_TF_CMPR ||
        (m_iPaletteFormat == GX_TL_RGB5A3 && (TUINT)(m_iFormat - GX_TF_C4) <= 2))
        m_uiFlags |= FLAG_Alpha;
}

void TTextureResourceHAL::InitTexObjects()
{
    TUINT32 uiFlags = m_uiFlags;
    if (!(uiFlags & FLAG_Indexed)) {
        GXInitTexObj(this, m_pData, m_auiSize98[0], m_auiSize98[1], m_iFormat, m_uiWrapS,
                    m_uiWrapT, (uiFlags >> 28) & 1);
    } else if (uiFlags & FLAG_TwoMaps) {
        GXInitTlutObj(m_aObj48, m_pPalette1, GX_TL_IA8, m_uiPaletteEntries);
        GXInitTlutObj(m_aObj54, m_pPalette2, GX_TL_IA8, m_uiPaletteEntries);
        GXInitTexObjCI(this, m_pData, m_auiSize98[0], m_auiSize98[1], GX_TF_C8, m_uiWrapS, m_uiWrapT,
                    0, GX_TLUT0);
        GXInitTexObjCI(m_aObj20, m_pData, m_auiSize98[0], m_auiSize98[1], GX_TF_C8, m_uiWrapS, m_uiWrapT,
                    0, GX_TLUT1);
    } else {
        GXInitTexObjCI(this, m_pData, m_auiSize98[0], m_auiSize98[1], m_iFormat, m_uiWrapS,
                    m_uiWrapT, (uiFlags >> 28) & 1, m_uiTlut);
        GXInitTlutObj(m_aObj48, m_pPalette1, m_iPaletteFormat, m_uiPaletteEntries);
    }
    TUINT32 uiFlags2 = m_uiFlags;
    GXInitTexObjLOD(this, m_uiMinFilter, m_uiMagFilter, m_fMinLOD, m_fMaxLOD, m_fLODBias, uiFlags2 & 1,
                (uiFlags2 >> 1) & 1, m_uiMaxAniso);
}

TUINT TTextureResourceHAL::GetBitsPerTexel(TINT a_iFormat) const
{
    switch (a_iFormat) {
        case GX_TF_I4: case GX_TF_C4: case GX_TF_CMPR: return 4;
        case GX_TF_I8: case GX_TF_IA4: case GX_TF_C8: case GX_TF_Z8: return 8;
        case GX_TF_IA8: case GX_TF_RGB565: case GX_TF_RGB5A3: case GX_TF_C14X2: case GX_TF_Z16: return 16;
        case GX_TF_RGBA8: case GX_TF_Z24X8: return 32;
        default: return 0;
    }
}

void TTextureResourceHAL::AlignToTile(TUINT *a_pW, TUINT *a_pH, TUINT a_uiType)
{
    switch (a_uiType) {
        case 16:
        case 32:
            *a_pW = (*a_pW + 3) & ~3;
            *a_pH = (*a_pH + 3) & ~3;
            break;
        case 8:
            *a_pW = (*a_pW + 7) & ~7;
            *a_pH = (*a_pH + 3) & ~3;
            break;
        case 4:
            *a_pW = (*a_pW + 7) & ~7;
            *a_pH = (*a_pH + 7) & ~7;
            break;
    }
}

TINT TTextureResourceHAL::Bind(TINT a_iMap, TINT a_iDualMode)
{
    TINT iResult = 1;
    GXSetNumTevStages(1);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    TUINT32 uiFlags = m_uiFlags;
    if (uiFlags & FLAG_Indexed) {
        if (uiFlags & FLAG_TwoMaps) {
            GXLoadTlut(m_aObj48, m_uiTlut);
            GXLoadTlut(m_aObj54, GX_TLUT1);
        } else {
            GXLoadTlut(m_aObj48, m_uiTlut);
        }
    }
    if (m_uiFlags & FLAG_TwoMaps) {
        GXLoadTexObj(this, a_iMap);
        iResult = 2;
        GXLoadTexObj(m_aObj20, GX_TEXMAP1);
        SetupDualStages(a_iDualMode);
    } else {
        GXLoadTexObj(this, a_iMap);
    }
    return iResult;
}

void TTextureResourceHAL::BindDual(TINT a_iMap)
{
    if ((TINT8)a_iMap != (TINT)m_uiTlut) {
        m_uiTlut = (TINT8)a_iMap;
        GXInitTexObjCI(this, m_pData, m_auiSize98[0], m_auiSize98[1], GX_TF_C8, m_uiWrapS, m_uiWrapT, 0,
                    (TINT8)a_iMap);
        GXInitTexObjCI(m_aObj20, m_pData, m_auiSize98[0], m_auiSize98[1], GX_TF_C8, m_uiWrapS, m_uiWrapT, 0,
                    m_uiTlut + 1);
    }
    GXLoadTlut(m_aObj48, m_uiTlut);
    GXLoadTlut(m_aObj54, m_uiTlut + 1);
    GXLoadTexObj(this, a_iMap);
    GXLoadTexObj(m_aObj20, a_iMap + 1);
}

void TTextureResourceHAL::BindToMap(TINT a_iMap)
{
    if (m_uiFlags & FLAG_Indexed)
        GXLoadTlut(m_aObj48, m_uiTlut);
    GXLoadTexObj(this, a_iMap);
}

void TTextureResourceHAL::SetupDualStages(TUINT a_uiMode)
{
    GXColor aColor0 = { 0xFF, 0xFF, 0, 0 };
    GXColor aColor1 = { 0, 0, 0xFF, 0xFF };
    GXSetTevColor(GX_TEVREG2, aColor0);
    GXSetTevColor(GX_TEVREG1, aColor1);
    GXSetNumTevStages(2);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP2);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C1, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
    if (a_uiMode == 0) {
        GXSetNumTevStages(3);
        GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_RASC, GX_CC_CPREV, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_RASA, GX_CA_APREV, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    }
}

void TTextureResourceHAL::GenerateMipmaps()
{
    TUINT16 uiW = m_auiSize98[0];
    TUINT16 uiH = m_auiSize98[1];
    TINT uiBytes = (TINT)GetBitsPerTexel(m_iFormat);
    TUINT32 uiSrc = (TUINT32)m_pData;
    TUINT32 uiDst = uiSrc + ((((TINT)(m_auiSize98[0] * m_auiSize98[1] * uiBytes) >> 3) + 0x1F) & ~0x1F);
    TINT uiLevel = 0;

    while (uiLevel < (TINT)m_uiNumMipLevels) {
        uiW >>= 1;
        uiH >>= 1;
        TINT uiDstPos = 0;
        TINT uiY = 0;
        while (uiY < m_auiSize98[1]) {
            TINT uiX = 0;
            while (uiX < m_auiSize98[0]) {
                TINT uiSrcPos = uiX + uiY * m_auiSize98[0];
                switch (uiBytes) {
                    case 32:
                        *(TUINT32 *)(uiDst + uiDstPos * 4) = *(TUINT32 *)(uiSrc + uiSrcPos * 4);
                        break;
                    case 16:
                        *(TUINT16 *)(uiDst + uiDstPos * 2) = *(TUINT16 *)(uiSrc + uiSrcPos * 2);
                        break;
                    case 8:
                        *(TUINT8 *)(uiDst + uiDstPos) = *(TUINT8 *)(uiSrc + uiSrcPos);
                        break;
                    case 4: {
                        TINT uiSrcPos2 = (uiX >> 1) + (uiY >> 1) * m_auiSize98[0];
                        if (uiDstPos & 1)
                            *(TUINT8 *)(uiDst + (uiDstPos >> 1)) =
                                (TUINT8)(*(TUINT8 *)(uiDst + (uiDstPos >> 1)) |
                                         ((*(TUINT8 *)(uiSrc + uiSrcPos2) & 0xF) << 4));
                        else
                            *(TUINT8 *)(uiDst + (uiDstPos >> 1)) =
                                (TUINT8)(*(TUINT8 *)(uiSrc + uiSrcPos2) & 0xF);
                        break;
                    }
                }
                uiDstPos++;
                uiX += 1 << (uiLevel + 1);
            }
            uiY += 1 << (uiLevel + 1);
        }
        uiLevel++;
        uiDst += ((((TINT)(uiW * uiH * uiBytes) >> 3) + 0x1F) & ~0x1F);
    }
}

void TTextureResourceHAL::TileData()
{
    switch ((TINT)m_iFormat) {
        case GX_TF_I4:
        case GX_TF_C4:
        case GX_TF_CMPR:
            Tile4Bit();
            break;
        case GX_TF_I8:
        case GX_TF_IA4:
        case GX_TF_C8:
        case GX_TF_Z8:
            Tile8Bit();
            break;
        case GX_TF_IA8:
        case GX_TF_RGB565:
        case GX_TF_RGB5A3:
        case GX_TF_C14X2:
        case GX_TF_Z16:
            Tile16Bit();
            break;
        case GX_TF_RGBA8:
        case GX_TF_Z24X8:
            Tile32Bit();
            break;
    }
}

void TTextureResourceHAL::Tile4Bit()
{
    TUINT8 aLocal[0x800];
    TUINT8 *pSrcBase = m_pData;
    TUINT8 *pDst = pSrcBase;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (TINT iLevel = 0; iLevel < (TINT)m_uiNumMipLevels + 1; iLevel++) {
        for (TUINT uiRow = 0; uiRow < uiH; uiRow += 8) {
            TUtil::MemCopy(aLocal, pSrcBase + ((uiW * uiRow) >> 1), (uiW * 8) >> 1);
            for (TUINT uiX = 0; uiX < uiW; uiX += 8) {
                TUINT8 *pSrc = (TUINT8 *)((uiX >> 1) + (TUINT)aLocal);
                for (TUINT i = 0; i < 8; i++) {
                    pDst[0] = pSrc[0];
                    pDst[1] = pSrc[1];
                    pDst[2] = pSrc[2];
                    pDst[3] = pSrc[3];
                    pSrc += (TUINT16)(uiW >> 1);
                    pDst += 4;
                }
            }
        }
        pDst = (TUINT8 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
        pSrcBase = pDst;
    }
}

void TTextureResourceHAL::Tile8Bit()
{
    TUINT8 aLocal[0x2000];
    TUINT8 *pSrc = m_pData;
    TUINT8 *pDst = pSrc;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (TINT iLevel = 0; iLevel < (TINT)m_uiNumMipLevels + 1; iLevel++) {
        for (TUINT uiRow = 0; uiRow < uiH; uiRow += 4) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow, uiW * 4);
            for (TUINT uiX = 0; uiX < uiW; uiX += 8) {
                for (TINT i = 0; i < 4; i++) {
                    TUINT8 *pLine = &aLocal[i * uiW + uiX];
                    pDst[0] = pLine[0];
                    pDst[1] = pLine[1];
                    pDst[2] = pLine[2];
                    pDst[3] = pLine[3];
                    pDst[4] = pLine[4];
                    pDst[5] = pLine[5];
                    pDst[6] = pLine[6];
                    pDst[7] = pLine[7];
                    pDst += 8;
                }
            }
        }
        pDst = (TUINT8 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
        pSrc = pDst;
    }
}

void TTextureResourceHAL::Tile16Bit()
{
    TINT iLevel;
    TUINT uiRow;
    TUINT uiX;
    TINT i;
    TUINT16 aLocal[0x1000];
    TUINT8 *pSrc = m_pData;
    TUINT16 *pDst = (TUINT16 *)pSrc;
    TUINT16 *pLine;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (iLevel = 0; iLevel < (TINT)m_uiNumMipLevels + 1; iLevel++) {
        for (uiRow = 0; uiRow < uiH; uiRow += 4) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow * 2, uiW * 8);
            for (uiX = 0; uiX < uiW; uiX += 4) {
                for (i = 0; i < 4; i++) {
                    pLine = &aLocal[i * uiW + uiX];
                    pDst[0] = pLine[0];
                    pDst[1] = pLine[1];
                    pDst[2] = pLine[2];
                    pDst[3] = pLine[3];
                    pDst += 4;
                }
            }
        }
        pDst = (TUINT16 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
        pSrc = (TUINT8 *)pDst;
    }
}

void TTextureResourceHAL::Tile32Bit()
{
    TUINT16 aLocal[0x2000];
    TUINT8 *pSrc = m_pData;
    TUINT16 *pDst = (TUINT16 *)pSrc;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (TINT iLevel = 0; iLevel < (TINT)m_uiNumMipLevels + 1; iLevel++) {
        for (TUINT uiRow = 0; uiRow < uiH; uiRow += 4) {
            TUtil::MemCopy(aLocal, pSrc + uiW * uiRow * 4, uiW * 0x10);
            for (TUINT uiX = 0; uiX < uiW; uiX += 4) {
                TUINT16 *pLine = (TUINT16 *)((uiX << 2) + (TUINT)aLocal);
                for (TINT i = 0; i < 4; i++) {
                    pDst[0] = pLine[0];
                    pDst[1] = pLine[2];
                    pDst[2] = pLine[4];
                    pDst[3] = pLine[6];
                    pDst[0x10] = pLine[1];
                    pDst[0x11] = pLine[3];
                    pDst[0x12] = pLine[5];
                    pDst[0x13] = pLine[7];
                    pLine += uiW * 2;
                    pDst += 4;
                }
                pDst += 0x10;
            }
        }
        pDst = (TUINT16 *)(((TUINT)pDst + 0x1F) & ~0x1F);
        uiH >>= 1;
        uiW >>= 1;
        pSrc = (TUINT8 *)pDst;
    }
}


void *TTextureResourceHAL::Lock()
{
    DCInvalidateRange(m_pData, m_uiSize);
    m_uiFlags = (m_uiFlags | FLAG_Locked) & ~FLAG_Unlocked;
    return m_pData;
}

void TTextureResourceHAL::Unlock()
{
    m_uiFlags = (m_uiFlags & ~FLAG_Locked) | FLAG_Unlocked;
    if (m_uiFlags & FLAG_MakeMipmaps)
        GenerateMipmaps();
    if (!(m_uiFlags & FLAG_Tiled))
        TileData();
    DCFlushRange(m_pData, m_uiSize);
}

TTextureFactoryHAL::TTextureFactoryHAL()
{
    g_pTextureFactory = this;
    m_pWhite = CreateTexture(4, 1, 8, 8, 0, 0, TNULL, TNULL, TNULL);
    m_pChecker = CreateTexture(4, 1, 8, 8, 0, 0, TNULL, TNULL, TNULL);
    TUINT16 *p0 = (TUINT16 *)m_pWhite->Lock();
    TUINT16 *p1 = (TUINT16 *)m_pChecker->Lock();
    TUINT16 uiColor0 = 0xFFFF;
    TUINT16 uiColor1 = 0xF81F;
    TUINT16 uiColor2 = 0x4008;
    for (TINT i = 0; i < 8; i++) {
        for (TUINT j = 0; j < 8; j++) {
            *p0 = uiColor0;
            if ((i & 1) != (j & 1))
                *p1 = uiColor1;
            else
                *p1 = uiColor2;
            p0++;
            p1++;
        }
    }
    m_pWhite->Unlock();
    m_pChecker->Unlock();
    m_pChecker->SetFilter(GX_NEAR, GX_NEAR);
    m_pWhite->SetFilter(GX_NEAR, GX_NEAR);
}

TTextureFactoryHAL::~TTextureFactoryHAL()
{
    g_pTextureFactory = TNULL;
}

TTextureResourceHAL *TTextureFactoryHAL::CreateTexture(TUINT a_uiFormat, TUINT a_uiPaletteFormat, TUINT a_uiWidth, TUINT a_uiHeight,
                                        TUINT a_uiFlags, TUINT a_uiNumMipLevels, void *a_pData, void *a_pPalette1,
                                        void *a_pPalette2)
{
    return new TTextureResourceHAL(a_uiFormat, a_uiPaletteFormat, a_uiWidth, a_uiHeight, a_uiFlags, a_uiNumMipLevels, a_pData, a_pPalette1, a_pPalette2);
}
