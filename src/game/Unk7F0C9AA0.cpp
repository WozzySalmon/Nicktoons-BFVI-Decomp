// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProp: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class TAnimation;
class TModelAnimInterface;
class TUnk7F12165CInner;
class TUnk7F12165CObj;
class TUnk7F0CB138;

struct TAnimFrame {
    TUINT8 m_aUnk[0x28];
    TFLOAT m_fUnk28;
    TUINT8 m_aUnk2C[4];
};

struct TAnimData2 {
    TUINT8 m_aUnk[0x38];
    TAnimFrame *m_pUnk38;
};

struct TAnimData {
    TUINT8 m_aUnk[8];
    TAnimData2 *m_pUnk08;
};

class TAnimation {
public:
    void Unk7F17B4FC(TFLOAT a_fTime) __asm__("fn_7F17B4FC");

    TUINT8 m_aUnk0[8];
    TAnimData *m_pUnk08;
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[6];
    TINT m_iUnk14;
    TUINT8 m_aUnk18[0xc];
    TFLOAT m_fUnk24;
};

class TModelAnimInterface {
public:
    TAnimation *Unk7F0286CC(TINT16 a_iAnim) __asm__("fn_7F0286CC");
    TAnimation *Unk7F028614(TINT16 a_iAnim, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fBlendOut) __asm__("fn_7F028614");
    void Unk7F028674(TINT16 a_iAnim, TFLOAT a_fTime) __asm__("fn_7F028674");
    void Unk7F02885C(TFLOAT a_fTime) __asm__("fn_7F02885C");
};

class TUnk7F12165CInner {
public:
    TUINT8 m_aUnk[0x48];
    TModelAnimInterface *m_pUnk48;
};

class TUnk7F12165CObj {
public:
    TUINT8 m_aUnk[0xc];
    TUnk7F12165CInner *m_pUnk0C;
};

struct TPropFlags {
    TUINT32 m_uiFlags;
};

class AVisibleEntity : public TObject {
public:
    static TClass ms_oClass;
    virtual ~AVisibleEntity();
    virtual void Unk7F0CC0A4(TFLOAT a_fUnk);
    virtual void Unk7F0CC204(TINT a_iUnk);
    virtual void Unk7F0CBEE0();
    virtual void Unk7F0C27F4();
    virtual void Destroy();
    virtual void OnDataLoad();
    virtual void Unk7F0C23A4(void *a_pUnk);
    virtual void Unk7F0C27FC();
    virtual void Unk7F0CC2B0();
    virtual void Unk7F0C2838(const TVector4 &a_rcVec);
    virtual void Unk7F0C2870();
    virtual void Unk7F0C289C(const TVector4 &a_rcVec);
    virtual TUnk7F12165CObj *Unk7F0CC3F0();
    void Unk7F0C2284(TVector4 a_oVec) __asm__("fn_7F0C2284");

    TUINT8 m_aUnk04[0x3c];
    TVector4 m_oPos40;
    TVector4 m_oVec50;
    TUINT8 m_aUnk60[8];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[4];
    TPropFlags *m_pFlags70;
    TUINT8 m_aUnk74[0xac];
};

class TUnk7F0CB138 {
public:
    TUINT8 m_aUnk0[0x10];
    TVector4 m_oVec10;
    TVector4 m_oVec20;
    TUINT8 m_aUnk30[0x50];
    TUINT32 m_uiFlags80;
    void *m_pUnk84;
    TUINT8 m_aUnk88[4];
    TINT m_iUnk8C;
    TUINT8 m_aUnk90[0x40];
};

class TUnkEntry7F0C9FFC;

class TUnk7F0C9FFC {
public:
    struct TEntry {
        TUINT8 m_aUnk[0x60];
    };

    TINT m_iCount;          // 0x00
    TUINT8 m_aUnk4[0x0c];   // 0x04
    TEntry m_aEntries[5];   // 0x10

    TINT Unk7F0CA6EC();
    TEntry *Unk7F0CA6F4();
};

class TUnk7F0CA7E8 : public TObject {
public:
    virtual TBOOL Unk7F0CA81C() __asm__("fn_7F0CA81C");
    virtual TINT Unk7F07A984() __asm__("Unk1__12TUnk7F07A97C");
    virtual TINT Unk7F07A98C() __asm__("Unk2__12TUnk7F07A97C");
    virtual TINT Unk7F07A994() __asm__("Unk3__12TUnk7F07A97C");
    virtual TBOOL Unk7F0CA8C4() __asm__("fn_7F0CA8C4");
    virtual void Unk7F0CA89C(const TString8 &a_rName);
    virtual TINT Unk7F086CEC() __asm__("Unk7F086CEC__12TUnk7F086D28");
    virtual void Unk7F07A9A8() __asm__("Unk7__12TUnk7F07A97C");
    virtual ~TUnk7F0CA7E8();

    TCHAR m_szName[0x4c];   // 0x04
};

class AProp : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    TUINT8 m_aUnk120[0x10];  // 0x120
    TUINT8 *m_pUnk130;       // 0x130
    TINT m_iUnk134;          // 0x134
    TUnk7F0CB138 *m_pUnk138; // 0x138
    TINT m_iUnk13c;          // 0x13c

    virtual void *Unk7F0CB45C() { return m_pUnk138; }
    virtual void *Unk7F0CB464() { return m_pUnk130; }
    virtual TINT Unk7F0CB46C() { return 0; }

    virtual void Unk7F0CAA60();
    virtual void Unk7F0CAAF0();
    virtual void Unk7F0CB0C4(TFLOAT a_fDelta);
    virtual void Unk7F0CACCC(TVector4 a_oVec);
};

void fn_7F0C211C(void *a_pThis) __asm__("fn_7F0C211C");
void fn_7F0CB8DC(void *a_pThis) __asm__("fn_7F0CB8DC");
void fn_7F0CC0A4(void *a_pThis, TFLOAT a_fDelta) __asm__("fn_7F0CC0A4");
void *fn_80009380(void *a_pDst, const void *a_pSrc) __asm__("strcpy");

TDEFINE_CLASS_NORUNTIME(AProp, AVisibleEntity, 0x0, 1);

TINT TUnk7F0C9FFC::Unk7F0CA6EC()
{
    return 5;
}

TUnk7F0C9FFC::TEntry *TUnk7F0C9FFC::Unk7F0CA6F4()
{
    return &m_aEntries[m_iCount++];
}

void TUnk7F0CA7E8::Unk7F0CA89C(const TString8 &a_rName)
{
    fn_80009380(m_szName, a_rName.m_pBuffer);
}

void AProp::Unk7F0CAA60()
{
    fn_7F0C211C(this);
}

void AProp::Unk7F0CAAF0()
{
    fn_7F0CB8DC(m_aUnk120);
}

void AProp::Unk7F0CB0C4(TFLOAT a_fDelta)
{
    fn_7F0CC0A4(this, a_fDelta);
}

void AProp::Unk7F0CACCC(TVector4 a_oVec)
{
    Unk7F0C2284(a_oVec);
    m_fUnk68 = a_oVec.Magnitude();
    TUnk7F0CB138 *pData = m_pUnk138;
    pData->m_oVec20 = a_oVec;
    pData->m_uiFlags80 |= 6;
    m_pUnk138->m_iUnk8C = -0xb1;
}
