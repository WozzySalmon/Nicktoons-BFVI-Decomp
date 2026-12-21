// Stub written by tools/gen_class_stubs.py: only the registration of
// class TVertexFactoryResource: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TVertexPoolResource.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TUtil.h"

struct GXColor {
    TUINT8 r, g, b, a;
};

void fn_8003D238(void *a_pObj, TINT a_iUnk) __asm__("fn_8003D238");
void fn_8003D2C4(void *a_pObj, TUINT a_uiUnk) __asm__("fn_8003D2C4");
void fn_8003CEF0(void *a_pObj, void *a_pData, TUINT a_uiW, TUINT a_uiH, TUINT a_uiFmt,
                 TUINT a_ui78, TUINT a_ui7C, TINT a_iBit, TUINT a_uiColor) __asm__("fn_8003CEF0");
void fn_8003DFD8(TINT a_i0, TINT a_i1, TINT a_i2) __asm__("fn_8003DFD8");
void fn_8003E30C(TINT a_i0) __asm__("fn_8003E30C");
void fn_8003CCA4(void *a_pObj, void *a_pData, TUINT a_uiW, TUINT a_uiH, TUINT a_uiFmt,
                 TUINT a_ui78, TUINT a_ui7C, TINT a_iBit) __asm__("fn_8003CCA4");
void fn_8003D28C(void *a_pObj, void *a_pData, TUINT a_ui74, TUINT a_ui6C) __asm__("fn_8003D28C");
void fn_8003CF38(void *a_pObj, TUINT a_ui88, TUINT a_ui84, TFLOAT a_f8C, TFLOAT a_f90,
                 TFLOAT a_f94, TINT a_iBit0, TINT a_iBit1, TUINT a_ui80) __asm__("fn_8003CF38");
