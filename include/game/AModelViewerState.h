#ifndef GAME_AMODELVIEWERSTATE_H
#define GAME_AMODELVIEWERSTATE_H

#include "game/AGameState.h"

class AKeyframeLibLoaderJob;
class AMatLibLoaderJob;
class AModelInstance;
class ATextureLibrary;
class TKeyframeLibrary;

// The model viewer (0x4C bytes): shows data/WorldModel.trb and plays its
// animations one after the other. Code in game/AModelViewerState.cpp.
class AModelViewerState : public AGameState {
public:
    AModelViewerState();
    virtual ~AModelViewerState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    void PlayNext();

    TINT m_iUnused2C;                    // 0x2C
    TBOOL m_bLoaded;                  // 0x30
    AKeyframeLibLoaderJob *m_pKeyframesJob; // 0x34
    AMatLibLoaderJob *m_pTexturesJob; // 0x38
    TKeyframeLibrary *m_pKeyframes;   // 0x3C
    ATextureLibrary *m_pTextures;     // 0x40
    AModelInstance *m_pModel;         // 0x44
    TINT16 m_iSequence;               // 0x48: that plays, or -1
};

#endif
