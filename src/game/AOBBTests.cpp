// Unit 0x7F085F78-0x7F086C1C: AOBBTests, tests of turned boxes. Only one test is
// left in the game.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionManager2.h"

void RemoveNode(void *a_pNode) __asm__("Remove__Q214T2GenericDList4Node");

extern const TFLOAT g_fPi;


TINT ACollisionManager2_CollideSweptAABB(void *a_pManager, const TVector4 &a_rV1, const TVector4 &a_rV2, const TVector4 &a_rV3,
                 const TFLOAT &a_rF2, const TVector4 &a_rV4, TFLOAT a_fStepHeight, TFLOAT *a_pFOut,
                 TINT a_iIgnore, ACollisionFunctor *a_pObj, TINT a_iFlags, TINT a_iMask, TUINT32 a_iGroupMask) __asm__("CollideSweptAABB__18ACollisionManager2RC8TVector4N21RfR8TVector4fT4P16ACollisionObjectP17ACollisionFunctoriUli");

class AOBBTests : public TObject {
    TDECLARE_CLASS();

public:
    AOBBTests();
    virtual ~AOBBTests();

    void RunTests();

    ACollisionObject *m_pObject;
};

class AOBBTestFunctor : public ACollisionFunctor {
public:
    AOBBTestFunctor(void *a_pObject) : m_pObject(a_pObject) {}
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);

    void *m_pObject;
};

TClass *AOBBTests::GetClass() const { return &ms_oClass; }
TObject *AOBBTests::CreateTObject() { return (TObject *)new AOBBTests(); }
TObject *AOBBTests::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AOBBTests(); }
void AOBBTests::InitialiseClass() {}
void AOBBTests::DeinitialiseClass() {}
AOBBTests::AOBBTests()
{
    m_pObject = new ACollisionObject(this, 0, -1);
    m_pObject->m_iGroups = -1;
    m_pObject->m_vCenter = TVector4(0.0f, 0.0f, 0.0f, 1.0f);
    m_pObject->SetHalfSize(TVector4(1.0f, 1.0f, 1.0f, 1.0f));
    m_pObject->SetMatrix(TMatrix44::IDENTITY);
    m_pObject->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
    m_pObject->SetRadius(1000.0f);
    TSingleton<ACollisionManager2>::ms_pSingleton->AddObject(m_pObject);
}

AOBBTests::~AOBBTests()
{
    RemoveNode(m_pObject);
    delete m_pObject;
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
    AOBBTestFunctor unk(m_pObject);
    m_pObject->m_vCenter = TVector4::VEC_ZERO;
    TVector4 v4 = TVector4::VEC_ZERO;
    TFLOAT fOut;
    TFLOAT fDistance;
    fOut = 0.0f;
    fDistance = 0.0f;
    TMatrix44 mat = TMatrix44::IDENTITY;
    m_pObject->SetMatrix(mat);

    fDistance = 2.0f;
    ACollisionManager2_CollideSweptAABB(TSingleton<ACollisionManager2>::ms_pSingleton, TVector4(3.0f, 0.0f, 0.0f, 1.0f),
                TVector4(0.5f, 0.5f, 0.5f, 1.0f),
                TVector4(-1.0f, 0.0f, 0.0f, 1.0f), fDistance, v4, 0.0f, &fOut, 0, &unk, 1, -0xb1,
                0x27);

    for (TINT i = 0; i < 8; i++) {
        mat.RotateY(g_fPi * 0.25f);
        m_pObject->SetMatrix(mat);
        fDistance = 2.0f;
        ACollisionManager2_CollideSweptAABB(TSingleton<ACollisionManager2>::ms_pSingleton, TVector4(3.0f, 0.0f, 0.0f, 1.0f),
                    TVector4(0.5f, 0.5f, 0.5f, 1.0f),
                    TVector4(-1.0f, 0.0f, 0.0f, 1.0f), fDistance, v4, 0.0f, &fOut, 0, &unk, 1, -0xb1,
                    0x27);
    }

    mat = TMatrix44::IDENTITY;
    for (TINT i = 0; i < 8; i++) {
        mat.RotateX(g_fPi * 0.25f);
        m_pObject->SetMatrix(mat);
        fDistance = 2.0f;
        ACollisionManager2_CollideSweptAABB(TSingleton<ACollisionManager2>::ms_pSingleton, TVector4(0.0f, 3.0f, 0.0f, 1.0f),
                    TVector4(0.5f, 0.5f, 0.5f, 1.0f),
                    TVector4(0.0f, -1.0f, 0.0f, 1.0f), fDistance, v4, 0.0f, &fOut, 0, &unk, 1, -0xb1,
                    0x27);
    }

    mat = TMatrix44::IDENTITY;
    for (TINT i = 0; i < 8; i++) {
        mat.RotateZ(g_fPi * 0.25f);
        m_pObject->SetMatrix(mat);
        fDistance = 2.0f;
        ACollisionManager2_CollideSweptAABB(TSingleton<ACollisionManager2>::ms_pSingleton, TVector4(0.0f, -3.0f, 0.0f, 1.0f),
                    TVector4(0.5f, 0.5f, 0.5f, 1.0f),
                    TVector4(0.0f, 1.0f, 0.0f, 1.0f), fDistance, v4, 0.0f, &fOut, 0, &unk, 1, -0xb1,
                    0x27);
    }

    mat = TMatrix44::IDENTITY;
    for (TINT i = 0; i < 8; i++) {
        mat.RotateZ(g_fPi * 0.25f);
        m_pObject->SetMatrix(mat);
        fDistance = 2.0f;
        ACollisionManager2_CollideSweptAABB(TSingleton<ACollisionManager2>::ms_pSingleton, TVector4(0.0f, 0.0f, 0.0f, 1.0f),
                    TVector4(0.5f, 0.5f, 0.5f, 1.0f),
                    TVector4(0.0f, 1.0f, 0.0f, 1.0f), fDistance, v4, 0.0f, &fOut, 0, &unk, 1, -0xb1,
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
    return a_pObject != m_pObject;
}
