#ifndef GAME_TUNK80135098_H
#define GAME_TUNK80135098_H

#include "game/TUnk7F00AB2C.h"

class TInputDevice;
class TVector2;

// The class instance stored in the singleton pointer lbl_80135098 (constructed
// at 0x7F009D30 in game/Unk7F005200.cpp). Only a few of its methods are
// defined so far; they keep their address names.
// One of the input-controller slots at +0x4 (a controller and its index).
struct TUnk80135098Slot {
    void Clear()
    {
        m_pUnk0 = TNULL;
        m_iUnk4 = 0;
    }
    TBOOL IsUsed() const { return m_pUnk0 != TNULL; }
    void *GetController() const { return m_pUnk0; }

    void *m_pUnk0;
    TINT m_iUnk4;
};

// The inline array at +0x14 (cleared by fn_7F00A6A0).
class TUnk801350A0 {
public:
    void Unk7F00A6A0() __asm__("fn_7F00A6A0");
    TBOOL Unk7F005090() __asm__("fn_7F005090");

    TINT m_iCount;
    TINT m_aUnk04[4];
};

class TUnk80135098 {
public:
    TBOOL Unk7F00A9E4();
    void Unk7F00A9EC(TINT *a_pOut1, TINT *a_pOut2);
    TUnk80135098Slot *Unk7F00A9FC(TINT a_iIndex);
    void Unk7F00A854(TVector2 *a_pOut, TUnk80135098Slot *a_pSlot);
    void Unk7F00A884(TVector2 *a_pOut, TUnk80135098Slot *a_pSlot);
    // The number of controllers in use.
    TINT Unk7F00A198() __asm__("fn_7F00A198");
    // Finds the pads.
    void Unk7F00A754();
    // Whether a button of an action is down, on any controller.
    TBOOL Unk7F00A960(TINT a_iAction);
    // The port of a device, or 0 when it isn't a pad.
    static TINT Unk7F00AA0C(TInputDevice *a_pDevice);
    // Whether any button is down.
    TBOOL Unk7F00AA84();
    void Unk7F00A374(TINT a_iUnk);
    void Unk7F00A3E4(TINT a_iValue) __asm__("fn_7F00A3E4");
    TUnk80135098Slot *Unk7F00A484(TINT a_iUnk) __asm__("fn_7F00A484");
    void Unk7F00A444(TINT a_iIndex, TINT a_iValue);
    TINT Unk7F00A454(TINT a_iIndex);
    TUnk80135098Slot *Unk7F00A4B0(TINT a_iIndex);
    void Unk7F00A464();
    void Unk7F00A0E4();

    struct TUnk138 {
        // The controller (TNULL for none), and its index.
        void *GetPointer() const { return (void *)m_uiUnk0; }
        TINT GetIndex() const { return m_uiUnk4; }

        TUINT32 m_uiUnk0;
        TUINT32 m_uiUnk4;
    };

    // The stick of a controller, and whether a button of an action is down.
    void Unk7F00A8B8(TVector2 *a_pOut, TUnk138 *a_pController);
    TBOOL Unk7F00A8F8(TINT a_iAction, TUnk138 *a_pController);
    TBOOL Unk7F00A37C(TUnk138 *a_pController) __asm__("fn_7F00A37C");
    TBOOL Unk7F00A1D8(TINT a_iAction, TUnk7F00AB2C::ActionMap *a_pActions, void *a_pController) __asm__("fn_7F00A1D8");

    TINT m_iUnk0;
    TUnk80135098Slot m_aUnk4[2];
    TUnk801350A0 m_aUnk14;
    TUnk7F00AB2C m_oActions; // 0x28
    TINT m_iUnk134;
    TUnk138 m_oUnk138;
    TUINT8 m_aUnk140[0x4];
    TINT m_iUnk144;
    TINT m_aUnk148[2];
};

// Whose controller; made as nobody's.
struct TUnk80135098Controller : public TUnk80135098::TUnk138 {
    TUnk80135098Controller()
    {
        m_uiUnk0 = 0;
        m_uiUnk4 = 0;
    }
    void operator=(const TUnk80135098::TUnk138 &a_rcOther) { (TUnk80135098::TUnk138 &)*this = a_rcOther; }
};

#endif
