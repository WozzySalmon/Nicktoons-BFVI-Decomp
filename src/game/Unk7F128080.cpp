// Unit 0x7F128080-0x7F1285E4: APropTeleport, which moves whatever touches it to another place after a delay.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2Vector.h"
#include "game/APropTrigger.h"
#include "game/TUnk7F0C9A40Target.h"

class APropTeleport : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropTeleport();
    virtual ~APropTeleport();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C211C();
    virtual void Unk7F128DD8();

    void Unk7F128350(TFLOAT a_fDeltaTime, TBOOL a_bAll);

    // An entity that waits to be moved.
    struct Waiting {
        AInvisibleEntity *m_pEntity;
        TFLOAT m_fTime;
    };

    TFLOAT m_fDelay;                // 0x130
    TUINT8 m_aUnk134[0xc];
    TVector4 m_vDestination;        // 0x140
    T2Vector<Waiting, 5> m_oWaiting; // 0x150
    TUINT8 m_aUnk17C[0x4];
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

typedef T2Vector<APropTeleport::Waiting, 5> WaitingVector;

template <> TINT WaitingVector::Size() const;
template <> APropTeleport::Waiting *WaitingVector::PushBack();
template <> WaitingVector::Iterator WaitingVector::GetIterator(TINT a_iIndex);
template <> WaitingVector::Iterator WaitingVector::Erase(const Iterator &a_rIterator);

TClass *APropTeleport::GetClass() const { return &ms_oClass; }
TObject *APropTeleport::CreateTObject() { return (TObject *)new APropTeleport(); }
TObject *APropTeleport::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTeleport(); }
void APropTeleport::InitialiseClass() {}
void APropTeleport::DeinitialiseClass() {}
TClass APropTeleport::ms_oClass("APropTeleport", &APropTrigger::ms_oClass, APropTeleport::CreateTObject, APropTeleport::CreateTObjectInPlace,
                       APropTeleport::InitialiseClass, APropTeleport::DeinitialiseClass, 0,
                       sizeof(APropTeleport), 16);

APropTeleport::APropTeleport()
    : m_fDelay(2.0f), m_vDestination(TVector4::VEC_ZERO)
{
}

APropTeleport::~APropTeleport() {}

void APropTeleport::Unk7F0C211C()
{
    APropTrigger::Unk7F0C211C();
    Unk7F0C9A40()->m_vUnk10 = m_vUnk40;
    TUnk7F0C9A40Target *pBox = Unk7F0C9A40();
    pBox->m_vUnk20 = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
    pBox->m_uiUnk80 |= 6;
}

void APropTeleport::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    APropTrigger::Unk7F0C210C(a_fDeltaTime);
    Unk7F128350(a_fDeltaTime, TFALSE);
}

void APropTeleport::Unk7F128DD8()
{
    TBOOL bFound = TFALSE;
    for (TINT i = 0; i < m_oWaiting.Size(); i++) {
        void *pEntity = m_pUnkDC;
        if (m_oWaiting.m_aItems[i].m_pEntity == pEntity) {
            bFound = TTRUE;
            break;
        }
    }
    if (!bFound) {
        Waiting *pWaiting = m_oWaiting.PushBack();
        pWaiting->m_pEntity = (AInvisibleEntity *)m_pUnkDC;
        pWaiting->m_fTime = m_fDelay;
    }
}

// Moves the entities whose time is up (or all of them).
void APropTeleport::Unk7F128350(TFLOAT a_fDeltaTime, TBOOL a_bAll)
{
    for (TINT i = 0; i < m_oWaiting.Size();) {
        m_oWaiting.At(i).m_fTime -= a_fDeltaTime;
        if (a_bAll == TTRUE || !(m_oWaiting.At(i).m_fTime > 0.0f)) {
            m_oWaiting.At(i).m_pEntity->Unk7F0C9724(m_vDestination);
            m_oWaiting.Erase(m_oWaiting.GetIterator(i));
        } else {
            i++;
        }
    }
}

template <>
TINT WaitingVector::Size() const
{
    return m_iNumElements;
}

template <>
APropTeleport::Waiting *WaitingVector::PushBack()
{
    return &m_aItems[m_iNumElements++];
}

template <>
WaitingVector::Iterator WaitingVector::GetIterator(TINT a_iIndex)
{
    return Iterator(a_iIndex, this);
}

template <>
WaitingVector::Iterator WaitingVector::Erase(const Iterator &a_rIterator)
{
    for (TINT i = a_rIterator.m_iIndex; i < m_iNumElements - 1; i++)
        m_aItems[i] = m_aItems[i + 1];
    m_aItems[m_iNumElements - 1] = APropTeleport::Waiting();
    m_iNumElements--;
    return Iterator(a_rIterator.m_iIndex, this);
}

TFLOAT APropTeleport::UnkStripped() { return -1.0f; }
