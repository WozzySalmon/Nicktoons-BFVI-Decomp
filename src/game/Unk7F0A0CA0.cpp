#include <new>
#include "toshi/Defines.h"
#include "toshi/TRandom.h"
#include "toshi/TArray.h"

extern TINT lbl_80135344 __asm__("lbl_80135344");
extern TINT lbl_80135348 __asm__("lbl_80135348");

TRandom lbl_800CCE24;

template <class T>
struct TBufferHash;

template <>
struct TBufferHash<TFLOAT> {
    static TINT GetShift() { return lbl_80135344; }
    static TINT GetMask() { return lbl_80135348; }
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

struct TUnk7F0A0CA0Data {
    TUINT8 m_aUnk00[0xC];
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
};

struct TUnk7F0A0CA0Owner {
    TUINT8 m_aUnk00[0x90];
    TSharedBuffer<TFLOAT, 32> m_oBuffer;

    TSharedBuffer<TFLOAT, 32> &GetBuffer() { return m_oBuffer; }
};

extern TUnk7F0A0CA0Owner *lbl_801353DC __asm__("lbl_801353DC");

class TUnk7F0A0CA0 {
public:
    static void Unk7F0A0CA0(TSharedBuffer<TFLOAT, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd, TUnk7F0A0CA0Data *a_pData);
    static void Unk7F0A0CE0(TSharedBuffer<TFLOAT, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd, TUnk7F0A0CA0Data *a_pData);
    static void Unk7F0A0DF0(TSharedBuffer<TFLOAT, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd, TUnk7F0A0CA0Data *a_pData);
};

void TUnk7F0A0CA0::Unk7F0A0CA0(TSharedBuffer<TFLOAT, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd, TUnk7F0A0CA0Data *a_pData)
{
    TFLOAT fValue = a_pData->m_fUnk0C;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = fValue;
}

void TUnk7F0A0CA0::Unk7F0A0CE0(TSharedBuffer<TFLOAT, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd, TUnk7F0A0CA0Data *a_pData)
{
    TFLOAT fLower = a_pData->m_fUnk0C;
    TFLOAT fUpper = a_pData->m_fUnk10;
    TFLOAT fRange = fUpper - fLower;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = lbl_800CCE24.GetFloat() * fRange + fLower;
}

void TUnk7F0A0CA0::Unk7F0A0DF0(TSharedBuffer<TFLOAT, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd, TUnk7F0A0CA0Data *a_pData)
{
    TFLOAT fScale = a_pData->m_fUnk0C;
    TUnk7F0A0CA0Owner *pOwner = lbl_801353DC;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = pOwner->GetBuffer().At(i) * fScale;
}
