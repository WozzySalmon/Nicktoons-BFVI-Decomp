// Unit 0x7F02A738-0x7F02E010: AGameCamera.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class TUnk7F02CameraParam {
public:
    void SetFloat(const TCHAR *a_szName, TFLOAT a_fValue) __asm__("__11AConsoleVarPCcf");
    void SetInt(const TCHAR *a_szName, TINT a_iValue) __asm__("__11AConsoleVarPCcb");

    TINT m_iType;          // 0x0
    TFLOAT m_fValue;       // 0x4
    const TCHAR *m_szName; // 0x8
};

class ACamera : public TObject {
    TDECLARE_CLASS();

public:
    ACamera() __asm__("__7ACamera");
    virtual ~ACamera();
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F029068");
    virtual void Unk7F029BF0(TINT a_iValue) __asm__("fn_7F029BF0");
    virtual TINT Unk7F029BF4() __asm__("fn_7F029BF4");

    TUINT8 m_aUnk[0x2fc];
};

struct TUnk7F02CameraElem {
    TUINT8 m_aUnk00[0xC];
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TVector4 m_vUnk18;
};

struct TUnk7F02CameraList {
    TINT m_iNumElements;
    TUnk7F02CameraElem *m_pElements;
};

class AGameCamera : public ACamera {
    TDECLARE_CLASS();

public:
    AGameCamera() __asm__("fn_7F02A7A8");
    virtual ~AGameCamera();
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F02B068");
    virtual void Unk7F029BF0(TINT a_iValue) __asm__("fn_7F02DFA8");
    virtual TINT Unk7F029BF4() __asm__("fn_7F02DFB0");
    void Unk7F02D7FC(TFLOAT *a_pfOut, TBOOL a_bFlag);

    TINT m_iUnk300;                    // 0x300
    TUINT8 m_aUnk304[0xC];             // 0x304
    TVector4 m_vUnk310;                // 0x310
    TVector4 m_vUnk320;                // 0x320
    TUINT8 m_aUnk330[0x44];            // 0x330
    TINT m_iUnk374;                    // 0x374
    TFLOAT m_fUnk378;                  // 0x378
    TINT m_iUnk37C;                    // 0x37c
    TINT m_iUnk380;                    // 0x380
    TUINT8 m_aUnk384[0x2C];            // 0x384
    TINT m_iUnk3B0;                    // 0x3b0
    TUINT8 m_aUnk3B4[0x2C];            // 0x3b4
    TUnk7F02CameraElem *m_pUnk3E0;     // 0x3e0
    TINT m_iUnk3E4;                    // 0x3e4
    TINT m_iUnk3E8;                    // 0x3e8
    TFLOAT m_fUnk3EC;                  // 0x3ec
    TINT m_iUnk3F0;                    // 0x3f0
    TFLOAT m_fUnk3F4;                  // 0x3f4
    TUnk7F02CameraElem *m_pUnk3F8;     // 0x3f8
    TINT m_iUnk3FC;                    // 0x3fc
    TUnk7F02CameraParam m_aParams[28]; // 0x400
    TUINT8 *m_pUnk550;                 // 0x550
    TUINT8 *m_pUnk554;                 // 0x554
    TUINT8 *m_pUnk558;                 // 0x558
    TUINT8 *m_pUnk55C;                 // 0x55c
    TUnk7F02CameraList *m_pUnk560;     // 0x560
    TINT m_aUnk564[5];                 // 0x564
    TUINT8 m_aUnk578[8];               // 0x578
};

TClass *AGameCamera::GetClass() const { return &ms_oClass; }
TObject *AGameCamera::CreateTObject() { return (TObject *)new AGameCamera(); }
TObject *AGameCamera::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGameCamera(); }
void AGameCamera::InitialiseClass() {}
void AGameCamera::DeinitialiseClass() {}
TClass AGameCamera::ms_oClass("AGameCamera", &ACamera::ms_oClass, AGameCamera::CreateTObject, AGameCamera::CreateTObjectInPlace,
                       AGameCamera::InitialiseClass, AGameCamera::DeinitialiseClass, 0x10000,
                       sizeof(AGameCamera), 16);

void AGameCamera::Unk7F02D7FC(TFLOAT *a_pfOut, TBOOL a_bFlag)
{
    m_iUnk3FC = 0;
    for (TINT i = 0; i < m_pUnk560->m_iNumElements; i++) {
        if (&m_pUnk560->m_pElements[i] == m_pUnk3E0 && i <= 4)
            m_iUnk3FC = m_aUnk564[i];
    }

    m_vUnk310 = m_vUnk320;
    m_vUnk310.y = m_pUnk3E0->m_vUnk18.y;
    m_vUnk310.Substract(m_pUnk3E0->m_vUnk18);
    m_vUnk310.NormaliseXZ();
    m_vUnk310.Multiply(m_iUnk3FC != 0 ? -m_pUnk3E0->m_fUnk10 : m_pUnk3E0->m_fUnk10);
    m_vUnk310.y += m_pUnk3E0->m_fUnk14;

    if (m_pUnk3F8 != TNULL) {
        TVector4 vLocal = m_vUnk320;
        vLocal.y = m_pUnk3F8->m_vUnk18.y;
        vLocal.Substract(m_pUnk3F8->m_vUnk18);
        vLocal.NormaliseXZ();
        vLocal.Multiply(m_iUnk3FC != 0 ? -m_pUnk3F8->m_fUnk10 : m_pUnk3F8->m_fUnk10);
        vLocal.y += m_pUnk3F8->m_fUnk14;
        TFLOAT fDenom = m_aParams[19].m_fValue;
        TFLOAT fBlend = m_fUnk3F4 / fDenom;
        m_vUnk310.Lerp3(m_vUnk310, vLocal, fBlend);
    }

    if (a_bFlag != TFALSE && m_iUnk3FC == 0) {
        TVector4 vLocal = m_vUnk310;
        vLocal.Normalise();
        vLocal.Multiply(m_pUnk3E0->m_fUnk10 + m_aParams[20].m_fValue);
        m_vUnk310.Lerp3(m_vUnk310, vLocal, m_fUnk378);
    }

    m_vUnk310.Add(m_vUnk320);
    *a_pfOut = m_pUnk3E0->m_fUnk0C;
}
