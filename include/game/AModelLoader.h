#ifndef GAME_AMODELLOADER_H
#define GAME_AMODELLOADER_H

#include "toshi/TObject.h"

class TMaterial;

// Loads the models (0x148 bytes), kept in lbl_801350FC. Code in
// game/Unk7F0232E0.cpp.
class AModelLoader : public TObject {
    TDECLARE_CLASS();

public:
    AModelLoader() __asm__("fn_7F023388");
    virtual ~AModelLoader();

    static void DestroyMaterial(TMaterial *a_pMaterial);

    TUINT8 m_aUnk04[0x144];
};

#endif
