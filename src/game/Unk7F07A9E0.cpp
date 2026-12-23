#include <new>
#include "toshi/Defines.h"

class TUnk7F07A9E0 {
public:
    void Unk7F07AAEC(void *a_pUnk);
    TUINT8 m_aUnk00[0xC4];
    void *m_pUnkC4;
    TUINT8 m_aUnkC8[0x08];
    TINT m_iUnkD0;
};

void TUnk7F07A9E0::Unk7F07AAEC(void *a_pUnk)
{
    if (m_pUnkC4 == TNULL)
        m_iUnkD0 = 1;
    m_pUnkC4 = a_pUnk;
}
