#ifndef GAME_AGAMECAMERA_H
#define GAME_AGAMECAMERA_H

#include "game/ACamera.h"

class TUnk7F02CameraParam {
public:
    void SetFloat(const TCHAR *a_szName, TFLOAT a_fValue) __asm__("__11AConsoleVarPCcf");
    void SetInt(const TCHAR *a_szName, TINT a_iValue) __asm__("__11AConsoleVarPCcb");

    TINT m_iType;          // 0x0
    TFLOAT m_fValue;       // 0x4
    const TCHAR *m_szName; // 0x8
};

struct TUnk7F02CameraElem {
    TUINT8 m_aUnk00[0xC];
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    // Not a TVector4: those are 16-byte aligned, and these records are 0x28
    // bytes in the level file.
    const TVector4 &GetPosition() const { return *(const TVector4 *)m_afPosition; }

    TFLOAT m_afPosition[4]; // 0x18
};

struct TUnk7F02CameraList {
    TINT m_iNumElements;
    TUnk7F02CameraElem *m_pElements;
};

// The camera that follows the players (0x580 bytes). Code in
// game/Unk7F02A738.cpp.
class AGameCamera : public ACamera {
    TDECLARE_CLASS();

public:
    AGameCamera() __asm__("fn_7F02A7A8");
    virtual ~AGameCamera();
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F02B068");
    virtual void Unk7F029BF0(TBOOL a_bValue) __asm__("fn_7F02DFA8");
    virtual TBOOL Unk7F029BF4() __asm__("fn_7F02DFB0");
    void Unk7F02D7FC(TFLOAT *a_pfOut, TBOOL a_bFlag);
    void Unk7F02AAD8() __asm__("fn_7F02AAD8");
    // Loads the level's camera data.
    void Unk7F02ADA0(const TCHAR *a_szFileName) __asm__("fn_7F02ADA0");
    void Unk7F02AFE0() __asm__("fn_7F02AFE0");

    TINT m_iUnk300;                    // 0x300
    TVector4 m_vUnk310;                // 0x310
    TVector4 m_vUnk320;                // 0x320
    TUINT8 m_aUnk330[0x44];            // 0x330
    TINT m_iUnk374;                    // 0x374
    TFLOAT m_fUnk378;                  // 0x378
    TINT m_iUnk37C;                    // 0x37c
    TINT m_iUnk380;                    // 0x380
    TUINT8 m_aUnk384[0x2C];            // 0x384
    TINT m_iUnk3B0;                    // 0x3b0
    TUINT8 m_aUnk3B4[0x2C];            // 0x3b4
    TUnk7F02CameraElem *m_pUnk3E0;     // 0x3e0
    TINT m_iUnk3E4;                    // 0x3e4
    TINT m_iUnk3E8;                    // 0x3e8
    TFLOAT m_fUnk3EC;                  // 0x3ec
    TINT m_iUnk3F0;                    // 0x3f0
    TFLOAT m_fUnk3F4;                  // 0x3f4
    TUnk7F02CameraElem *m_pUnk3F8;     // 0x3f8
    TINT m_iUnk3FC;                    // 0x3fc
    TUnk7F02CameraParam m_aParams[28]; // 0x400
    TUINT8 *m_pUnk550;                 // 0x550
    TUINT8 *m_pUnk554;                 // 0x554
    TUINT8 *m_pUnk558;                 // 0x558
    TUINT8 *m_pUnk55C;                 // 0x55c
    TUnk7F02CameraList *m_pUnk560;     // 0x560
    TINT m_aUnk564[5];                 // 0x564
};

#endif
