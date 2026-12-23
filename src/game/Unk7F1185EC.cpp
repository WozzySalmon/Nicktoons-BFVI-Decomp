// Unit 0x7F1185EC-0x7F1188B0: ACosmo, Cosmo, one of the two fairies.
#include <new>
#include "toshi/TObject.h"
#include "game/AFairy.h"

class ACosmo : public AFairy {
    TDECLARE_CLASS();

public:
    ACosmo();
    virtual ~ACosmo();

    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TBOOL CanAttack();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *ACosmo::GetClass() const { return &ms_oClass; }
TObject *ACosmo::CreateTObject() { return (TObject *)new ACosmo(); }
TObject *ACosmo::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACosmo(); }
void ACosmo::InitialiseClass() {}
void ACosmo::DeinitialiseClass() {}
TClass ACosmo::ms_oClass("ACosmo", &AFairy::ms_oClass, ACosmo::CreateTObject, ACosmo::CreateTObjectInPlace,
                       ACosmo::InitialiseClass, ACosmo::DeinitialiseClass, 0x10000,
                       sizeof(ACosmo), 16);

ACosmo::ACosmo()
    : AFairy(0.0f)
{
}

ACosmo::~ACosmo() {}

const TCHAR *ACosmo::GetModelName()
{
    return "cosmo.trb";
}

TBOOL ACosmo::CanAttack()
{
    return TFALSE;
}

void ACosmo::OnEnterState(TINT a_iState)
{
    AFairy::OnEnterState(a_iState);
    if (a_iState == STATE_Attack)
        SetVisible(TFALSE);
}

void ACosmo::OnLeaveState(TINT a_iState)
{
    AFairy::OnLeaveState(a_iState);
    if (a_iState == STATE_Attack) {
        SetPosition(GetOrbitPosition(m_fAngle));
        SetVisible(TTRUE);
    }
}

TFLOAT ACosmo::UnkStripped() { return -1.0f; }
