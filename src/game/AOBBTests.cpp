// Unit 0x7F085F78-0x7F086C1C: AOBBTests, tests of turned boxes. Only one test is
// left in the game.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionManager2.h"

void RemoveNode(void *a_pNode) __asm__("Remove__Q214T2GenericDList4Node");

extern TMatrix44 lbl_800CFD90 __asm__("_9TMatrix44.IDENTITY");
extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");
extern const TFLOAT lbl_80136CAC;

extern ACollisionManager2 *lbl_80135258;

TINT fn_7F07C420(void *a_p1, const TVector4 &a_rV1, const TVector4 &a_rV2, const TVector4 &a_rV3,
                 const TFLOAT &a_rF2, const TVector4 &a_rV4, TFLOAT a_f1, TFLOAT *a_pFOut,
                 TINT a_i1, ACollisionFunctor *a_pObj, TINT a_i2, TINT a_i3, TUINT32 a_i4) __asm__("CollideSweptAABB__18ACollisionManager2RC8TVector4N21RfR8TVector4fT4P16ACollisionObjectP17ACollisionFunctoriUli");

class AOBBTests : public TObject {
    TDECLARE_CLASS();

public:
    AOBBTests();
    virtual ~AOBBTests();

    void RunTests();

    ACollisionObject *m_pUnk;
};

class AOBBTestFunctor : public ACollisionFunctor {
public:
    AOBBTestFunctor(void *a_pUnk) : m_pUnk4(a_pUnk) {}
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);

    void *m_pUnk4;
};

TClass *AOBBTests::GetClass() const { return &ms_oClass; }
TObject *AOBBTests::CreateTObject() { return (TObject *)new AOBBTests(); }
TObject *AOBBTests::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AOBBTests(); }
void AOBBTests::InitialiseClass() {}
void AOBBTests::DeinitialiseClass() {}
AOBBTests::AOBBTests()
{
    m_pUnk = new ACollisionObject(this, 0, -1);
    m_pUnk->m_iGroups = -1;
    m_pUnk->m_vCenter = TVector4(0.0f, 0.0f, 0.0f, 1.0f);
    m_pUnk->SetHalfSize(TVector4(1.0f, 1.0f, 1.0f, 1.0f));
    m_pUnk->SetMatrix(lbl_800CFD90);
    m_pUnk->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
    m_pUnk->SetRadius(1000.0f);
    lbl_80135258->AddObject(m_pUnk);
}

AOBBTests::~AOBBTests()
{
    RemoveNode(m_pUnk);
    delete m_pUnk;
}

// The linker left these functions out; only their constants are left of them.
static TSTRIPPED void AOBBTests_Stripped1(TFLOAT *a_pOut)
{
    a_pOut[0] = 2.0f;
    a_pOut[1] = 0.0f;
    a_pOut[2] = 1.0f;
    a_pOut[3] = -1.0f;
    a_pOut[4] = 1.1f;
    a_pOut[5] = -1.1f;
    a_pOut[6] = -2.0f;
    a_pOut[7] = 0.25f;
    a_pOut[8] = 100.0f;
    a_pOut[9] = -25.0f;
    a_pOut[10] = 33.0f;
}

static TSTRIPPED void AOBBTests_Stripped2(TFLOAT *a_pOut)
{
    a_pOut[0] = 1.0f;
    a_pOut[1] = 2.0f;
    a_pOut[2] = 0.0f;
    a_pOut[3] = -1.0f;
    a_pOut[4] = 1.1f;
    a_pOut[5] = -1.1f;
    a_pOut[6] = -2.0f;
    a_pOut[7] = 0.25f;
}

static TSTRIPPED void AOBBTests_Stripped3(TFLOAT *a_pOut)
{
    a_pOut[0] = 0.25f;
    a_pOut[1] = 0.0f;
    a_pOut[2] = 1.0f;
    a_pOut[3] = 2.0f;
    a_pOut[4] = 0.1f;
    a_pOut[5] = 0.125f;
    a_pOut[6] = 0.7f;
    a_pOut[7] = 0.5f;
    a_pOut[8] = 100.0f;
}

static TSTRIPPED void AOBBTests_Stripped4(TFLOAT *a_pOut)
{
    a_pOut[0] = 1.0f;
    a_pOut[1] = 0.25f;
    a_pOut[2] = 2.0f;
    a_pOut[3] = 0.1f;
    a_pOut[4] = 0.125f;
    a_pOut[5] = 0.0f;
    a_pOut[6] = 0.7f;
    a_pOut[7] = 0.5f;
}

static TSTRIPPED void AOBBTests_Stripped5(TFLOAT *a_pOut)
{
    a_pOut[0] = 2.0f;
    a_pOut[1] = 0.0f;
    a_pOut[2] = 0.5f;
    a_pOut[3] = 1.45f;
    a_pOut[4] = -1.45f;
    a_pOut[5] = 1.55f;
    a_pOut[6] = -1.55f;
    a_pOut[7] = 0.25f;
    a_pOut[8] = 1.5f;
    a_pOut[9] = 0.48f;
    a_pOut[10] = 33.0f;
    a_pOut[11] = 66.0f;
    a_pOut[12] = 99.0f;
}

static TSTRIPPED void AOBBTests_Stripped6(TFLOAT *a_pOut)
{
    a_pOut[0] = 0.0f;
    a_pOut[1] = 2.0f;
    a_pOut[2] = 0.5f;
    a_pOut[3] = 1.45f;
    a_pOut[4] = -1.45f;
    a_pOut[5] = 1.55f;
    a_pOut[6] = -1.55f;
    a_pOut[7] = 0.25f;
    a_pOut[8] = 1.5f;
    a_pOut[9] = 0.48f;
}

static TSTRIPPED void AOBBTests_Stripped7(TFLOAT *a_pOut)
{
    a_pOut[0] = 0.0f;
    a_pOut[1] = 0.25f;
    a_pOut[2] = 2.0f;
    a_pOut[3] = 3.0f;
    a_pOut[4] = 1.0f;
    a_pOut[5] = -1.0f;
    a_pOut[6] = 0.5f;
    a_pOut[7] = -3.0f;
}

void AOBBTests::RunTests()
{
    AOBBTestFunctor unk(m_pUnk);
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
static TSTRIPPED void AOBBTests_Stripped8(TFLOAT *a_pOut)
{
    a_pOut[0] = -1.0f;
}

TClass AOBBTests::ms_oClass("AOBBTests", &TObject::ms_oClass, AOBBTests::CreateTObject, AOBBTests::CreateTObjectInPlace,
                       AOBBTests::InitialiseClass, AOBBTests::DeinitialiseClass, 0x0,
                       sizeof(AOBBTests), 4);

inline TBOOL AOBBTestFunctor::HitIgnorableObject(ACollisionObject *a_pObject)
{
    return a_pObject != m_pUnk4;
}
