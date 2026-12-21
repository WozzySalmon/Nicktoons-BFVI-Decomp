// Unit 0x7F024474-0x7F029C54: ACamera, AModelInstance and helpers.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TPlane.h"
#include "toshi/TTransformObject.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

class TModelSub44;
class TModelAnimInterface;
class TModelInstance;
class TSkeletonInstance;
class TUnk7F027CFC;
class TUnk7F081F48;
class TUnk7F17BC10;

extern TFLOAT lbl_801361C0 __asm__("lbl_801361C0");

class TUnk7F028E10 {
public:
    TUnk7F028E10() {}
    void Init(const TVector4 &a_rcVec, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TINT a_iUnk) __asm__("fn_7F028E10");

    TVector4 m_vUnk00;      // 0x0
    TFLOAT m_fUnk10;        // 0x10
    TFLOAT m_fUnk14;        // 0x14
    TFLOAT m_fUnk18;        // 0x18
    TFLOAT m_fUnk1C;        // 0x1C
    TFLOAT m_fUnk20;        // 0x20
    TINT m_iUnk24;          // 0x24
    TFLOAT m_fUnk28;        // 0x28
    TFLOAT m_fUnk2C;        // 0x2C
};

class ACamera : public TObject {
    TDECLARE_CLASS();

public:
    ACamera();
    virtual ~ACamera();
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F029068");
    virtual void Unk7F029BF0() __asm__("fn_7F029BF0");
    virtual TBOOL Unk7F029BF4() __asm__("fn_7F029BF4");

    void LookAtDirection(const TVector4 &a_rcVec) __asm__("fn_7F029218");
    void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F029530");
    void SetShakeMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F02959C");
    TBOOL IsPointInsideFrustum(const TVector4 &a_rcPoint) __asm__("fn_7F02965C");
    void Unk7F0296C0(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2) __asm__("fn_7F0296C0");

    struct CameraMatrix {
        CameraMatrix()
        {
            m_mMatrix = TMatrix44::IDENTITY;
            m_mShakeMatrix = TMatrix44::IDENTITY;
            m_fNear = 1.0f;
            m_fFar = 200.0f;
            m_fFOV = lbl_801361C0;
            m_fProjectionCentreX = 0.5f;
            m_fProjectionCentreY = 0.5f;
        }

        TMatrix44 m_mMatrix;          // 0x00
        TMatrix44 m_mShakeMatrix;     // 0x40
        TFLOAT m_fNear;               // 0x80
        TFLOAT m_fFar;                // 0x84
        TFLOAT m_fFOV;                // 0x88
        TFLOAT m_fProjectionCentreX;  // 0x8C
        TFLOAT m_fProjectionCentreY;  // 0x90
    };

    TUINT8 m_aUnk04[0xC];          // 0x4
    CameraMatrix m_oMatrix;        // 0x10
    TUINT8 m_aUnkA4[0xC];          // 0xA4
    TPlane m_aViewPlanes[6];       // 0xB0
    TUnk7F028E10 m_aUnk110[10];    // 0x110
    TINT m_iUnk2F0;                // 0x2F0
    TUINT8 m_aUnk2F4[0xC];         // 0x2F4
};

TDEFINE_CLASS_NORUNTIME(ACamera, TObject, 0x10001, 1);

ACamera::ACamera()
{
    m_iUnk2F0 = 0;
}

ACamera::~ACamera() {}


void ACamera::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    m_oMatrix.m_mMatrix = a_rcMatrix;
}

void ACamera::SetShakeMatrix(const TMatrix44 &a_rcMatrix)
{
    m_oMatrix.m_mShakeMatrix = a_rcMatrix;
}

TBOOL ACamera::IsPointInsideFrustum(const TVector4 &a_rcPoint)
{
    for (TINT i = 0; i < 6; i++) {
        const TPlane &rPlane = m_aViewPlanes[i];
        if (!(rPlane.m_Normal.x * a_rcPoint.x + rPlane.m_Normal.y * a_rcPoint.y +
                  rPlane.m_Normal.z * a_rcPoint.z - rPlane.m_fDistance <= 0.0f))
            return TFALSE;
    }
    return TTRUE;
}