void fn_8003DEC0(TINT a_i0, GXColor a_oColor) __asm__("fn_8003DEC0");
void fn_8003E020(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003E020");
void fn_8003DD68(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003DD68");
void fn_8003DDF0(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5) __asm__("fn_8003DDF0");
void fn_8003E170(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3) __asm__("fn_8003E170");
void fn_8003DDAC(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003DDAC");
void fn_8003DE58(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5) __asm__("fn_8003DE58");
void fn_80013F34(void *a_pData, TUINT a_uiSize) __asm__("fn_80013F34");
void fn_80013F08(void *a_pData, TUINT a_uiSize) __asm__("fn_80013F08");
void *TMemalign(TUINT a_uiAlignment, TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock = TNULL) __asm__("fn_7F176B0C");

class TUnk7F1869B0;
extern TUnk7F1869B0 *lbl_80135748 __asm__("lbl_80135748");

// A texture-like 0xA4-byte object, as the GameCube renderer's dither tables use.
class TUnk7F18585C {
public:
    TUnk7F18585C(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4,
                 TUINT a_ui5, void *a_pData, void *a_pUnk0, void *a_pUnk1)
        __asm__("fn_7F18585C");

    TUINT Unk7F185CBC(TINT a_iFormat) const;
    void Unk7F185D64(TUINT *a_pW, TUINT *a_pH, TUINT a_uiType);
    TINT Unk7F185DE8(TINT a_iUnk0, TINT a_iUnk1);
    void Unk7F185EC8(TINT a_iUnk0);
    void Unk7F185F90(TINT a_iUnk0);
    void Unk7F185FE0(TUINT a_ui0) __asm__("fn_7F185FE0");
    void Unk7F1863CC();
    void Unk7F186488();
    void Unk7F18659C();
    void Unk7F1866C0();
    void Unk7F1867D0() __asm__("fn_7F1867D0");

    void Unk7F185B6C() __asm__("fn_7F185B6C");
    void Unk7F185830(TUINT a_ui0, TUINT a_ui1) __asm__("fn_7F185830");
    void Unk7F1861FC() __asm__("fn_7F1861FC");
    void *Unk7F186904() __asm__("fn_7F186904");
    void Unk7F18694C() __asm__("fn_7F18694C");

    TUINT8 m_aObj00[0x20]; // 0x0
    TUINT8 m_aObj20[0x20]; // 0x20
    TUINT8 *m_pData;       // 0x40
    TUINT32 m_uiFlags;     // 0x44
    TUINT8 m_aObj48[0x0C]; // 0x48
    TUINT8 m_aObj54[0x0C]; // 0x54
    TUINT32 m_uiUnk60;     // 0x60
    void *m_pUnk64;        // 0x64
    void *m_pUnk68;        // 0x68
    TUINT16 m_uiUnk6C;     // 0x6C
    TUINT32 m_iUnk70;      // 0x70
    TUINT32 m_iUnk74;      // 0x74
    TUINT32 m_uiUnk78;     // 0x78
    TUINT32 m_uiUnk7C;     // 0x7C
    TUINT32 m_uiUnk80;     // 0x80
    TUINT32 m_uiUnk84;     // 0x84
    TUINT32 m_uiUnk88;     // 0x88
    TFLOAT m_fUnk8C;       // 0x8C
    TFLOAT m_fUnk90;       // 0x90
    TFLOAT m_fUnk94;       // 0x94
    union {
        TUINT32 m_uiUnk98;      // 0x98
        TUINT16 m_auiSize98[2]; // 0x98
    };
    TUINT32 m_uiUnk9C; // 0x9C
    TUINT32 m_uiSize;  // 0xA0
};

class TUnk7F1869B0 {
public:
    TUnk7F1869B0() __asm__("fn_7F1869B0");
    TUnk7F18585C *Unk7F186B18(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4,
                              TUINT a_ui5, void *a_pData, void *a_pUnk0, void *a_pUnk1);

    TUINT8 *m_pUnk00;           // 0x0
    TUnk7F18585C *m_pUnk04;     // 0x4
    TUnk7F18585C *m_pUnk08;     // 0x8
};

class TVertexFactoryResource : public TVertexFactoryResourceInterface {
    TDECLARE_CLASS();

public:
    TVertexFactoryResource() __asm__("fn_7F186C0C");
    virtual ~TVertexFactoryResource();

    virtual TBOOL Create(TVertexFactoryFormat *a_pVertexFormat, TUINT16 a_uiMaxStaticVertices,
                         TUINT32 a_uiFlags);
    virtual TVertexPoolResourceInterface *CreatePoolResource(TUINT16 a_uiMaxStaticVertices,
                                                              TUINT16 a_uiFlags);
};

TClass *TVertexFactoryResource::GetClass() const { return &ms_oClass; }
TObject *TVertexFactoryResource::CreateTObject() { return (TObject *)new TVertexFactoryResource(); }
TObject *TVertexFactoryResource::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TVertexFactoryResource(); }
void TVertexFactoryResource::InitialiseClass() {}
void TVertexFactoryResource::DeinitialiseClass() {}
TClass TVertexFactoryResource::ms_oClass("TVertexFactoryResource", &TVertexFactoryResourceInterface::ms_oClass, TVertexFactoryResource::CreateTObject, TVertexFactoryResource::CreateTObjectInPlace,
                       TVertexFactoryResource::InitialiseClass, TVertexFactoryResource::DeinitialiseClass, 0x10000,
                       sizeof(TVertexFactoryResource), 4);

TVertexFactoryResource::~TVertexFactoryResource() {}

TUnk7F18585C::TUnk7F18585C(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4,
                             TUINT a_ui5, void *a_pData, void *a_pUnk0, void *a_pUnk1)
{
    TUINT32 uiFlags = a_ui4;
    m_iUnk74 = a_ui1;
    m_pData = TNULL;
    m_uiUnk60 = 0;
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_uiUnk6C = 0;
    m_iUnk70 = a_ui0;
    m_uiUnk80 = 0;
    m_uiUnk78 = 1;
    m_uiUnk7C = 1;
    if ((TUINT)(a_ui0 - 8) <= 2U)
        uiFlags |= 0x20000000;
    if (a_ui5 != 0 && a_ui0 != 14)
        uiFlags |= 0x10000000;
    m_uiFlags = uiFlags | 0x80000000;
    m_auiSize98[0] = (TUINT16)a_ui2;
    m_auiSize98[1] = (TUINT16)a_ui3;
    m_uiUnk9C = a_ui5;
    m_uiUnk84 = 1;
    m_uiUnk88 = a_ui5 != 0 ? 3 : 1;
    m_fUnk8C = 0.0f;
    m_fUnk90 = (TFLOAT)(a_ui5 + 1);
    m_fUnk94 = 0.0f;
    if (uiFlags & 0x20) {
        m_uiUnk7C = 0;
        m_uiUnk78 = 0;
    }

    TUINT uiBytes = Unk7F185CBC(a_ui0);
    TUINT uiW = a_ui2, uiH = a_ui3;
    Unk7F185D64(&uiW, &uiH, uiBytes);
    TUINT uiSize = (uiW * uiH * uiBytes) >> 3;
    {
        TUINT16 uiMipW = m_auiSize98[0];
        TUINT16 uiMipH = m_auiSize98[1];
        for (TUINT i = 0; i < a_ui5; i++) {
            uiSize = (uiSize + 0x1f) & ~0x1f;
            uiMipW >>= 1;
            uiMipH >>= 1;
            uiMipW = TMath::Max(uiMipW, (TUINT16)1);
            uiMipH = TMath::Max(uiMipH, (TUINT16)1);
            uiW = uiMipW;
            uiH = uiMipH;
            Unk7F185D64(&uiW, &uiH, uiBytes);
            uiSize += (uiW * uiH * uiBytes) >> 3;
        }
    }
    m_uiSize = uiSize;
    if (a_pData == TNULL) {
        m_pData = (TUINT8 *)TMemalign(0x20, uiSize, TNULL);
    } else {
        m_pData = (TUINT8 *)a_pData;
        m_uiFlags |= 0x08000000;
        if (m_uiFlags & 0x20000000) {
            m_pUnk64 = a_pUnk0;
            m_pUnk68 = a_pUnk1;
            switch ((TINT)m_iUnk70) {
                case 8: m_uiUnk6C = 0x10; break;
                case 9: m_uiUnk6C = 0x100; break;
                case 10: m_uiUnk6C = 0x4000; break;
            }
        }
        fn_80013F34(m_pData, m_uiSize);
    }
    Unk7F185B6C();
    if ((TUINT)(m_iUnk70 - 5) <= 1 || m_iUnk70 == 14 ||
        (m_iUnk74 == 2 && (TUINT)(m_iUnk70 - 8) <= 2))
        m_uiFlags |= 0x40;
}

void TUnk7F18585C::Unk7F185B6C()
{
    TUINT32 uiFlags = m_uiFlags;
    if (!(uiFlags & 0x20000000)) {
        fn_8003CCA4(this, m_pData, m_auiSize98[0], m_auiSize98[1], m_iUnk70, m_uiUnk78,
                    m_uiUnk7C, (uiFlags >> 28) & 1);
    } else if (uiFlags & 0x10) {
        fn_8003D28C(m_aObj48, m_pUnk64, 0, m_uiUnk6C);
        fn_8003D28C(m_aObj54, m_pUnk68, 0, m_uiUnk6C);
        fn_8003CEF0(this, m_pData, m_auiSize98[0], m_auiSize98[1], 9, m_uiUnk78, m_uiUnk7C,
                    0, 0);
        fn_8003CEF0(m_aObj20, m_pData, m_auiSize98[0], m_auiSize98[1], 9, m_uiUnk78, m_uiUnk7C,
                    0, 1);
    } else {
        fn_8003CEF0(this, m_pData, m_auiSize98[0], m_auiSize98[1], m_iUnk70, m_uiUnk78,
                    m_uiUnk7C, (uiFlags >> 28) & 1, m_uiUnk60);
        fn_8003D28C(m_aObj48, m_pUnk64, m_iUnk74, m_uiUnk6C);
    }
    TUINT32 uiFlags2 = m_uiFlags;
    fn_8003CF38(this, m_uiUnk88, m_uiUnk84, m_fUnk8C, m_fUnk90, m_fUnk94, uiFlags2 & 1,
                (uiFlags2 >> 1) & 1, m_uiUnk80);
}

TUINT TUnk7F18585C::Unk7F185CBC(TINT a_iFormat) const
{
    switch (a_iFormat) {
        case 0: case 8: case 14: return 4;
        case 1: case 2: case 9: case 17: return 8;
        case 3: case 4: case 5: case 10: case 19: return 16;
        case 6: case 22: return 32;
        default: return 0;
    }
}

void TUnk7F18585C::Unk7F185D64(TUINT *a_pW, TUINT *a_pH, TUINT a_uiType)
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

TINT TUnk7F18585C::Unk7F185DE8(TINT a_iUnk0, TINT a_iUnk1)
{
    TINT iResult = 1;
    fn_8003E30C(1);
    fn_8003DFD8(0, 0, 0);
    fn_8003DFD8(1, 0, 0);
    TUINT32 uiFlags = m_uiFlags;
    if (uiFlags & 0x20000000) {
        if (uiFlags & 0x10) {
            fn_8003D2C4(m_aObj48, m_uiUnk60);
            fn_8003D2C4(m_aObj54, 1);
        } else {
            fn_8003D2C4(m_aObj48, m_uiUnk60);
        }
    }
    if (m_uiFlags & 0x10) {
        fn_8003D238(this, a_iUnk0);
        iResult = 2;
        fn_8003D238(m_aObj20, 1);
        Unk7F185FE0(a_iUnk1);
    } else {
        fn_8003D238(this, a_iUnk0);
    }
    return iResult;
}

void TUnk7F18585C::Unk7F185EC8(TINT a_iUnk0)
{
    if ((TINT8)a_iUnk0 != (TINT)m_uiUnk60) {
        m_uiUnk60 = (TINT8)a_iUnk0;
        fn_8003CEF0(this, m_pData, m_auiSize98[0], m_auiSize98[1], 9, m_uiUnk78, m_uiUnk7C, 0,
                    (TINT8)a_iUnk0);
        fn_8003CEF0(m_aObj20, m_pData, m_auiSize98[0], m_auiSize98[1], 9, m_uiUnk78, m_uiUnk7C, 0,
                    m_uiUnk60 + 1);
    }
    fn_8003D2C4(m_aObj48, m_uiUnk60);
    fn_8003D2C4(m_aObj54, m_uiUnk60 + 1);
    fn_8003D238(this, a_iUnk0);
    fn_8003D238(m_aObj20, a_iUnk0 + 1);
}

void TUnk7F18585C::Unk7F185FE0(TUINT a_ui0)
{
    GXColor aColor0 = { 0xFF, 0xFF, 0, 0 };
    GXColor aColor1 = { 0, 0, 0xFF, 0xFF };
    fn_8003DEC0(3, aColor0);
    fn_8003DEC0(2, aColor1);
    fn_8003E30C(2);
    fn_8003E020(1, 0, 3, 3, 3);
    fn_8003E020(2, 2, 2, 2, 3);
    fn_8003DFD8(0, 0, 1);
    fn_8003DFD8(1, 0, 2);
    fn_8003DD68(0, 0xF, 8, 6, 0xF);
    fn_8003DDF0(0, 0, 0, 0, 0, 0);
    fn_8003E170(0, 0, 0, 4);
    fn_8003DD68(1, 0xF, 8, 4, 0);
    fn_8003DDF0(1, 0, 0, 0, 1, 0);
    fn_8003DDAC(1, 7, 6, 4, 7);
    fn_8003DE58(1, 0, 0, 0, 1, 0);
    fn_8003E170(1, 0, 1, 4);
    if (a_ui0 == 0) {
        fn_8003E30C(3);
        fn_8003DD68(2, 0xF, 0xA, 0, 0xF);
        fn_8003DDF0(2, 0, 0, 0, 1, 0);
        fn_8003DDAC(2, 7, 5, 0, 7);
        fn_8003DE58(2, 0, 0, 0, 1, 0);
        fn_8003E170(2, 0, 0, 4);
    }
}

void TUnk7F18585C::Unk7F1861FC()
{
    TUINT16 uiW = m_auiSize98[0];
    TUINT16 uiH = m_auiSize98[1];
    TINT uiBytes = (TINT)Unk7F185CBC(m_iUnk70);
    TUINT32 uiSrc = (TUINT32)m_pData;
    TUINT32 uiDst = uiSrc + ((((TINT)(m_auiSize98[0] * m_auiSize98[1] * uiBytes) >> 3) + 0x1F) & ~0x1F);
    TINT uiLevel = 0;

    while (uiLevel < (TINT)m_uiUnk9C) {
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

void TUnk7F18585C::Unk7F185F90(TINT a_iUnk0)
{
    if (m_uiFlags & 0x20000000)
        fn_8003D2C4(m_aObj48, m_uiUnk60);
    fn_8003D238(this, a_iUnk0);
}

void TUnk7F18585C::Unk7F1863CC()
{
    switch ((TINT)m_iUnk70) {
        case 0:
        case 8:
        case 14:
            Unk7F186488();
            break;
        case 1:
        case 2:
        case 9:
        case 17:
            Unk7F18659C();
            break;
        case 3:
        case 4:
        case 5:
        case 10:
        case 19:
            Unk7F1866C0();
            break;
        case 6:
        case 22:
            Unk7F1867D0();
            break;
    }
}

void TUnk7F18585C::Unk7F186488()
{
    TUINT8 aLocal[0x800];
    TUINT8 *pSrcBase = m_pData;
    TUINT8 *pDst = pSrcBase;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (TINT iLevel = 0; iLevel < (TINT)m_uiUnk9C + 1; iLevel++) {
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

void TUnk7F18585C::Unk7F18659C()
{
    TUINT8 aLocal[0x2000];
    TUINT8 *pSrc = m_pData;
    TUINT8 *pDst = pSrc;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (TINT iLevel = 0; iLevel < (TINT)m_uiUnk9C + 1; iLevel++) {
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

void TUnk7F18585C::Unk7F1866C0()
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

    for (iLevel = 0; iLevel < (TINT)m_uiUnk9C + 1; iLevel++) {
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

void TUnk7F18585C::Unk7F1867D0()
{
    TUINT16 aLocal[0x2000];
    TUINT8 *pSrc = m_pData;
    TUINT16 *pDst = (TUINT16 *)pSrc;
    TUINT uiH = m_auiSize98[1];
    TUINT uiW = m_auiSize98[0];

    for (TINT iLevel = 0; iLevel < (TINT)m_uiUnk9C + 1; iLevel++) {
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

TUnk7F18585C *TUnk7F1869B0::Unk7F186B18(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3,
                                        TUINT a_ui4, TUINT a_ui5, void *a_pData, void *a_pUnk0,
                                        void *a_pUnk1)
{
    return new TUnk7F18585C(a_ui0, a_ui1, a_ui2, a_ui3, a_ui4, a_ui5, a_pData, a_pUnk0, a_pUnk1);
}

TUnk7F1869B0::TUnk7F1869B0()
{
    lbl_80135748 = this;
    m_pUnk04 = Unk7F186B18(4, 1, 8, 8, 0, 0, TNULL, TNULL, TNULL);
    m_pUnk08 = Unk7F186B18(4, 1, 8, 8, 0, 0, TNULL, TNULL, TNULL);
    TUINT16 *p0 = (TUINT16 *)m_pUnk04->Unk7F186904();
    TUINT16 *p1 = (TUINT16 *)m_pUnk08->Unk7F186904();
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
    m_pUnk04->Unk7F18694C();
    m_pUnk08->Unk7F18694C();
    m_pUnk08->Unk7F185830(0, 0);
    m_pUnk04->Unk7F185830(0, 0);
}

TBOOL TVertexFactoryResource::Create(TVertexFactoryFormat *a_pVertexFormat, TUINT16 a_uiMaxStaticVertices,
                                     TUINT32 a_uiFlags)
{
    return TVertexFactoryResourceInterface::Create(a_pVertexFormat, a_uiMaxStaticVertices, a_uiFlags);
}

TVertexPoolResourceInterface *TVertexFactoryResource::CreatePoolResource(TUINT16 a_uiMaxStaticVertices,
                                                                         TUINT16 a_uiFlags)
{
    TVertexPoolResourceInterface *pPool =
        (TVertexPoolResourceInterface *)GetRenderer()->CreateResource(
            &TVertexPoolResource::ms_oClass, TNULL, this);
    pPool->Create(this, a_uiMaxStaticVertices, a_uiFlags);
    CreatePool(a_uiMaxStaticVertices, a_uiFlags);
    return pPool;
}
