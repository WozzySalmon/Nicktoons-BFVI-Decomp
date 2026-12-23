// Registers class AOBBTests.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "game/TUnk7F07A97C.h"
#include "game/TUnk7F07DB04.h"

void RemoveNode(void *a_pNode) __asm__("Remove__Q214T2GenericDList4Node");

extern TMatrix44 lbl_800CFD90 __asm__("_9TMatrix44.IDENTITY");
extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");
extern const TFLOAT lbl_80136CAC;

extern TUnk7F07DB04 *lbl_80135258;

class TUnk7F086BAC : public TUnk7F07A97C {
public:
    TUnk7F086BAC(void *a_pUnk) : m_pUnk4(a_pUnk) {}
    virtual TBOOL Unk6(void *a_pUnk);

    void *m_pUnk4;
};

TINT fn_7F07C420(void *a_p1, const TVector4 &a_rV1, const TVector4 &a_rV2, const TVector4 &a_rV3,
                 const TFLOAT &a_rF2, const TVector4 &a_rV4, TFLOAT a_f1, TFLOAT *a_pFOut,
                 TINT a_i1, TUnk7F07A97C *a_pObj, TINT a_i2, TINT a_i3, TUINT32 a_i4)
    __asm__("fn_7F07C420");

class AOBBTests : public TObject {
    TDECLARE_CLASS();

public:
    AOBBTests();
    virtual ~AOBBTests();

    void Unk7F086204();

    TUnk7F082750 *m_pUnk;
};

TClass *AOBBTests::GetClass() const { return &ms_oClass; }
TObject *AOBBTests::CreateTObject() { return (TObject *)new AOBBTests(); }
TObject *AOBBTests::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AOBBTests(); }
void AOBBTests::InitialiseClass() {}
void AOBBTests::DeinitialiseClass() {}
AOBBTests::AOBBTests()
{
    m_pUnk = new TUnk7F082750(this, 0, -1);
    m_pUnk->m_iUnk8C = -1;
    m_pUnk->m_vCenter = TVector4(0.0f, 0.0f, 0.0f, 1.0f);
    m_pUnk->SetHalfSize(TVector4(1.0f, 1.0f, 1.0f, 1.0f));
    m_pUnk->SetMatrix(lbl_800CFD90);
    m_pUnk->m_uiFlags80 |= TUnk7F082750::FLAG_ORIENTED;
    m_pUnk->Unk7F085BA8(1000.0f);
    lbl_80135258->Unk7F07DB04(m_pUnk);
}

AOBBTests::~AOBBTests()
{
    RemoveNode(m_pUnk);
    delete m_pUnk;
}

void AOBBTests::Unk7F086204()
{
    TUnk7F086BAC unk(m_pUnk);
    m_pUnk->m_vCenter = lbl_800CFFF0;
    TVector4 v4 = lbl_800CFFF0;
    TFLOAT fOut;
    TFLOAT fUnk1;
    fOut = 0.0f;
    fUnk1 = 0.0f;
    TMatrix44 mat = lbl_800CFD90;
    m_pUnk->SetMatrix(mat);

    fUnk1 = 2.0f;
    fn_7F07C420(lbl_80135258, TVector4(3.0f, 0.0f, 0.0f, 1.0f),
                TVector4(0.5f, 0.5f, 0.5f, 1.0f),
                TVector4(-1.0f, 0.0f, 0.0f, 1.0f), fUnk1, v4, 0.0f, &fOut, 0, &unk, 1, -0xb1,
                0x27);

    for (TINT i = 0; i < 8; i++) {
        mat.RotateY(lbl_80136CAC * 0.25f);
        m_pUnk->SetMatrix(mat);
        fUnk1 = 2.0f;
        fn_7F07C420(lbl_80135258, TVector4(3.0f, 0.0f, 0.0f, 1.0f),
                    TVector4(0.5f, 0.5f, 0.5f, 1.0f),
                    TVector4(-1.0f, 0.0f, 0.0f, 1.0f), fUnk1, v4, 0.0f, &fOut, 0, &unk, 1, -0xb1,
                    0x27);
    }

    mat = lbl_800CFD90;
    for (TINT i = 0; i < 8; i++) {
        mat.RotateX(lbl_80136CAC * 0.25f);
        m_pUnk->SetMatrix(mat);
        fUnk1 = 2.0f;
        fn_7F07C420(lbl_80135258, TVector4(0.0f, 3.0f, 0.0f, 1.0f),
                    TVector4(0.5f, 0.5f, 0.5f, 1.0f),
                    TVector4(0.0f, -1.0f, 0.0f, 1.0f), fUnk1, v4, 0.0f, &fOut, 0, &unk, 1, -0xb1,
                    0x27);
    }

    mat = lbl_800CFD90;
    for (TINT i = 0; i < 8; i++) {
        mat.RotateZ(lbl_80136CAC * 0.25f);
        m_pUnk->SetMatrix(mat);
        fUnk1 = 2.0f;
        fn_7F07C420(lbl_80135258, TVector4(0.0f, -3.0f, 0.0f, 1.0f),
                    TVector4(0.5f, 0.5f, 0.5f, 1.0f),
                    TVector4(0.0f, 1.0f, 0.0f, 1.0f), fUnk1, v4, 0.0f, &fOut, 0, &unk, 1, -0xb1,
                    0x27);
    }

    mat = lbl_800CFD90;
    for (TINT i = 0; i < 8; i++) {
        mat.RotateZ(lbl_80136CAC * 0.25f);
        m_pUnk->SetMatrix(mat);
        fUnk1 = 2.0f;
        fn_7F07C420(lbl_80135258, TVector4(0.0f, 0.0f, 0.0f, 1.0f),
                    TVector4(0.5f, 0.5f, 0.5f, 1.0f),
                    TVector4(0.0f, 1.0f, 0.0f, 1.0f), fUnk1, v4, 0.0f, &fOut, 0, &unk, 1, -0xb1,
                    0x27);
    }
}
TClass AOBBTests::ms_oClass("AOBBTests", &TObject::ms_oClass, AOBBTests::CreateTObject, AOBBTests::CreateTObjectInPlace,
                       AOBBTests::InitialiseClass, AOBBTests::DeinitialiseClass, 0x0,
                       sizeof(AOBBTests), 4);

inline TBOOL TUnk7F086BAC::Unk6(void *a_pUnk)
{
    return a_pUnk != m_pUnk4;
}
