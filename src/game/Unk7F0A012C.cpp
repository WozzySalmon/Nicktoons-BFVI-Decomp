// Particle keyframe colour/values and the effect pool used by particle
// systems (game/Unk7F0A012C).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TRandom.h"
#include "toshi/TMath.h"
#include "toshi/TArray.h"

extern TINT lbl_8013534C __asm__("lbl_8013534C");
extern TINT lbl_80135350 __asm__("lbl_80135350");

TRandom lbl_800CCD90;

class TGenericParticlesSettings {
public:
    static TUINT32 ConvertColourToSKUColour(TUINT32 a_uiColour) __asm__("fn_7F09E480");
};

class TUnk7F09FD08 {
public:
    TBOOL Update(TFLOAT a_fDeltaTime) __asm__("fn_7F09FDBC");
    void Unk7F09FFF4() __asm__("fn_7F09FFF4");

    TUINT8 m_aUnk00[0x13C];
    TUnk7F09FD08 *m_pUnk13C; // 0x13C
    TUnk7F09FD08 *m_pUnk140; // 0x140
    TUINT8 m_aUnk144[0xC];
};

class TUnk7F09FC5C {
public:
    const TCHAR *m_szName; // 0x00
    TUINT8 m_aUnk04[4];
    TUINT8 m_pUnk08[8];
};

class TUnk7F0A012CEffectTable {
public:
    TINT m_iCount;                    // 0x00
    TUnk7F09FC5C **m_apItems;         // 0x04
    TINT m_iUnk08;                    // 0x08
    TUnk7F09FD08 **m_apUnk0C;         // 0x0C
};

class TUnk7F0A012CPool {
public:
    void Unk7F0A0364();
    void Unk7F0A0378();
    void Unk7F0A0470(TUnk7F09FD08 *a_pObj);
    void Unk7F0A05B8(TFLOAT a_fDeltaTime);
    TUnk7F09FC5C *Unk7F0A06AC(TINT a_iIndex);
    void Unk7F0A0544(TUnk7F09FD08 *a_pObj) __asm__("fn_7F0A0544");

    TINT m_iCount;                     // 0x00
    TUnk7F0A012CEffectTable *m_pUnk04; // 0x04
    TUnk7F09FD08 *m_pUnk08;            // 0x08
    TUnk7F09FD08 *m_pUnk0C;            // 0x0C
    TUnk7F09FD08 *m_pUnk10;            // 0x10
    TUnk7F09FD08 *m_pUnk14;            // 0x14
    TINT m_iUnk18;                     // 0x18
};

void TUnk7F0A012CPool::Unk7F0A0364()
{
    m_pUnk04 = TNULL;
    m_pUnk0C = TNULL;
    m_pUnk10 = TNULL;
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

TUnk7F09FC5C *TUnk7F0A012CPool::Unk7F0A06AC(TINT a_iIndex)
{
    if (a_iIndex < 0 || a_iIndex >= m_pUnk04->m_iCount)
        return TNULL;
    return m_pUnk04->m_apItems[a_iIndex];
}

union TUnk7F0A012CColour {
    TUINT32 m_uiColour;
    TUINT8 m_aBytes[4];
};

class TUnk7F0A012CKeyframeData {
public:
    void Unk7F0A090C();
    void Unk7F0A0940();

    TUINT8 m_aUnk00[0xC];
    TUnk7F0A012CColour m_oColour0; // 0x0C
    TUnk7F0A012CColour m_oColour1; // 0x10
    TUINT8 m_aUnk14[0x20];
};

void TUnk7F0A012CKeyframeData::Unk7F0A090C()
{
    m_oColour0.m_uiColour = TGenericParticlesSettings::ConvertColourToSKUColour(m_oColour0.m_uiColour);
}

void TUnk7F0A012CKeyframeData::Unk7F0A0940()
{
    m_oColour0.m_uiColour = TGenericParticlesSettings::ConvertColourToSKUColour(m_oColour0.m_uiColour);
    m_oColour1.m_uiColour = TGenericParticlesSettings::ConvertColourToSKUColour(m_oColour1.m_uiColour);
}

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

class TParticleKeyframeColour {
public:
    static void Unk7F0A0980(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData);
    static void Unk7F0A09C0(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd,
                            TUnk7F0A012CKeyframeData *a_pData);
};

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
