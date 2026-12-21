#ifndef TOSHI_TTRANSFORMOBJECT_H
#define TOSHI_TTRANSFORMOBJECT_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"

class TQuaternion;

// The renderer's stack of matrices (at 0x180 in TRenderInterface).
class TMatrixStack {
public:
    TMatrixStack() : m_iTop(0) {}

    TMatrix44 &Top();
    void PushNull();
    TMatrix44 *Pop() __asm__("fn_7F030DDC");
    void Unk7F055528();
    void Unk7F055548(const TMatrix44 &a_rMatrix);
    TBOOL IsEmpty() __asm__("fn_7F17F238");

    TINT m_iTop;               // 0x0
    TUINT8 m_aUnk04[0xC];      // 0x4
    TMatrix44 m_aMatrices[20]; // 0x10
};

// Toshi's transform (0xA4 bytes in BFVI: OpenBarnyard/Unite's 0x60 bytes plus
// m_bChanged and a cached m_LocalMatrix).
class TTransformObject {
public:
    enum {
        MODE_QUAT = 0,
        MODE_EULER = 1,
        MODE_MATRIX = 2,
    };

    TTransformObject();
    ~TTransformObject();

    TINT SetMode(TINT a_eMode);
    void SetEuler(const TVector3 &a_rcEuler);
    void SetQuat(const TQuaternion &a_rcQuat);
    void SetMatrix(const TMatrix44 &a_rcMatrix);
    void SetTranslate(const TVector3 &a_rcTranslation);
    void SetEulerOrder(TINT a_eX, TINT a_eY, TINT a_eZ);
    void GetLocalMatrixImp(TMatrix44 &a_rOutMatrix);
    TMatrix44 &GetLocalMatrix()
    {
        if (m_bChanged) {
            GetLocalMatrixImp(m_LocalMatrix);
            m_bChanged = TFALSE;
        }
        return m_LocalMatrix;
    }
    void Push();
    void Pop();

    const TVector3 &GetTranslation() const
    {
        return (m_eMode == 2) ? m_Matrix.GetTranslation3() : m_vTranslation;
    }

    TMatrix44 m_Matrix;        // 0x0, also the quaternion and the Euler angles
    TINT m_eMode;              // 0x40
    TVector3 m_vTranslation;   // 0x44
    TVector3 m_vScale;         // 0x50
    TUINT8 m_aEulerOrder[3];   // 0x5C
    TUINT8 m_uiPad5F;          // 0x5F
    TBOOL m_bChanged;          // 0x60
    TUINT8 m_aUnk64[0xC];      // 0x64
    TMatrix44 m_LocalMatrix;   // 0x70
};

#endif
