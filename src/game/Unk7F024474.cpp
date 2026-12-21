// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACamera: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ACamera : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ACamera();

    TUINT8 m_aUnk[0x2fc];
};

TDEFINE_CLASS_NORUNTIME(ACamera, TObject, 0x10001, 1);

ACamera::~ACamera() {}

class AModelInstance {
public:
    virtual ~AModelInstance();
    void Unk7F026FA8(TBOOL a_bFlag);
    void Unk7F027010(TBOOL a_bFlag);

    TUINT8 m_aUnk[0x5C];
    TUINT16 m_uiUnk5C;
};

void AModelInstance::Unk7F026FA8(TBOOL a_bFlag)
{
    if (a_bFlag)
        m_uiUnk5C |= 4;
    else
        m_uiUnk5C &= ~4;
}

void AModelInstance::Unk7F027010(TBOOL a_bFlag)
{
    if (a_bFlag)
        m_uiUnk5C |= 8;
    else
        m_uiUnk5C &= ~8;
}
