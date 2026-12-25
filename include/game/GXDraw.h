#ifndef GAME_GXDRAW_H
#define GAME_GXDRAW_H

#include "toshi/TMatrix44.h"
#include "game/GXColor.h"

// What the drawing code needs of Nintendo's GX library: writing vertices to
// the graphics FIFO, and the functions of main.dol it calls (they keep their
// address names).
//
// The FIFO is a hardware register at 0xCC008000: every write to it counts, so it
// is volatile. The game reaches it through a symbol, not a constant address: only
// then does GCC know that a write to it can't change the stack, which decides the
// order of the instructions in TViewport::BeginSKU (found in Nicktoons Unite!).
// Nintendo's headers call it GXWGFifo and leave the address to the linker; `.set`
// gives it to the assembler, so that our objects hold the plain address like the
// original's. Its length is left open because ProDG reaches objects of up to 8
// bytes through r13.
union GXFIFOData {
    TFLOAT m_fValue;
    TUINT32 m_uiValue;
    TUINT16 m_usValue;
};

asm(".set GXWGFifo, 0xCC008000");
extern volatile GXFIFOData GXWGFifo[];

struct GXMatrix {
    TFLOAT m_af[3][4];
};

static inline void GXPosition3f32(const TFLOAT a_fX, const TFLOAT a_fY, const TFLOAT a_fZ)
{
    GXWGFifo[0].m_fValue = a_fX;
    GXWGFifo[0].m_fValue = a_fY;
    GXWGFifo[0].m_fValue = a_fZ;
}

static inline void GXColor1u32(const TUINT32 a_uiColour)
{
    GXWGFifo[0].m_uiValue = a_uiColour;
}

static inline void GXTexCoord2f32(const TFLOAT a_fS, const TFLOAT a_fT)
{
    GXWGFifo[0].m_fValue = a_fS;
    GXWGFifo[0].m_fValue = a_fT;
}

void ConvertMatrixToGX(GXMatrix *a_pOut, const TMatrix44 *a_pMatrix) ;
void GXLoadPosMtxImm(const GXMatrix *a_pMatrix, TINT a_iType) __asm__("GXLoadPosMtxImm");
void GXSetCurrentMtx(TINT a_iId) __asm__("GXSetCurrentMtx");
void GXSetCullMode(TINT a_iMode) __asm__("GXSetCullMode");
void GXSetZMode(TINT a_iCompareEnable, TINT a_iFunc, TINT a_iUpdateEnable) __asm__("GXSetZMode");
void GXClearVtxDesc() __asm__("GXClearVtxDesc");
void GXSetVtxDesc(TINT a_iAttr, TINT a_iType) __asm__("GXSetVtxDesc");
void GXSetVtxAttrFmt(TINT a_iVtxFmt, TINT a_iAttr, TINT a_iCount, TINT a_iType, TINT a_iFrac) __asm__("GXSetVtxAttrFmt");
void GXSetBlendMode(TINT a_iType, TINT a_iSrcFactor, TINT a_iDstFactor, TINT a_iOp) __asm__("GXSetBlendMode");
void GXSetChanCtrl(TINT a_iChannel, TINT a_iEnable, TINT a_iAmbSrc, TINT a_iMatSrc, TINT a_iLightMask, TINT a_iDiffuseFn, TINT a_iAttnFn)
    __asm__("GXSetChanCtrl");
void GXSetColorUpdate(TINT a_iEnable) __asm__("GXSetColorUpdate");
void GXSetNumChans(TINT a_iNumChannels) __asm__("GXSetNumChans");
void GXSetTevOp(TINT a_iStage, TINT a_iMode) __asm__("GXSetTevOp");
void GXSetNumTexGens(TINT a_iNumTexGens) __asm__("GXSetNumTexGens");
void GXSetTexCoordGen2(TINT a_iDstCoord, TINT a_iFunc, TINT a_iSrcParam, TINT a_iMtx, TINT a_iNormalize, TINT a_iPostMtx)
    __asm__("GXSetTexCoordGen2");
