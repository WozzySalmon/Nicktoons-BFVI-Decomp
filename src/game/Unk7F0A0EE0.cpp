// Particle shared-buffer property callbacks (game/Unk7F0A0EE0).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TArray.h"
#include "toshi/TRandom.h"

extern TINT lbl_8013534C __asm__("lbl_8013534C");
extern TINT lbl_80135350 __asm__("lbl_80135350");

TRandom lbl_800CCEB8;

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

struct TUnk7F0A0EE0Data {
    TUINT8 m_aUnk00[0xC];
    TUINT32 m_uiUnk0C;
    TUINT32 m_uiUnk10;
};

class TUnk7F0A0EE0 {
public:
    static void Unk7F0A0EE0(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd, TUnk7F0A0EE0Data *a_pData);
    static void Unk7F0A0F20(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd, TUnk7F0A0EE0Data *a_pData);
};

void TUnk7F0A0EE0::Unk7F0A0EE0(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd, TUnk7F0A0EE0Data *a_pData)
{
    TUINT32 uiValue = a_pData->m_uiUnk0C;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = uiValue;
}

void TUnk7F0A0EE0::Unk7F0A0F20(TSharedBuffer<TUINT32, 32> *a_pBuffer, TINT a_iStart, TINT a_iEnd, TUnk7F0A0EE0Data *a_pData)
{
    TINT iLower = a_pData->m_uiUnk0C;
    TINT iUpper = a_pData->m_uiUnk10;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = lbl_800CCEB8.GetInt(iUpper - iLower) + iLower;
}

