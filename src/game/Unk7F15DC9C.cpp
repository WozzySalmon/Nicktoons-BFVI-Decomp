// Unit 0x7F15DC9C-0x7F15DDE0: AProjectile, the base of AGenericProjectile
// (game/Unk7F15C448.cpp), which implements its three pure virtual functions.
#include <new>
#include "toshi/TObject.h"

class AProjectile : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectile() {}

    virtual void Unk7F15CD84(TObject *a_pUnk) = 0;
    virtual void Unk7F15CF50(TFLOAT a_fUnk) = 0;
    virtual void Unk7F15D2D4(TINT a_iUnk) = 0;

    TUINT8 m_aUnk[0x4];
};

TDEFINE_CLASS_NORUNTIME(AProjectile, TObject, 0x0, 1);
