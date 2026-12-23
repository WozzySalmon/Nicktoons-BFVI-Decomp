#include <new>
#include "toshi/TModel.h"
#include "game/TUnk7F081788.h"

struct TUnk7F07F25CRecord {
    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0xC];
    TVector4 m_vUnk10;
    TFLOAT m_fUnk20;
    void *m_pUnk24;
    void *m_pUnk28;
    void *m_pUnk2C;
};

struct TUnk7F080D24Record {
    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0xC];
    TVector4 m_vUnk10;
    TFLOAT m_fUnk20;
    void *m_pUnk24;
    void *m_pUnk28;
    void *m_pUnk2C;
};

template <>
TINT T2Vector<TUnk7F07F25CRecord, 100>::Size() const
{
    return m_iNumElements;
}

template <>
T2Vector<TUnk7F07F25CRecord, 100>::Iterator::Iterator(T2Vector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

template <>
T2Vector<TUnk7F081930Item, 256>::Iterator::Iterator(T2Vector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

template <>
TINT T2Vector<TUnk7F080D24Record, 100>::Size() const
{
    return m_iNumElements;
}

template <>
T2Vector<TUnk7F080D24Record, 100>::Iterator::Iterator(T2Vector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

void TUnk7F07E208::Reset()
{
    m_pModel = TNULL;
}

TModelCollisionData *TUnk7F07E208::Unk7F081608()
{
    return &m_pModel->m_pCollisionMeshes[m_iMesh];
}

TUnk7F081788::TUnk7F081788() : m_pModel(TNULL), m_iNumMeshes(0), m_iFirstMesh(0)
{
}

template void T2Vector<TUnk7F07E208 *, 32>::PushBack(TUnk7F07E208 *const &);
