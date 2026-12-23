// Unit 0x7F1820B0-0x7F183024: draws a model's parts through its portals.
#include <new>
#include "toshi/TPlane.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TSphere.h"

struct TUnk7F1820B0Plane {
    TPlane m_oPlane;
    TINT m_iUnk10;
    TUINT8 m_aUnk14[0xC];
    TUnk7F1820B0Plane() : m_iUnk10(0) {}
};

class TUnk7F1820B0 {
public:
    TUnk7F1820B0();

    TUINT8 m_aUnk00[0x10];
    TUnk7F1820B0Plane m_aPlanes[6];
    TUnk7F1820B0Plane *m_apPlanes[6];
    TINT m_iCount;
};

TUnk7F1820B0::TUnk7F1820B0() : m_iCount(0) {}