void ACamera::Unk7F0296C0(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2)
{
    if (m_iUnk2F0 <= 9) {
        m_aUnk110[m_iUnk2F0].Init(TVector4::VEC_ZERO, a_f1, a_f2, 1.8446743e19f, 1.8446743e19f, a_iUnk);
        m_iUnk2F0++;
    }
}

void TUnk7F028E10::Init(const TVector4 &a_rcVec, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TINT a_iUnk)
{
    m_fUnk28 = 0.0f;
    m_vUnk00 = a_rcVec;
    m_fUnk10 = a_f1;
    m_fUnk14 = a_f3;
    m_fUnk18 = a_f4;
    m_fUnk1C = a_f4 * a_f4;
    m_fUnk20 = a_f2;
    m_iUnk24 = a_iUnk;
    m_fUnk2C = 0.0f;
}

class TUnk7F17BC10 {
public:
    void *m_pModelRef;                  // 0x0
    TModelInstance *m_pModelInstance;   // 0x4
    TUINT8 m_aUnk08[8];                 // 0x8
    TTransformObject m_TransformObject; // 0x10
};

class TModelInstance {
public:
    typedef void (*t_PreRenderCB)(TModelInstance *a_pInstance);
    typedef void (*t_CustomRenderCB)(TModelInstance *a_pInstance, void *a_pUserData);

    void *m_pModel;                         // 0x0
    TSkeletonInstance *m_pSkeletonInstance; // 0x4
    t_PreRenderCB m_fnPreRenderCb;          // 0x8
    t_CustomRenderCB m_fnCustomRenderCb;    // 0xC
    void *m_pCustomRenderCbUserData;        // 0x10
};

class TModelSub44 {
public:
    TUINT8 m_aUnk00[0x2C];
    void *m_pUnk2C;
};

class TModelAnimInterface {
public:
    TINT Unk7F028700(const TCHAR *a_szName) __asm__("fn_7F028700");
    void Unk7F028740(TSkeletonInstance *a_pSkeleton) __asm__("fn_7F028740");
};

class TUnk7F081F48 {
public:
    TUnk7F081F48() __asm__("fn_7F081F48");
    void Init(void *a_pUnk, void *a_pUnk2) __asm__("fn_7F081F8C");

    TUINT8 m_aUnk[0x50];
};

void fn_7F0289B8(TModelInstance *a_pInstance, void *a_pUserData) __asm__("fn_7F0289B8");

class AModelInstance {
public:
    virtual ~AModelInstance();

    void Unk7F026FA8(TBOOL a_bFlag);
    void Unk7F027010(TBOOL a_bFlag);
    void Unk7F02688C(TMatrix44 &a_rOut) __asm__("fn_7F02688C");
    void Unk7F026F7C() __asm__("fn_7F026F7C");
    void Unk7F027668(TUnk7F17BC10 *a_pUnk) __asm__("fn_7F027668");
    void Unk7F026618(TUnk7F17BC10 *a_pUnk);

    TUINT8 m_aUnk00[0x44];
    TModelSub44 *m_pUnk44;          // 0x44
    TModelAnimInterface *m_pUnk48;  // 0x48
    TUnk7F17BC10 *m_pUnk4C;         // 0x4C
    TUnk7F081F48 *m_pUnk50;         // 0x50
    TUnk7F027CFC *m_pUnk54;         // 0x54
    TUINT8 m_aUnk58[4];             // 0x58
    TUINT16 m_uiUnk5C;              // 0x5C
};

extern AModelInstance *lbl_80135130 __asm__("lbl_80135130");

void AModelInstance::Unk7F026FA8(TBOOL a_bFlag)
{
    if (a_bFlag)
        m_uiUnk5C |= 4;
    else
        m_uiUnk5C &= ~4;
}

void AModelInstance::Unk7F027010(TBOOL a_bFlag)
{
    if (a_bFlag)
        m_uiUnk5C |= 8;
    else
        m_uiUnk5C &= ~8;
}

