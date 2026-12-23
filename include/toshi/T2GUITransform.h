#ifndef TOSHI_T2GUITRANSFORM_H
#define TOSHI_T2GUITRANSFORM_H

#include "toshi/TVector2.h"

// How a GUI element is turned, scaled and placed (as in OpenBarnyard).
class T2GUITransform {
public:
    T2GUITransform() __asm__("fn_7F18E8F0");

    void Rotate(TFLOAT a_fAngle) __asm__("fn_7F18E9AC");

    void SetIdentity()
    {
        m_aMatrixRows[0].Set(1.0f, 0.0f);
        m_aMatrixRows[1].Set(0.0f, 1.0f);
        m_vecTranslation.Set(0.0f, 0.0f);
    }

    void SetTranslation(TFLOAT a_fX, TFLOAT a_fY)
    {
        m_vecTranslation.x = a_fX;
        m_vecTranslation.y = a_fY;
    }
    void GetTranslation(TFLOAT &a_rfX, TFLOAT &a_rfY) const
    {
        a_rfX = m_vecTranslation.x;
        a_rfY = m_vecTranslation.y;
    }

    TVector2 m_aMatrixRows[2];
    TVector2 m_vecTranslation; // 0x10
};

#endif
