// Unit 0x7F021F64-0x7F02205C: TUnk7F021F64, a GUI element made of four others.
#include <new>
#include "toshi/TRenderName.h"
#include "game/T2GUIRectangle.h"

inline T2GUIRectangle &GetElement(T2GUIRectangle *a_pElements, TINT a_iIndex) { return a_pElements[a_iIndex]; }

class TUnk7F021F64 : public T2GUIElement {
public:
    virtual ~TUnk7F021F64();
    TFLOAT UnkStripped(TBOOL a_bUnk) TSTRIPPED; // removed by the linker; its constants are left

    T2GUIRectangle m_aElements[4]; // 0x54
};

struct TUnk7F02200CInit {
    TINT m_iValue;
    TUnk7F02200CInit() : m_iValue(-1) {}
};

TUnk7F02200CInit lbl_801361A8;

TFLOAT TUnk7F021F64::UnkStripped(TBOOL a_bUnk)
{
    if (a_bUnk)
        return 8.0f;
    return 4.0f;
}

TUnk7F021F64::~TUnk7F021F64()
{
    for (TINT i = 0; i < 4; i++)
        GetElement(m_aElements, i).RemoveSelf();
}
