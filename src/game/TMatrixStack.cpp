// The renderer's stack of matrices.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TTransformObject.h"

void TMatrixStack::Unk7F055528()
{
    m_iTop = 0;
}

TMatrix44 &TMatrixStack::Top()
{
    return m_aMatrices[m_iTop];
}

void TMatrixStack::Unk7F055548(const TMatrix44 &a_rMatrix)
{
    m_iTop++;
    if (m_iTop < 20)
        m_aMatrices[m_iTop] = a_rMatrix;
}

TMatrix44 *TMatrixStack::Pop()
{
    m_iTop--;
    if (m_iTop < 0)
        m_iTop = 0;
    return &m_aMatrices[m_iTop];
}
