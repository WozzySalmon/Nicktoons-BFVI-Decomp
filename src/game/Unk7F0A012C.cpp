// Particle keyframe colour/values and the effect pool used by particle
// systems (game/Unk7F0A012C).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TRandom.h"
#include "toshi/TMath.h"
#include "toshi/TArray.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"

extern TINT lbl_8013534C __asm__("lbl_8013534C");
extern TINT lbl_80135350 __asm__("lbl_80135350");

TRandom lbl_800CCD90;

class TGenericParticlesSettings {
public:
    static TUINT32 ConvertColourToSKUColour(TUINT32 a_uiColour) __asm__("fn_7F09E480");
};

class TUnk7F09E488 {
public:
    void Unk7F09E488() __asm__("fn_7F09E488");
};

class TUnk7F09FC5C;

class TUnk7F09FD08 {
public:
    TUnk7F09FD08() __asm__("fn_7F09FD08");
    void Init(TUnk7F09FC5C *a_pDesc) __asm__("fn_7F09FD40");
    TBOOL Update(TFLOAT a_fDeltaTime) __asm__("fn_7F09FDBC");
    void Unk7F09FFF4() __asm__("Unk7F09FFF4__12TUnk7F09FD08");

    TUINT8 m_aUnk00[0x40];
    TUnk7F09FC5C *m_pDesc;      // 0x40
    TUINT8 m_aUnk44[0xF8];      // 0x44..0x13B
    TUnk7F09FD08 *m_pUnk13C;    // 0x13C
    TUnk7F09FD08 *m_pUnk140;    // 0x140
    TUINT8 m_aUnk144[0xC];
};

class TUnk7F09FC5C {
public:
    void Unk7F09FC5C() __asm__("fn_7F09FC5C");

    const TCHAR *m_szName; // 0x00
    TUINT8 m_aUnk04[2];    // 0x04
    TUINT16 m_uiUnk06;     // 0x06
    TUINT8 m_pUnk08[8];    // 0x08
};

class TUnk7F0A012CEffectTable {
public:
    TINT m_iCount;                     // 0x00
    TUnk7F09FC5C **m_apItems;          // 0x04
    TINT m_iUnk08;                     // 0x08
    TUnk7F09E488 **m_apUnk0C;          // 0x0C
};

class TUnk7F0A012CPool {
public:
    TUnk7F0A012CPool(TINT a_iCount) __asm__("fn_7F0A012C");
    ~TUnk7F0A012CPool();
    void Unk7F0A0208(TTRB *a_pTRB) __asm__("fn_7F0A0208");
    void Unk7F0A0364();
    void Unk7F0A0378();
    void Unk7F0A03D0() __asm__("fn_7F0A03D0");
    TUnk7F09FD08 *Unk7F0A04AC(TUnk7F09FC5C *a_pDesc) __asm__("fn_7F0A04AC");
    void Unk7F0A0470(TUnk7F09FD08 *a_pObj);
    void Unk7F0A0544(TUnk7F09FD08 *a_pObj) __asm__("fn_7F0A0544");
    void Unk7F0A05B8(TFLOAT a_fDeltaTime);
    TINT Unk7F0A0624(const TCHAR *a_szName) __asm__("fn_7F0A0624");
    TUnk7F09FC5C *Unk7F0A06AC(TINT a_iIndex);

    TINT m_iCount;                     // 0x00
    TUnk7F0A012CEffectTable *m_pUnk04; // 0x04
    TUnk7F09FD08 *m_pUnk08;            // 0x08
    TUnk7F09FD08 *m_pUnk0C;            // 0x0C
    TUnk7F09FD08 *m_pUnk10;            // 0x10
    TUnk7F09FD08 *m_pUnk14;            // 0x14
    TINT m_iUnk18;                     // 0x18
};

union TUnk7F0A012CColour {
    TUINT32 m_uiColour;
    TUINT8 m_aBytes[4];
};

class TUnk7F0A012CKeyframeData {
public:
    void Unk7F0A090C();
    void Unk7F0A0940();

    TUINT8 m_aUnk00[4];
    TUINT32 m_iUnk04;        // 0x04
    TUINT8 m_aUnk08[4];      // 0x08
    TUnk7F0A012CColour m_oColour0; // 0x0C
    TUnk7F0A012CColour m_oColour1; // 0x10
    TUINT8 m_aUnk14[0x20];
};

template <class T>
struct TBufferHash;

