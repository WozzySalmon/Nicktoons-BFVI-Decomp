#ifndef GAME_AINSTANCERENDERER_H
#define GAME_AINSTANCERENDERER_H

#include "toshi/Defines.h"

class AModelInstance;
class TMatrix44;
class TVector4;

// Draws one model many times in a frame (the shadows, the pickups): the
// copies are added during the frame and drawn together. 0xAB4 bytes. Code in
// game/AInstanceRenderer.cpp.
class AInstanceRenderer {
public:
    enum {
        MAX_MODELS = 24,
        MAX_SMALL_BUFFERS = 30,
        MAX_LARGE_BUFFERS = 8,
        MAX_BUFFERS = MAX_SMALL_BUFFERS + MAX_LARGE_BUFFERS,
        SMALL_BUFFER_SIZE = 8,
        LARGE_BUFFER_SIZE = 64
    };

    enum BUFFERTYPE {
        BUFFERTYPE_Small,
        BUFFERTYPE_Large
    };

    // Where the copies of a model go (0x18 bytes).
    struct Buffer {
        Buffer() : m_bUsed(TFALSE) {}

        const TMatrix44 **m_ppTransforms; // 0x0: only the rotations
        const TVector4 **m_ppPositions;   // 0x4
        TFLOAT *m_pOpacities;             // 0x8
        TUINT32 *m_pColours;              // 0xC
        TBOOL m_bUsed;                    // 0x10
        TUINT8 m_uiType;                  // 0x14: BUFFERTYPE
    };

    // A model (0x4C bytes).
    struct Model {
        Model() : m_pInstance(TNULL), m_uiNumRefs(0), m_uiCount(0), m_uiMaxCount(0), m_pBuffer(TNULL) {}

        AModelInstance *m_pInstance; // 0x0
        TUINT16 m_uiNumRefs;         // 0x4
        TUINT8 m_uiCount;            // 0x6: the copies this frame
        TUINT8 m_uiMaxCount;         // 0x7
        Buffer *m_pBuffer;           // 0x8
        TCHAR m_szName[0x40];        // 0xC
    };

    AInstanceRenderer();
    ~AInstanceRenderer();

    // Loads a model, or finds it. Returns its number.
    TINT AddModel(const TCHAR *a_szName);
    void RemoveModel(TINT a_iModel);
    // Adds a copy.
    void Add(TINT a_iModel, const TMatrix44 *a_pTransform, const TVector4 *a_pPosition, TFLOAT a_fOpacity, TUINT32 a_uiColour);
    // Draws all copies.
    void Render();
    void SetMaterials(TINT a_iModel);

    static AInstanceRenderer *GetSingleton() { return ms_pSingleton; }

    static AInstanceRenderer *ms_pSingleton __asm__("lbl_801350F4");

private:
    void RenderModel(AModelInstance *a_pInstance, Buffer *a_pBuffer, TINT a_iCount);
    Buffer *AllocateBuffer(TINT a_eType);
    void FreeBuffer(Buffer *a_pBuffer);

    Model m_aModels[MAX_MODELS];    // 0x0
    TINT m_iNumModels;              // 0x720
    Buffer m_aBuffers[MAX_BUFFERS]; // 0x724
};

#endif
