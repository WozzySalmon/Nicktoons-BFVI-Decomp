// Unit 0x7F15EB88-0x7F15ED1C: AProjectilePool, as in OpenToshi.
#include <new>
#include "toshi/TMemory.h"
#include "game/AProjectile.h"
#include "game/AProjectilePool.h"

AProjectilePool::AProjectilePool(AProjectile **a_ppProjectiles, TUINT a_uiSize)
    : m_ppProjectiles(a_ppProjectiles), m_uiSize(a_uiSize)
{
}

AProjectilePool::~AProjectilePool()
{
    for (TUINT i = 0; i < m_uiSize; i++) {
        if (m_ppProjectiles[i])
            delete m_ppProjectiles[i];
    }
    delete[] m_ppProjectiles;
}

void AProjectilePool::Tick(TFLOAT a_fDeltaTime)
{
    for (TUINT i = 0; i < m_uiSize; i++) {
        if (m_ppProjectiles[i]->IsActive())
            m_ppProjectiles[i]->Unk7F15CF50(a_fDeltaTime);
    }
}

AProjectile *AProjectilePool::GetFreeProjectile()
{
    for (TUINT i = 0; i < m_uiSize; i++) {
        if (!m_ppProjectiles[i]->IsActive())
            return m_ppProjectiles[i];
    }
    return TNULL;
}