void GXSetTevOrder(TINT a_iStage, TINT a_iCoord, TINT a_iMap, TINT a_iColor) __asm__("GXSetTevOrder");
void GXSetZCompLoc(TINT a_iBeforeTex) __asm__("GXSetZCompLoc");
void GXSetNumTevStages(TINT a_iNumStages) __asm__("GXSetNumTevStages");
void GXSetChanAmbColor(TINT a_iChannel, GXColor a_oColour) __asm__("GXSetChanAmbColor");
void GXSetChanMatColor(TINT a_iChannel, GXColor a_oColour) __asm__("GXSetChanMatColor");
void GXSetAlphaCompare(TINT a_iComp0, TINT a_iRef0, TINT a_iOp, TINT a_iComp1, TINT a_iRef1) __asm__("GXSetAlphaCompare");
void GXSetTevColor(TINT a_iId, GXColor a_oColour) __asm__("GXSetTevColor");
void GXSetTevSwapModeTable(TINT a_iTable, TINT a_iRed, TINT a_iGreen, TINT a_iBlue, TINT a_iAlpha) __asm__("GXSetTevSwapModeTable");
void GXSetTevSwapMode(TINT a_iStage, TINT a_iRasSel, TINT a_iTexSel) __asm__("GXSetTevSwapMode");
void GXSetTevColorIn(TINT a_iStage, TINT a_iA, TINT a_iB, TINT a_iC, TINT a_iD) __asm__("GXSetTevColorIn");
void GXSetTevColorOp(TINT a_iStage, TINT a_iOp, TINT a_iBias, TINT a_iScale, TINT a_iClamp, TINT a_iOutReg) __asm__("GXSetTevColorOp");
void GXSetTevAlphaIn(TINT a_iStage, TINT a_iA, TINT a_iB, TINT a_iC, TINT a_iD) __asm__("GXSetTevAlphaIn");
void GXSetTevAlphaOp(TINT a_iStage, TINT a_iOp, TINT a_iBias, TINT a_iScale, TINT a_iClamp, TINT a_iOutReg) __asm__("GXSetTevAlphaOp");
void GXSetAlphaUpdate(TINT a_iEnable) __asm__("GXSetAlphaUpdate");
void GXSetDstAlpha(TINT a_iEnable, TINT a_iAlpha) __asm__("GXSetDstAlpha");
void GXCallDisplayList(const void *a_pDisplayList, TUINT32 a_uiSize) __asm__("GXCallDisplayList");
void PSMTXTrans(GXMatrix *a_pOut, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("PSMTXTrans");
void GXLoadTexMtxImm(const GXMatrix *a_pMatrix, TINT a_iId, TINT a_iType) __asm__("GXLoadTexMtxImm");
void GXSetArray(TINT a_iAttr, const void *a_pData, TINT a_iStride) __asm__("GXSetArray");
void GXInvalidateVtxCache() __asm__("GXInvalidateVtxCache");
void DCFlushRange(void *a_pData, TUINT32 a_uiSize) __asm__("DCFlushRange");
void DCStoreRange(void *a_pData, TUINT32 a_uiSize) __asm__("DCStoreRange");
void GXLoadNrmMtxImm(const GXMatrix *a_pMatrix, TINT a_iIndex) __asm__("GXLoadNrmMtxImm");
void PSMTXInverse(const GXMatrix *a_pMatrix, GXMatrix *a_pOut) __asm__("PSMTXInverse");
// A light of GX.
struct GXLightObj {
    TUINT32 m_auiData[0x10];
};
void GXInitLightColor(GXLightObj *a_pLight, GXColor a_oColour) __asm__("GXInitLightColor");
void GXInitLightPos(GXLightObj *a_pLight, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("GXInitLightPos");
void GXLoadLightObjImm(const GXLightObj *a_pLight, TINT a_iLight) __asm__("GXLoadLightObjImm");
void GXBegin(TINT a_iType, TINT a_iVtxFmt, TINT a_iNumVertices) __asm__("GXBegin");

// The projection (perspective or not) and the parts of the picture drawn to.
struct GXMatrix44 {
    TFLOAT m_af[4][4];
};
void GXSetViewport(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight, TFLOAT a_fNear, TFLOAT a_fFar) __asm__("GXSetViewport");
void C_MTXOrtho(GXMatrix44 *a_pOut, TFLOAT a_fTop, TFLOAT a_fBottom, TFLOAT a_fLeft, TFLOAT a_fRight, TFLOAT a_fNear, TFLOAT a_fFar)
    __asm__("C_MTXOrtho");
void GXSetProjection(const GXMatrix44 *a_pMatrix, TINT a_iType) __asm__("GXSetProjection");
void PSMTXIdentity(GXMatrix *a_pOut) __asm__("PSMTXIdentity");
void GXSetScissor(TINT a_iLeft, TINT a_iTop, TINT a_iWidth, TINT a_iHeight) __asm__("GXSetScissor");

#endif
