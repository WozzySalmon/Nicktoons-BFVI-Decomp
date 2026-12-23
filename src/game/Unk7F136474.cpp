// Unit 0x7F136474-0x7F136790: APropDestination, a level's end point.
#include <new>
#include "toshi/TObject.h"
#include "game/AInvisibleEntity.h"
#include "game/APlayerEntity.h"
#include "game/TUnk7F0CFlags.h"

class APropDestination : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropDestination();
    virtual ~APropDestination();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);

    TINT Unk7F13663C(ABaseEntity *a_pEntity);

    TBOOL m_bReached; // 0xA0
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

// The camera in use, as far as this file uses it.
class AGameCamera : public TObject {
public:
    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x2FC];
    TINT m_iUnk300; // 0x300
};

class TUnk80135134 {
public:
    AGameCamera *Unk7F029DBC() __asm__("Unk7F029DBC__12TUnk80135134");
};

extern TUnk80135134 *lbl_80135134 __asm__("lbl_80135134");

void fn_7F1413B4(const TVector4 *a_pPosition) __asm__("MovePlayersTo__FRC8TVector4");

TClass *APropDestination::GetClass() const { return &ms_oClass; }
TObject *APropDestination::CreateTObject() { return (TObject *)new APropDestination(); }
TObject *APropDestination::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDestination(); }
void APropDestination::InitialiseClass() {}
void APropDestination::DeinitialiseClass() {}
TClass APropDestination::ms_oClass("APropDestination", &AInvisibleEntity::ms_oClass, APropDestination::CreateTObject, APropDestination::CreateTObjectInPlace,
                       APropDestination::InitialiseClass, APropDestination::DeinitialiseClass, 0x10000,
                       sizeof(APropDestination), 16);

APropDestination::APropDestination()
    : m_bReached(TFALSE)
{
    m_pFlags->m_uFlags |= 0x4000;
}

APropDestination::~APropDestination() {}

void APropDestination::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
}

void APropDestination::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (m_bReached == TTRUE)
        return;
    if ((a_rPacket.m_iUnk0 == 3 && Unk7F13663C(a_pEntity) == TTRUE) || a_rPacket.m_iUnk0 == 1) {
        fn_7F1413B4(&GetPosition());
        if (lbl_80135134->Unk7F029DBC()->IsA(&AGameCamera::ms_oClass))
            lbl_80135134->Unk7F029DBC()->m_iUnk300 = 1;
        m_bReached = TTRUE;
    }
}

// The number of the player a_pEntity is, or 0.
TINT APropDestination::Unk7F13663C(ABaseEntity *a_pEntity)
{
    TINT iPlayer = 0;
    TObject *pObject = (TObject *)a_pEntity;
    if (pObject->IsA(&APlayerEntity::ms_oClass) == TTRUE)
        iPlayer = ((APlayerEntity *)pObject)->m_iUnk120;
    return iPlayer;
}

TFLOAT APropDestination::UnkStripped() { return -1.0f; }
