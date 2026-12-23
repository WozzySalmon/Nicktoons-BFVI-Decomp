#ifndef GAME_TUNK80135098_H
#define GAME_TUNK80135098_H

#include "game/TUnk7F00AB2C.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/T2Vector.h"

class TInputDevice;
class TVector2;

// One of the input manager's controllers: the device and its index. Made as
// nobody's.
struct TUnk80135098Controller {
    TUnk80135098Controller() : m_pUnk0(TNULL), m_iUnk4(0) {}

    void Clear()
    {
        m_pUnk0 = TNULL;
        m_iUnk4 = 0;
    }
    TBOOL IsUsed() const { return m_pUnk0 != TNULL; }
    TBOOL IsValid() const
    {
        TBOOL bValid = TTRUE;
        if (m_pUnk0 == TNULL)
            bValid = TFALSE;
        return bValid;
    }
    void *GetPointer() const { return m_pUnk0; }
    TINT GetIndex() const { return m_iUnk4; }
    // The same device.
    TBOOL operator==(const TUnk80135098Controller &a_rcOther) const { return m_pUnk0 == a_rcOther.m_pUnk0; }

    void *m_pUnk0;
    TINT m_iUnk4;
};

// No controller.
extern TUnk80135098Controller g_oNoController __asm__("lbl_8013618C");

// The controllers that somebody has taken.
typedef T2Vector<TUnk80135098Controller, 2> TUnk801350A0;
template <> TBOOL TUnk801350A0::IsEmpty() const;

// The input manager (0x154 bytes), kept in lbl_80135098: it has the pads and
// the control modes. Code in game/TUnk80135098.cpp and game/Unk7F00A754.cpp.
class TUnk80135098 : public TUnkSingletonBase<TUnk80135098> {
public:
    enum {
        NUM_CONTROLLERS = 2,
        MODE_None = 11
    };

    TUnk80135098();
    virtual ~TUnk80135098();

    void Update(TFLOAT a_fDeltaTime);
    // Takes a controller and gives it back.
    void AddController(const TUnk80135098Controller &a_rcController);
    void RemoveController(const TUnk80135098Controller &a_rcController);
    // How many pads there are.
    TINT GetNumPads();
    // Whether the pads vibrate, for the game's settings too.
    void Unk7F00A3B4(TINT a_iValue);
    TBOOL Unk7F00A9E4();
    void Unk7F00A9EC(TINT *a_pOut1, TINT *a_pOut2);
    TUnk80135098Controller *Unk7F00A9FC(TINT a_iIndex);
    void Unk7F00A854(TVector2 *a_pOut, TUnk80135098Controller *a_pSlot);
    void Unk7F00A884(TVector2 *a_pOut, TUnk80135098Controller *a_pSlot);
    // The number of controllers in use.
    TINT Unk7F00A198();
    // Finds the pads.
    void Unk7F00A754();
    // Whether a button of an action is down, on any controller.
    TBOOL Unk7F00A960(TINT a_iAction);
    // The port of a device, or 0 when it isn't a pad.
    static TINT Unk7F00AA0C(TInputDevice *a_pDevice);
    // Whether any button is down.
    TBOOL Unk7F00AA84();
    void Unk7F00A374(TINT a_iUnk);
    void Unk7F00A3E4(TINT a_iValue);
    // The one with this device, or TNULL.
    TUnk80135098Controller *Unk7F00A484(void *a_pDevice);
    void Unk7F00A444(TINT a_iIndex, TINT a_iValue);
    TINT Unk7F00A454(TINT a_iIndex);
    TUnk80135098Controller *Unk7F00A4B0(TINT a_iIndex);
    void Unk7F00A464();
    void Unk7F00A0E4();

    // The stick of a controller, and whether a button of an action is down.
    void GetStick(TVector2 *a_pOut, const TUnk80135098Controller &a_rcController);
    TBOOL IsActionDown(TINT a_iAction, const TUnk80135098Controller &a_rcController);
    TBOOL Unk7F00A37C(const TUnk80135098Controller *a_pController);
    TBOOL Unk7F00A1D8(TINT a_iAction, TUnk7F00AB2C::ActionMap *a_pActions, void *a_pController);

    static TUnk80135098 *ms_pSingleton __asm__("lbl_80135098");

    TUnk80135098Controller m_aUnk4[NUM_CONTROLLERS]; // 0x4
    TUnk801350A0 m_aUnk14;                     // 0x14
    TUnk7F00AB2C m_oActions;                   // 0x28
    TINT m_iUnk134;                            // 0x134: the control mode
    TUnk80135098Controller m_oUnk138;                         // 0x138: the only one that counts, if any
    void *m_pLastController;                   // 0x140: whose button was found last
    TINT m_iUnk144;                            // 0x144: whether the pads vibrate
    TINT m_aUnk148[NUM_CONTROLLERS];           // 0x148
};

#endif
