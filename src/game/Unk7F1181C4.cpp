// Unit 0x7F1181C4-0x7F1183D8: ASquidward, Squidward standing in the base camp.
#include <new>
#include "toshi/TObject.h"
#include "game/AVisibleEntity.h"

class ASquidward : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    ASquidward();
    virtual ~ASquidward();

    virtual void Unk7F0C211C();
    virtual const TCHAR *GetModelName();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

struct ASquidwardData {
    TUINT8 m_aUnk00[0x4];
    const TCHAR *m_szModelName; // 0x4
};

TClass *ASquidward::GetClass() const { return &ms_oClass; }
TObject *ASquidward::CreateTObject() { return (TObject *)new ASquidward(); }
TObject *ASquidward::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASquidward(); }
void ASquidward::InitialiseClass() {}
void ASquidward::DeinitialiseClass() {}
TClass ASquidward::ms_oClass("ASquidward", &AVisibleEntity::ms_oClass, ASquidward::CreateTObject, ASquidward::CreateTObjectInPlace,
                       ASquidward::InitialiseClass, ASquidward::DeinitialiseClass, 0x10000,
                       sizeof(ASquidward), 16);

ASquidward::ASquidward() {}

ASquidward::~ASquidward() {}

void ASquidward::Unk7F0C211C()
{
    AVisibleEntity::Unk7F0C211C();
    SetState(0);
}

const TCHAR *ASquidward::GetModelName()
{
    return ((ASquidwardData *)m_pUnk78->m_pUnk14)->m_szModelName;
}

TFLOAT ASquidward::UnkStripped() { return -1.0f; }
