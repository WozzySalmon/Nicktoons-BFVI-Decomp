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
#include "toshi/TUtil.h"

void fn_8003D238(void *a_pObj, TINT a_iUnk) __asm__("fn_8003D238");
void fn_8003D2C4(void *a_pObj, TUINT a_uiUnk) __asm__("fn_8003D2C4");
void fn_8003CEF0(void *a_pObj, void *a_pData, TUINT a_uiW, TUINT a_uiH, TUINT a_uiFmt,
                 TUINT a_ui78, TUINT a_ui7C, TINT a_iBit, TUINT a_uiColor) __asm__("fn_8003CEF0");
void fn_8003DFD8(TINT a_i0, TINT a_i1, TINT a_i2) __asm__("fn_8003DFD8");
void fn_8003E30C(TINT a_i0) __asm__("fn_8003E30C");

class TUnk7F1869B0;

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

TUnk7F18585C *TUnk7F1869B0::Unk7F186B18(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3,
                                        TUINT a_ui4, TUINT a_ui5, void *a_pData, void *a_pUnk0,
                                        void *a_pUnk1)
{
    return new TUnk7F18585C(a_ui0, a_ui1, a_ui2, a_ui3, a_ui4, a_ui5, a_pData, a_pUnk0, a_pUnk1);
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
