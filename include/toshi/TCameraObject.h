#ifndef TOSHI_TCAMERAOBJECT_H
#define TOSHI_TCAMERAOBJECT_H

#include "toshi/Defines.h"
#include "toshi/TTransformObject.h"

// A camera, as in OpenBarnyard and Nicktoons Unite!. Because TTransformObject
// grew to 0xA4 bytes in BFVI, m_bEnabled sits at 0xD0.
class TCameraObject {
public:
    enum FOV_SCALING_TYPE {
        FOV_SCALING_TYPE_HORIZONTAL = 0,
        FOV_SCALING_TYPE_VERTICAL = 1
    };

    TCameraObject();
    ~TCameraObject();

    TFLOAT SetNear(TFLOAT a_fNear);
    TFLOAT SetFar(TFLOAT a_fFar);
    TFLOAT SetFOV(TFLOAT a_fFOV);
    TFLOAT SetProjectionCentreX(TFLOAT a_fCentreX);
    TFLOAT SetProjectionCentreY(TFLOAT a_fCentreY);
    TFLOAT GetNear();
    TFLOAT GetFar();
    TINT GetScaling();
    TFLOAT GetFOV();
    TFLOAT GetProjectionCentreX();
    TFLOAT GetProjectionCentreY();
    TTransformObject &GetTransformObject();
    void Render();

    TFLOAT m_fNear;                     // 0x0
    TFLOAT m_fFar;                      // 0x4
    TFLOAT m_fFOV;                      // 0x8
    TINT m_eScaling;                    // 0xC
    TINT m_eMode;                       // 0x10
    TFLOAT m_fCentreX;                  // 0x14
    TFLOAT m_fCentreY;                  // 0x18
    TUINT8 m_aUnk1C[4];                 // 0x1C
    TTransformObject m_TransformObject; // 0x20..0xC3
    TUINT8 m_aUnkC4[0xC];               // 0xC4..0xCF
    TBOOL m_bEnabled;                   // 0xD0
    TFLOAT m_fUnkD4;                    // 0xD4
};

#endif
