// Unit 0x7F01C094-0x7F01C5A0: not written yet, but for a template function.

#include <new>
#include "toshi/T2DynamicVector.h"

struct TUnk7F01C508Entry {
    TUINT8 m_aUnk00[0x208]; // 0x00
};

template <>
void T2DynamicVector<TUnk7F01C508Entry>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((TUnk7F01C508Entry *)m_poElements + i)->~TUnk7F01C508Entry();
    m_iNumElements = 0;
}
