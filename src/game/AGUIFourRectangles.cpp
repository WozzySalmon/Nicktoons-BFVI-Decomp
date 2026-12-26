// Unit 0x7F021F64-0x7F02205C: AGUIFourRectangles, a GUI element made of four others.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/T2GUIRectangle.h"

inline T2GUIRectangle &GetElement(T2GUIRectangle *a_pElements, TINT a_iIndex) { return a_pElements[a_iIndex]; }

class AGUIFourRectangles : public T2GUIElement {
public:
    virtual ~AGUIFourRectangles();
    TFLOAT UnkStripped(TBOOL a_bValue) TSTRIPPED; // removed by the linker; its constants are left

    T2GUIRectangle m_aElements[4]; // 0x54
};

struct AUnsetIndex {
    TINT m_iValue;
    AUnsetIndex() : m_iValue(-1) {}
};

AUnsetIndex g_oUnsetIndex;

TFLOAT AGUIFourRectangles::UnkStripped(TBOOL a_bValue)
{
    if (a_bValue)
        return 8.0f;
    return 4.0f;
}

AGUIFourRectangles::~AGUIFourRectangles()
{
    for (TINT i = 0; i < 4; i++)
        GetElement(m_aElements, i).RemoveSelf();
}
