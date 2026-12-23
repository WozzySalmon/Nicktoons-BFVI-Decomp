// Registers class AProp.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TPropFlags.h"
#include "toshi/TSkeleton.h"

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

class AVisibleEntity : public TObject {
public:
    static TClass ms_oClass;
    virtual ~AVisibleEntity();
    virtual void Unk7F0CC0A4(TFLOAT a_fUnk) __asm__("fn_7F0CC0A4");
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
    void Unk7F0C211C() __asm__("fn_7F0C211C");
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
    virtual TINT Unk7F07A984() __asm__("PreFilterSweptSpherePoly__17ACollisionFunctorRC8TVector4");
    virtual TINT Unk7F07A98C() __asm__("PreFilterSpherePoly__17ACollisionFunctorRC8TVector4");
    virtual TINT Unk7F07A994() __asm__("PreFilterAABBPoly__17ACollisionFunctorRC8TVector4");
    virtual TBOOL Unk7F0CA8C4() __asm__("fn_7F0CA8C4");
    virtual void Unk7F0CA89C(const TString8 &a_rName);
    virtual TINT Unk7F086CEC() __asm__("HitIgnorableObject__17ACollisionFunctorP12TUnk7F082750");
    virtual void Unk7F07A9A8() __asm__("AABBSweptHitPoly__17ACollisionFunctorPC8TVector4f");
    virtual ~TUnk7F0CA7E8();

    TCHAR m_szName[0x4c];   // 0x04
};

// Part of AProp, at 0x120.
class TUnk7F0CB8DC {
public:
    void Unk7F0CB8DC() __asm__("fn_7F0CB8DC");

    TUINT8 m_aUnk00[0x10];
};

class AProp : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    TUnk7F0CB8DC m_oUnk120;  // 0x120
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
    AVisibleEntity::Unk7F0C211C();
}

void AProp::Unk7F0CAAF0()
{
    m_oUnk120.Unk7F0CB8DC();
}

void AProp::Unk7F0CB0C4(TFLOAT a_fDelta)
{
    AVisibleEntity::Unk7F0CC0A4(a_fDelta);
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
