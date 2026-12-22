#ifndef TOSHI_TSCENE_H
#define TOSHI_TSCENE_H

#include "toshi/TCameraObject.h"
#include "toshi/TResource.h"
#include "toshi/TTransformObject.h"

class TNullSceneResource;

// The renderer's scene (0x590 bytes), as in OpenJPOG and Nicktoons Unite!.
class TScene : public TResource {
    TDECLARE_CLASS();

public:
    TScene();
    virtual ~TScene();

    virtual TBOOL Create();

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its 0.0f is left

    TBOOL m_bInScene;                    // 0x2C
    TUINT m_uiSceneStamp;                // 0x30
    TUINT m_uiUnk34;                     // 0x34
    TUINT m_uiUnk38;                     // 0x38
    TUINT m_uiUnk3C;                     // 0x3C
    TUINT m_uiUnk40;                     // 0x40
    TFLOAT m_fDeltaTime;                 // 0x44
    TFLOAT m_fAbsTime;                   // 0x48
    TUINT8 m_aUnk4C[4];                  // 0x4C
    TMatrixStack m_oRenderMatrix;        // 0x50
    TNullSceneResource *m_pViewportRoot; // 0x560
    TCameraObject *m_aCamera[5];         // 0x564
    TUINT8 m_aUnk578[0x18];              // 0x578
};

#endif
