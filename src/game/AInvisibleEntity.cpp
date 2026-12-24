// Unit 0x7F0C9580-0x7F0C9AA0: AInvisibleEntity, an entity without a model.
#include <new>
#include "game/AInvisibleEntity.h"

TDEFINE_CLASS_NORUNTIME(AInvisibleEntity, ABaseEntity, 0x0, 1);

AInvisibleEntity::AInvisibleEntity()
{
    m_pCollision = new ACollisionObject(this, 1, 0);
    m_pCollision->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
}

AInvisibleEntity::~AInvisibleEntity()
{
    delete m_pCollision;
}

void AInvisibleEntity::SetBBox(TVector4 a_vHalfSize)
{
    ABaseEntity::SetBBox(a_vHalfSize);
    GetCollisionObject()->SetHalfSize(a_vHalfSize);
}

void AInvisibleEntity::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    TVector4 vCenter = a_rcPosition;
    vCenter.y -= GetCollisionObject()->GetHalfSize().y;
    m_pCollision->SetCenter(vCenter);
}

void AInvisibleEntity::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::SetMatrix(a_rcMatrix);
    TMatrix44 oMatrix = a_rcMatrix;
    oMatrix.ClearTranslation();
    GetCollisionObject()->SetMatrix(oMatrix);
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
