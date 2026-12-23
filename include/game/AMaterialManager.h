#ifndef GAME_AMATERIALMANAGER_H
#define GAME_AMATERIALMANAGER_H

#include "game/TMaterialLibrary.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

class AUVAnimation;
class TMaterial;
class TModelInstance;

// The settings of the game's materials and their animations (OpenToshi's
// AMaterialManager, 0x15C bytes), kept in lbl_80135148. Code in
// game/AMaterialManager.cpp.
class AMaterialManager : public TUnkSingletonBase<AMaterialManager> {
public:
    // The "Root" symbol of data/materials.trb.
    struct Root {
        TINT m_iCount;                 // 0x0
        TMaterialLibrary *m_pMaterials; // 0x4
    };

    AMaterialManager();
    virtual ~AMaterialManager();

    void InitAnimations();
    // The settings with a_rcName's name and their animation, or TNULLs.
    void Find(const TString8 &a_rcName, TMaterialLibrary *&a_rpMaterial, AUVAnimation *&a_rpAnimation);
    // Moves the texture coordinates of a model's meshes.
    void UpdateUVs(TModelInstance *a_pInstance);

    void SetTime(TFLOAT a_fTime, TUINT a_uiFrame) TSTRIPPED;

    static const TCHAR *GetBlendModeName(TINT a_iMode) TSTRIPPED;
    static const TCHAR *GetOrderTableName(TINT a_iTable) TSTRIPPED;
    static const TCHAR *GetCullModeName(TINT a_iMode) TSTRIPPED;

    static AMaterialManager *ms_pSingleton __asm__("lbl_80135148");

    TTRB m_oTRB;                 // 0x4
    Root *m_pRoot;               // 0x144
    AUVAnimation *m_pAnimations; // 0x148: one for each material
    TBOOL m_bPaused;             // 0x14C
    TFLOAT m_fTime;              // 0x150: the time to move on by
    TUINT m_uiFrame;             // 0x154
};

inline void AMaterialManager::SetTime(TFLOAT a_fTime, TUINT a_uiFrame)
{
    m_fTime = a_fTime;
    m_uiFrame = a_uiFrame;
}

#endif
