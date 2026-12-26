// ATucker, a character who only stands there.
#include <new>
#include "game/AEntityTypeData.h"
#include "game/AVisibleEntity.h"

// What Tucker's data file has.
struct ATuckerData {
    const TCHAR *m_szName; // 0x0: the type's name, like "ATucker"; not read
    const TCHAR *m_szModelName; // 0x4
};

class ATucker : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    ATucker();
    virtual ~ATucker();
    virtual void Create();
    virtual const TCHAR *GetModelName();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *ATucker::GetClass() const { return &ms_oClass; }
TObject *ATucker::CreateTObject() { return (TObject *)new ATucker(); }
TObject *ATucker::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATucker(); }
void ATucker::InitialiseClass() {}
void ATucker::DeinitialiseClass() {}
TClass ATucker::ms_oClass("ATucker", &AVisibleEntity::ms_oClass, ATucker::CreateTObject, ATucker::CreateTObjectInPlace,
                       ATucker::InitialiseClass, ATucker::DeinitialiseClass, 0x10000,
                       sizeof(ATucker), 16);

ATucker::ATucker() {}

ATucker::~ATucker() {}

void ATucker::Create()
{
    AVisibleEntity::Create();
    SetState(0);
}

const TCHAR *ATucker::GetModelName()
{
    return ((ATuckerData *)m_pTypeData->m_pMain)->m_szModelName;
}

TFLOAT ATucker::UnkStripped() { return -1.0f; }