void AModelInstance::Unk7F02688C(TMatrix44 &a_rOut)
{
    a_rOut = m_pUnk4C->m_TransformObject.m_Matrix;
}


struct TUnk7F027C74Record {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
    const TCHAR *m_szUnk0C;
};

class TUnk7F027C74Table {
public:
    TINT m_iCount;                    // 0x0
    TUnk7F027C74Record *m_pRecords;   // 0x4
};

struct TUnk7F027CFCEntry {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
};

struct TUnk7F027CFCArray {
    TINT m_iCount;
    TUnk7F027CFCEntry m_aEntries[5];

    TINT Unk7F0283A0() __asm__("fn_7F0283A0");
};

class TUnk7F027CFC {
public:
    TBOOL Unk7F0282F4(TINT a_iUnk) __asm__("fn_7F0282F4");
    void Unk7F027C74() __asm__("fn_7F027C74");

    AModelInstance *m_pModel;          // 0x0
    TUINT8 m_aUnk04[0x8];              // 0x4
    TUnk7F027C74Table *m_pUnk0C;       // 0xC
    TUnk7F027CFCArray m_oArray;        // 0x10
};

TINT fn_7F015F04(TINT a_iUnk) __asm__("fn_7F015F04");

TBOOL TUnk7F027CFC::Unk7F0282F4(TINT a_iUnk)
{
    TINT iCount = m_oArray.Unk7F0283A0();
    for (TINT i = 0; i < iCount; i++) {
        TINT iId = m_oArray.m_aEntries[i].m_iUnk08;
        if (iId != -1) {
            TINT iResolved = fn_7F015F04(iId);
            if (iResolved != -1 && iResolved == a_iUnk)
                return TFALSE;
        }
    }
    return TTRUE;
}

void TUnk7F027CFC::Unk7F027C74()
{
    if (m_pUnk0C != TNULL) {
        for (TINT i = 0; i < m_pUnk0C->m_iCount; i++) {
            m_pUnk0C->m_pRecords[i].m_iUnk08 = m_pModel->m_pUnk48->Unk7F028700(m_pUnk0C->m_pRecords[i].m_szUnk0C);
        }
    }
}

void AModelInstance::Unk7F026618(TUnk7F17BC10 *a_pUnk)
{
    m_pUnk4C = a_pUnk;
    TModelInstance *pModelInstance = a_pUnk->m_pModelInstance;
    pModelInstance->m_fnCustomRenderCb = fn_7F0289B8;
    pModelInstance->m_pCustomRenderCbUserData = this;
    m_pUnk48->Unk7F028740(pModelInstance->m_pSkeletonInstance);
    if (m_pUnk44->m_pUnk2C != TNULL) {
        m_pUnk50 = new TUnk7F081F48();
        m_pUnk50->Init(m_pUnk44->m_pUnk2C, a_pUnk);
    }
    if (m_pUnk54 != TNULL)
        m_pUnk54->Unk7F027C74();
}

class TUnk7F0284C4Base {
public:
    ~TUnk7F0284C4Base() { m_iUnk00 = -1; }

    TINT m_iUnk00; // 0x0
};

class TUnk7F0284C4 : public TUnk7F0284C4Base {
public:
    virtual ~TUnk7F0284C4()
    {
        if (m_iUnk15C)
            m_oTTRB1C.Close();
    }
    virtual const TCHAR *Unk7F0285D4() = 0;

    TString8 m_oStr04; // 0x4
    TString8 m_oStr10; // 0x10
    TTRB m_oTTRB1C;    // 0x1C
    TINT m_iUnk15C;    // 0x15C
    TINT m_iUnk160;    // 0x160
    TINT m_iUnk164;    // 0x164
};

class TUnk7F02854C : public TUnk7F0284C4 {
public:
    virtual ~TUnk7F02854C() {}
    virtual const TCHAR *Unk7F0285D4() __asm__("fn_7F0285D4");
};

const TCHAR *TUnk7F02854C::Unk7F0285D4()
{
    return "soundBreakpoints.trb";
}

extern "C" void fn_7F024474() {}
extern "C" void fn_7F024478() {}
