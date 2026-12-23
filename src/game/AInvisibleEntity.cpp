// Unit 0x7F0C9580-0x7F0C9AA0: AInvisibleEntity, an entity without a model.
#include <new>
#include "game/AInvisibleEntity.h"

TDEFINE_CLASS_NORUNTIME(AInvisibleEntity, ABaseEntity, 0x0, 1);

AInvisibleEntity::AInvisibleEntity()
{
    m_pCollision = new TUnk7F082750(this, 1, 0);
    m_pCollision->m_uiFlags80 |= TUnk7F082750::FLAG_ORIENTED;
}

AInvisibleEntity::~AInvisibleEntity()
{
    delete m_pCollision;
}

void AInvisibleEntity::Unk7F0C2284(TVector4 a_vHalfSize)
{
    ABaseEntity::Unk7F0C2284(a_vHalfSize);
    Unk7F0C2974()->SetHalfSize(a_vHalfSize);
}

void AInvisibleEntity::Unk7F0C2838(const TVector4 &a_rcPosition)
{
    ABaseEntity::Unk7F0C2838(a_rcPosition);
    TVector4 vCenter = a_rcPosition;
    vCenter.y -= Unk7F0C2974()->GetHalfSize().y;
    m_pCollision->SetCenter(vCenter);
}

void AInvisibleEntity::Unk7F0C289C(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::Unk7F0C289C(a_rcMatrix);
    TMatrix44 oMatrix = a_rcMatrix;
    oMatrix.ClearTranslation();
    Unk7F0C2974()->SetMatrix(oMatrix);
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
