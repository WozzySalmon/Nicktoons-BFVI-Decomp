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
void fn_8003EB54(const GXMatrix *a_pMatrix, TINT a_iType) __asm__("fn_8003EB54");
void fn_8003EBF4(TINT a_iUnk) __asm__("fn_8003EBF4");
void fn_8003BAF4(TINT a_iUnk) __asm__("fn_8003BAF4");
void fn_8003E718(TINT a_i0, TINT a_i1, TINT a_i2) __asm__("fn_8003E718");
void fn_8003A55C() __asm__("fn_8003A55C");
void fn_80039CD4(TINT a_i0, TINT a_i1) __asm__("fn_80039CD4");
void fn_8003A594(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003A594");
void fn_8003E66C(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3) __asm__("fn_8003E66C");
void fn_8003C96C(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TINT a_i6)
    __asm__("fn_8003C96C");
void fn_8003E6C0(TINT a_i0) __asm__("fn_8003E6C0");
void fn_8003C930(TINT a_i0) __asm__("fn_8003C930");
void fn_8003DCDC(TINT a_i0, TINT a_i1) __asm__("fn_8003DCDC");
void fn_8003B04C(TINT a_i0) __asm__("fn_8003B04C");
void fn_8003ADCC(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
    __asm__("fn_8003ADCC");
void fn_8003E170(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3) __asm__("fn_8003E170");
void fn_8003E74C(TINT a_i0) __asm__("fn_8003E74C");
void fn_8003E30C(TINT a_i0) __asm__("fn_8003E30C");
void fn_8003C760(TINT a_i0, GXColor a_oColour) __asm__("fn_8003C760");
void fn_8003C848(TINT a_i0, GXColor a_oColour) __asm__("fn_8003C848");
void fn_8003E0A0(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003E0A0");
void fn_8003DEC0(TINT a_i0, GXColor a_oColour) __asm__("fn_8003DEC0");
void fn_8003E020(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003E020");
void fn_8003DFD8(TINT a_i0, TINT a_i1, TINT a_i2) __asm__("fn_8003DFD8");
void fn_8003DD68(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003DD68");
void fn_8003DDF0(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5) __asm__("fn_8003DDF0");
void fn_8003DDAC(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003DDAC");
void fn_8003DE58(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5) __asm__("fn_8003DE58");
void fn_8003E6EC(TINT a_i0) __asm__("fn_8003E6EC");
void fn_8003E880(TINT a_i0, TINT a_i1) __asm__("fn_8003E880");
void fn_8003E96C(const void *a_pDisplayList, TUINT32 a_uiSize) __asm__("fn_8003E96C");
void fn_8001F104(GXMatrix *a_pOut, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("fn_8001F104");
void fn_8003EC28(const GXMatrix *a_pMatrix, TINT a_i0, TINT a_i1) __asm__("fn_8003EC28");
void fn_8003AD78(TINT a_i0, const void *a_pData, TINT a_i1) __asm__("fn_8003AD78");
void fn_8003ADBC() __asm__("fn_8003ADBC");
void fn_80013F34(void *a_pData, TUINT32 a_uiSize) __asm__("fn_80013F34");
void fn_80013F64(void *a_pData, TUINT32 a_uiSize) __asm__("fn_80013F64");
void fn_8003EBA4(const GXMatrix *a_pMatrix, TINT a_iIndex) __asm__("fn_8003EBA4");
void fn_8001F00C(const GXMatrix *a_pMatrix, GXMatrix *a_pOut) __asm__("fn_8001F00C");
// A light of GX.
struct GXLightObj {
    TUINT32 m_auiData[0x10];
};
void fn_8003C6D8(GXLightObj *a_pLight, GXColor a_oColour) __asm__("fn_8003C6D8");
void fn_8003C6C8(GXLightObj *a_pLight, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("fn_8003C6C8");
void fn_8003C6E4(const GXLightObj *a_pLight, TINT a_iLight) __asm__("fn_8003C6E4");
void fn_8003B8D4(TINT a_i0, TINT a_i1, TINT a_i2) __asm__("fn_8003B8D4");

// The projection (perspective or not) and the parts of the picture drawn to.
struct GXMatrix44 {
    TFLOAT m_af[4][4];
};
void fn_8003EDC4(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight, TFLOAT a_fNear, TFLOAT a_fFar) __asm__("fn_8003EDC4");
void fn_8001F160(GXMatrix44 *a_pOut, TFLOAT a_fTop, TFLOAT a_fBottom, TFLOAT a_fLeft, TFLOAT a_fRight, TFLOAT a_fNear, TFLOAT a_fFar)
    __asm__("fn_8001F160");
void fn_8003E9DC(const GXMatrix44 *a_pMatrix, TINT a_iType) __asm__("fn_8003E9DC");
void fn_8001EFE0(GXMatrix *a_pOut) __asm__("fn_8001EFE0");
void fn_8003EE0C(TINT a_iLeft, TINT a_iTop, TINT a_iWidth, TINT a_iHeight) __asm__("fn_8003EE0C");

#endif
