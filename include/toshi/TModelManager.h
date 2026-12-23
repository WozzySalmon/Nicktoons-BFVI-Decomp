#ifndef TOSHI_TMODELMANAGER_H
#define TOSHI_TMODELMANAGER_H

#include "game/AModelInstance.h"
#include "toshi/T2DList.h"

class TUnk7F025898;
class TTRB;

// The models (0x10 bytes), kept in lbl_80135124. Code in
// game/Unk7F024474.cpp.
class TModelManager {
public:
    virtual ~TModelManager();

    void Update() __asm__("fn_7F026110");
    AModelInstance *CreateModelInstance(const TCHAR *a_szName, TINT a_iFlags) __asm__("fn_7F025B30");
    // The same, but the model has this name in the file.
    AModelInstance *CreateModelInstance(const TCHAR *a_szName, const TCHAR *a_szModel, TINT a_iFlags) __asm__("fn_7F025C84");
    void DestroyModelInstance(AModelInstance *a_pModel) __asm__("fn_7F025DB0");
    // Makes a model of a loaded file, by its name in there.
    void Unk7F026248(const TCHAR *a_szName, const TCHAR *a_szModel, TTRB *a_pTRB) __asm__("fn_7F026248");
    void Unk7F0262DC(const TCHAR *a_szModel) __asm__("fn_7F0262DC");
    // Draws the models: in the game, and on the loading screen.
    void Unk7F025FCC() __asm__("fn_7F025FCC");
    void Unk7F026074() __asm__("fn_7F026074");

    TINT m_iUnk00;
    T2DList<TUnk7F025898> m_lModels; // 0x4
};

#endif
