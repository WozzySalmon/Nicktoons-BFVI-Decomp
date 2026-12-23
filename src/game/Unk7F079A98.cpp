#include <new>
#include "toshi/TTextureNames.h"
#include "game/TUnk7F0703CC.h"

class TUnk7F079A98 : public TUnk7F18BD34 {
public:
    virtual ~TUnk7F079A98();

    TUnk7F0703CC m_oUnk54;  // 0x54
    TUnk7F0703CC m_oUnk1C0; // 0x1C0
    TUnk7F0701C0 m_oUnk32C; // 0x32C
};

TUnk7F079A98::~TUnk7F079A98()
{
    m_oUnk1C0.RemoveSelf();
    m_oUnk32C.RemoveSelf();
    m_oUnk54.RemoveSelf();
}