template <>
struct TBufferHash<TUINT32> {
    static TINT GetShift() { return lbl_8013534C; }
    static TINT GetMask() { return lbl_80135350; }
};

template <class T, TINT BUFSIZE>
class TSharedBuffer {
public:
    class TNode {
    public:
        T &GetElement(TINT a_iIndex) { return m_aElements[a_iIndex]; }
        T m_aElements[BUFSIZE];
    };

    T &At(TINT a_iIndex)
    {
        TINT iSubIndex = a_iIndex & TBufferHash<T>::GetMask();
        TINT iMainIndex = a_iIndex >> TBufferHash<T>::GetShift();
        return m_oArray[iMainIndex]->GetElement(iSubIndex);
    }

    TArray<TNode *> m_oArray;
};

class TUnk7F0A0EE0Data;

class TUnk7F0A0EE0 {
public:
    static void Unk7F0A0EE0(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A0EE0Data *a_pData);
    static void Unk7F0A0F20(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A0EE0Data *a_pData);
};

class TUnk7F0A0CA0 {
public:
    static void Unk7F0A0CA0(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("Unk7F0A0CA0__12TUnk7F0A0CA0Pt13TSharedBuffer2Zfi32iiP16TUnk7F0A0CA0Data");
    static void Unk7F0A0CE0(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("Unk7F0A0CE0__12TUnk7F0A0CA0Pt13TSharedBuffer2Zfi32iiP16TUnk7F0A0CA0Data");
    static void Unk7F0A0DF0(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("Unk7F0A0DF0__12TUnk7F0A0CA0Pt13TSharedBuffer2Zfi32iiP16TUnk7F0A0CA0Data");
};

class TUnk7F0A116C {
public:
    static void Unk7F0A116C(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("Unk7F0A116C__12TUnk7F0A116CiiP17TUnk7F0A116CParam");
    static void Unk7F0A1208(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("Unk7F0A1208__12TUnk7F0A116CiiP17TUnk7F0A116CParam");
    static void Unk7F0A1458(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("fn_7F0A1458");
    static void Unk7F0A1624(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("fn_7F0A1624");
    static void Unk7F0A1858(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("fn_7F0A1858");
    static void Unk7F0A1A2C(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("fn_7F0A1A2C");
    static void Unk7F0A1B8C(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("fn_7F0A1B8C");
    static void Unk7F0A1D80(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("Unk7F0A1D80__12TUnk7F0A116CiiP17TUnk7F0A116CParam");
    static void Unk7F0A2338(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("fn_7F0A2338");
    static void Unk7F0A240C(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("fn_7F0A240C");
    static void Unk7F0A24D4(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("fn_7F0A24D4");
    static void Unk7F0A270C(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData) __asm__("Unk7F0A270C__12TUnk7F0A116CiiP17TUnk7F0A116CParam");
};

class TParticleKeyframeColour {
public:
    static void Unk7F0A0980(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData);
    static void Unk7F0A09C0(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData);
};

typedef void (*TUnk7F0A012CCallback)(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                                     TUnk7F0A012CKeyframeData *a_pData);

class TUnk7F0A012CProperty {
public:
    void Unk7F0A06DC() __asm__("fn_7F0A06DC");

    TUnk7F0A012CCallback m_fnUnk00;    // 0x00
    TUnk7F0A012CKeyframeData *m_pData; // 0x04
};

void TUnk7F0A012CPool::Unk7F0A0364()
{
    m_pUnk04 = TNULL;
    m_pUnk0C = TNULL;
    m_pUnk10 = TNULL;
}

TUnk7F0A012CPool::TUnk7F0A012CPool(TINT a_iCount)
{
    m_iCount = a_iCount;
    m_pUnk04 = TNULL;
    m_pUnk08 = new TUnk7F09FD08[a_iCount];
    m_pUnk0C = TNULL;
    m_pUnk10 = TNULL;
    m_iUnk18 = 0;
}

TUnk7F0A012CPool::~TUnk7F0A012CPool()
{
    if (m_pUnk08 != TNULL)
        TFree(m_pUnk08);
}

void TUnk7F0A012CPool::Unk7F0A0208(TTRB *a_pTRB)
{
    m_pUnk04 = (TUnk7F0A012CEffectTable *)a_pTRB->GetSymbolAddress("EffectManager");
    for (TINT i = 0; i < m_pUnk04->m_iUnk08; i++)
        m_pUnk04->m_apUnk0C[i]->Unk7F09E488();
    for (TINT i = 0; i < m_pUnk04->m_iCount; i++)
        m_pUnk04->m_apItems[i]->Unk7F09FC5C();
    for (TINT i = 0; i < m_iCount - 1; i++)
        m_pUnk08[i].m_pUnk13C = &m_pUnk08[i] + 1;
    for (TINT i = 1; i < m_iCount; i++)
        m_pUnk08[i].m_pUnk140 = &m_pUnk08[i] - 1;
    m_pUnk08[0].m_pUnk140 = TNULL;
    m_pUnk08[m_iCount - 1].m_pUnk13C = TNULL;
    m_pUnk10 = TNULL;
    m_pUnk14 = TNULL;
    m_pUnk0C = m_pUnk08;
}

void TUnk7F0A012CPool::Unk7F0A0378()
{
    TUnk7F09FD08 *pObj = m_pUnk10;
    while (pObj != TNULL) {
        TUnk7F09FD08 *pNext = pObj->m_pUnk13C;
        pObj->Unk7F09FFF4();
        pObj = pNext;
    }
    Unk7F0A05B8(0.0f);
}

void TUnk7F0A012CPool::Unk7F0A03D0()
{
    if (m_iUnk18 != 0) {
        TUnk7F09FD08 *pObj = m_pUnk10;
        while (pObj != TNULL) {
            if (pObj->m_pDesc->m_uiUnk06 != 0) {
                pObj->Unk7F09FFF4();
                Unk7F0A0544(pObj);
                return;
            }
            pObj = pObj->m_pUnk13C;
        }
        m_iUnk18 = 0;
    }
}

TUnk7F09FD08 *TUnk7F0A012CPool::Unk7F0A04AC(TUnk7F09FC5C *a_pDesc)
{
    TUnk7F09FD08 *pObj = m_pUnk0C;
    if (pObj == TNULL)
        return TNULL;
    m_pUnk0C = pObj->m_pUnk13C;
    pObj->Init(a_pDesc);
    Unk7F0A0470(pObj);
    m_iUnk18 = m_iUnk18 || a_pDesc->m_uiUnk06;
    return pObj;
}

void TUnk7F0A012CPool::Unk7F0A0470(TUnk7F09FD08 *a_pObj)
{
    if (m_pUnk14 == TNULL) {
        a_pObj->m_pUnk140 = TNULL;
        a_pObj->m_pUnk13C = TNULL;
        m_pUnk10 = a_pObj;
        m_pUnk14 = a_pObj;
    } else {
        a_pObj->m_pUnk140 = m_pUnk14;
        m_pUnk14->m_pUnk13C = a_pObj;
        a_pObj->m_pUnk13C = TNULL;
        m_pUnk14 = a_pObj;
    }
}

void TUnk7F0A012CPool::Unk7F0A0544(TUnk7F09FD08 *a_pObj)
{
    if (a_pObj->m_pUnk140 != TNULL)
        a_pObj->m_pUnk140->m_pUnk13C = a_pObj->m_pUnk13C;
    if (a_pObj->m_pUnk13C != TNULL)
        a_pObj->m_pUnk13C->m_pUnk140 = a_pObj->m_pUnk140;
    if (m_pUnk10 == a_pObj)
        m_pUnk10 = a_pObj->m_pUnk13C;
    if (m_pUnk14 == a_pObj)
        m_pUnk14 = a_pObj->m_pUnk140;
    TUnk7F09FD08 *pNext = m_pUnk0C;
    a_pObj->m_pUnk13C = pNext;
    if (pNext != TNULL)
        pNext->m_pUnk140 = a_pObj;
    m_pUnk0C = a_pObj;
    a_pObj->m_pUnk140 = TNULL;
}

void TUnk7F0A012CPool::Unk7F0A05B8(TFLOAT a_fDeltaTime)
{
    TUnk7F09FD08 *pObj = m_pUnk10;
    while (pObj != TNULL) {
        TUnk7F09FD08 *pNext = pObj->m_pUnk13C;
        if (!pObj->Update(a_fDeltaTime)) {
            Unk7F0A0544(pObj);
        }
        pObj = pNext;
    }
}

TINT TUnk7F0A012CPool::Unk7F0A0624(const TCHAR *a_szName)
{
    for (TINT i = 0; i < m_pUnk04->m_iCount; i++) {
        if (TStringManager::String8CompareNoCase(m_pUnk04->m_apItems[i]->m_szName, a_szName, -1) == 0)
            return i;
    }
    return -1;
}

TUnk7F09FC5C *TUnk7F0A012CPool::Unk7F0A06AC(TINT a_iIndex)
{
    if (a_iIndex < 0 || a_iIndex >= m_pUnk04->m_iCount)
        return TNULL;
    return m_pUnk04->m_apItems[a_iIndex];
}

void TUnk7F0A012CProperty::Unk7F0A06DC()
{
    TUnk7F0A012CKeyframeData *pData = m_pData;
    switch (pData->m_iUnk04) {
    case 0:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A116C;
        break;
    case 1:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A1208;
        break;
    case 2:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A1458;
        break;
    case 3:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A2338;
        break;
    case 4:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A240C;
        break;
    case 5:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A24D4;
        break;
    case 6:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A270C;
        break;
    case 7:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A1624;
        break;
    case 8:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A1458;
        break;
    case 9:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A1D80;
        break;
    case 0xA:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A1858;
        break;
    case 0xB:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A1A2C;
        break;
    case 0xC:
        m_fnUnk00 = TUnk7F0A116C::Unk7F0A1B8C;
        break;
    case 0xD:
        m_fnUnk00 = TUnk7F0A0CA0::Unk7F0A0CA0;
        break;
    case 0xE:
        m_fnUnk00 = TUnk7F0A0CA0::Unk7F0A0CE0;
        break;
    case 0xF:
        m_fnUnk00 = TUnk7F0A0CA0::Unk7F0A0DF0;
        break;
    case 0x10:
        m_fnUnk00 = (TUnk7F0A012CCallback)TUnk7F0A0EE0::Unk7F0A0EE0;
        break;
    case 0x11:
        m_fnUnk00 = (TUnk7F0A012CCallback)TUnk7F0A0EE0::Unk7F0A0F20;
        break;
    case 0x12:
        m_fnUnk00 = TParticleKeyframeColour::Unk7F0A0980;
        pData->Unk7F0A090C();
        break;
    case 0x13:
        m_fnUnk00 = TParticleKeyframeColour::Unk7F0A09C0;
        pData->Unk7F0A0940();
        break;
    }
}

void TUnk7F0A012CKeyframeData::Unk7F0A090C()
{
    m_oColour0.m_uiColour = TGenericParticlesSettings::ConvertColourToSKUColour(m_oColour0.m_uiColour);
}

void TUnk7F0A012CKeyframeData::Unk7F0A0940()
{
    m_oColour0.m_uiColour = TGenericParticlesSettings::ConvertColourToSKUColour(m_oColour0.m_uiColour);
    m_oColour1.m_uiColour = TGenericParticlesSettings::ConvertColourToSKUColour(m_oColour1.m_uiColour);
}

void TParticleKeyframeColour::Unk7F0A0980(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart,
                                          TINT a_iEnd, TUnk7F0A012CKeyframeData *a_pData)
{
    TUINT32 uiColour = a_pData->m_oColour0.m_uiColour;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = uiColour;
}

void TParticleKeyframeColour::Unk7F0A09C0(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart,
                                          TINT a_iEnd, TUnk7F0A012CKeyframeData *a_pData)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TFLOAT fRandom = lbl_800CCD90.GetFloat();
        TUnk7F0A012CColour oColour;
        oColour.m_aBytes[0] = (TUINT8)TMath::Lerp((TFLOAT)a_pData->m_oColour0.m_aBytes[0],
                                                  (TFLOAT)a_pData->m_oColour1.m_aBytes[0], fRandom);
        oColour.m_aBytes[1] = (TUINT8)TMath::Lerp((TFLOAT)a_pData->m_oColour0.m_aBytes[1],
                                                  (TFLOAT)a_pData->m_oColour1.m_aBytes[1], fRandom);
        oColour.m_aBytes[2] = (TUINT8)TMath::Lerp((TFLOAT)a_pData->m_oColour0.m_aBytes[2],
                                                  (TFLOAT)a_pData->m_oColour1.m_aBytes[2], fRandom);
        oColour.m_aBytes[3] = (TUINT8)TMath::Lerp((TFLOAT)a_pData->m_oColour0.m_aBytes[3],
                                                  (TFLOAT)a_pData->m_oColour1.m_aBytes[3], fRandom);
        a_pBuffer->At(i) = oColour.m_uiColour;
    }
}
