#ifndef TOSHI_T2GUITRANSFORM_H
#define TOSHI_T2GUITRANSFORM_H

#include "toshi/TVector2.h"

// How a GUI element is turned, scaled and placed (as in OpenBarnyard).
class T2GUITransform {
public:
    T2GUITransform();

    void PreMultiply(const T2GUITransform &a_rTransform);
    void Rotate(TFLOAT a_fAngle);
    void Transform(TVector2 &a_rOutVec, const TVector2 &a_rVec) const;
    static void Multiply(T2GUITransform &a_rOut, const T2GUITransform &a_rA, const T2GUITransform &a_rB);
    void GetInverse(T2GUITransform &a_rInverse) const TSTRIPPED; // removed by the linker here

    void SetIdentity()
    {
        m_aVectors[0].Set(1.0f, 0.0f);
        m_aVectors[1].Set(0.0f, 1.0f);
        m_aVectors[2].Set(0.0f, 0.0f);
    }

    // OpenBarnyard's Scale.
    void Scale(TFLOAT a_fX, TFLOAT a_fY)
    {
        T2GUITransform oScale;
        oScale.m_aVectors[0].Set(a_fX, 0.0f);
        oScale.m_aVectors[1].Set(0.0f, a_fY);
        oScale.m_aVectors[2].Set(0.0f, 0.0f);
        PreMultiply(oScale);
    }

    void SetTranslation(TFLOAT a_fX, TFLOAT a_fY)
    {
        m_aVectors[2].x = a_fX;
        m_aVectors[2].y = a_fY;
    }
    void GetTranslation(TFLOAT &a_rfX, TFLOAT &a_rfY) const
    {
        a_rfX = m_aVectors[2].x;
        a_rfY = m_aVectors[2].y;
    }

    TVector2 m_aVectors[3]; // 0x0: two matrix rows, then the translation
};

#endif
