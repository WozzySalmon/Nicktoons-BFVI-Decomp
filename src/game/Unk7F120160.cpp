#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AEntityIOPacket.h"
#include "game/AProp.h"
#include "game/TUnk7F069E78.h"

class APropDoor : public AProp {
    TDECLARE_CLASS();

public:
    // m_eState
    enum {
        State_Opening = 0,
        State_Open = 1,
        State_Closing = 2,
        State_Closed = 3
    };

    APropDoor();
    virtual ~APropDoor();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    void Unk7F1203C4();
    void Open();
    void Close();

    TINT m_iAnimOpen;   // 0x140
    TINT m_iAnimClose;  // 0x144
    TBOOL m_bStartOpen; // 0x148
    TINT m_eState;      // 0x14C

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *APropDoor::GetClass() const { return &ms_oClass; }
TObject *APropDoor::CreateTObject() { return (TObject *)new APropDoor(); }
TObject *APropDoor::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDoor(); }
void APropDoor::InitialiseClass() {}
void APropDoor::DeinitialiseClass() {}
TClass APropDoor::ms_oClass("APropDoor", &AProp::ms_oClass, APropDoor::CreateTObject, APropDoor::CreateTObjectInPlace,
                       APropDoor::InitialiseClass, APropDoor::DeinitialiseClass, 0x10000,
                       sizeof(APropDoor), 16);

APropDoor::APropDoor()
{
    m_iAnimOpen = -1;
    m_iAnimClose = -1;
    m_bStartOpen = TFALSE;
    m_eState = State_Closed;
}

APropDoor::~APropDoor() {}

void APropDoor::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AProp::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C8EF8(&m_bStartOpen, "StartOpen");
    m_iAnimOpen = Unk7F0CB0E4("anim_open");
    m_iAnimClose = Unk7F0CB0E4("anim_close");
    if (m_bStartOpen != TFALSE) {
        Unk7F0CB134(m_iAnimOpen, -1.0f, 0.15f, 1.0f, 1.0f);
        m_eState = State_Open;
    } else {
        Unk7F0CB134(m_iAnimClose, -1.0f, 0.15f, 1.0f, 1.0f);
        m_eState = State_Closed;
    }
}

void APropDoor::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    AProp::Unk7F0C210C(a_fDeltaTime);
    if (m_eState == State_Opening) {
        if (Unk7F0CB23C(m_iAnimOpen) == TFALSE)
            m_eState = State_Open;
    } else if (m_eState == State_Closing) {
        if (Unk7F0CB23C(m_iAnimClose) == TFALSE)
            m_eState = State_Closed;
    }
    Unk7F1203C4();
}

void APropDoor::Unk7F1203C4() {}

void APropDoor::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (a_rPacket.m_iUnk0 == 1) {
        if (m_eState == State_Closed)
            Open();
        else if (m_eState == State_Open)
            Close();
    } else if (a_rPacket.m_iUnk0 == 12 && m_eState == State_Closed) {
        Open();
    } else if (a_rPacket.m_iUnk0 == 13 && m_eState == State_Open) {
        Close();
    } else if (a_rPacket.m_iUnk0 == 10) {
        if (m_eState == State_Closed) {
            Unk7F0CB2E0();
            Unk7F0CB134(m_iAnimClose, 0.0f, 0.15f, 1.0f, 0.0f);
            m_eState = State_Open;
        } else if (m_eState == State_Open) {
            Unk7F0CB2E0();
            Unk7F0CB134(m_iAnimOpen, 0.0f, 0.15f, 1.0f, 0.0f);
            m_eState = State_Closed;
        }
    }
}

void APropDoor::Open()
{
    Unk7F0CB2E0();
    Unk7F0CB134(m_iAnimOpen, 0.0f, 0.0f, 1.0f, 1.0f);
    m_eState = State_Opening;
}

void APropDoor::Close()
{
    Unk7F0CB2E0();
    Unk7F0CB134(m_iAnimClose, 0.0f, 0.0f, 1.0f, 1.0f);
    m_eState = State_Closing;
}

TFLOAT APropDoor::UnkStripped() { return -1.0f; }
