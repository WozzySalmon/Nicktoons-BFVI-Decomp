// Unit 0x7F03FFA4-0x7F04229C: ALoadLevelState and its event timer.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "game/AGameState.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F18DC14.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk801350BC.h"

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");

// A timer that also tells lbl_801352C8 when it starts and stops.
class TUnk7F03FFA4 {
public:
    TUnk7F03FFA4();

    void Unk7F0401E0() __asm__("fn_7F0401E0");
    void Unk7F040238() __asm__("fn_7F040238");
    void Unk7F040260() __asm__("fn_7F040260");

    TUnk7F008A70 m_oUnk00;
    virtual ~TUnk7F03FFA4();
};

class TUnk7F006D18 {
public:
    TBOOL Unk7F006D18() __asm__("fn_7F006D18");
};

class ALoadLevelState : public AGameState {
    TDECLARE_CLASS();

public:
    ALoadLevelState(const TCHAR *a_szLevel = "Level1");
    virtual ~ALoadLevelState();

    virtual void Unk7F045AF8();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0404DC");
    virtual void OnInsertion() __asm__("fn_7F041170");
    virtual void OnRemoval() __asm__("fn_7F041314");

    void Unk7F0404A0(const TCHAR *a_szName, TString8 &a_rOut) __asm__("fn_7F0404A0");
    void Unk7F04116C() __asm__("fn_7F04116C");
    void Unk7F040DF0(TINT a_iUnk) __asm__("fn_7F040DF0");
    void Unk7F041E84() __asm__("fn_7F041E84");

    TINT m_iUnk2C;           // 0x2C
    TUnk7F006D18 *m_pUnk30;  // 0x30
    TINT m_iUnk34;           // 0x34
    TINT m_iUnk38;           // 0x38
    TINT m_iUnk3C;           // 0x3C
    TString8 m_oUnk40;       // 0x40: the level's name
    TINT m_iUnk4C;           // 0x4C
    TINT m_iUnk50;           // 0x50
    TINT m_iUnk54;           // 0x54
    TINT m_iUnk58;           // 0x58
    TUINT8 m_aUnk5C[0x8];
    TUnk7F071B74 m_oUnk64;   // 0x64
    TUnk7F071B74 m_oUnk1D8;  // 0x1D8
    TINT m_iUnk34C;          // 0x34C
    TUINT8 m_aUnk350[0x100];
    TFLOAT m_fUnk450;        // 0x450
    TUnk7F18DC14 m_oUnk454;  // 0x454
    TUINT8 m_aUnk4CC[0x4];
    TVector4 m_oUnk4D0;      // 0x4D0
    TVector4 m_oUnk4E0;      // 0x4E0
};

extern ALoadLevelState *lbl_801351A0 __asm__("lbl_801351A0");

TUnk7F03FFA4::TUnk7F03FFA4() {}

TUnk7F03FFA4::~TUnk7F03FFA4() {}

void TUnk7F03FFA4::Unk7F0401E0()
{
    m_oUnk00.Unk7F00976C(6, 0, -1.0f);
    m_oUnk00.Unk7F00976C(7, 0, -1.0f);
    lbl_801352C8->Unk7F08BAA8();
}

void TUnk7F03FFA4::Unk7F040238()
{
    m_oUnk00.Unk7F008B20();
    lbl_801352C8->Unk7F08BAE8();
}

void TUnk7F03FFA4::Unk7F040260()
{
    m_oUnk00.Unk7F008D94();
}

TDEFINE_CLASS_EXTERN(ALoadLevelState, AGameState, 0x10000, 16);

TObject *ALoadLevelState::CreateTObject() { return new ALoadLevelState(); }
TObject *ALoadLevelState::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ALoadLevelState(); }

ALoadLevelState::ALoadLevelState(const TCHAR *a_szLevel)
    : m_iUnk2C(0), m_pUnk30(TNULL), m_iUnk34(0), m_iUnk38(0), m_iUnk3C(0), m_oUnk40(a_szLevel),
      m_iUnk4C(0), m_iUnk50(0), m_iUnk54(0), m_iUnk58(0), m_iUnk34C(0), m_fUnk450(0.0f),
      m_oUnk4D0(TVector4::VEC_ZERO), m_oUnk4E0(TVector4::VEC_ZERO)
{
    lbl_801351A0 = this;
    lbl_801350BC->Unk7F0128C0();
    m_oUnk64.Unk7F18C67C(0.0f);
    m_oUnk1D8.Unk7F18C67C(0.0f);
}

ALoadLevelState::~ALoadLevelState()
{
    lbl_801351A0 = TNULL;
}

void ALoadLevelState::Unk7F0404A0(const TCHAR *a_szName, TString8 &a_rOut)
{
    a_rOut.Format("data/%s/%s", m_oUnk40.m_pBuffer, a_szName);
}

void ALoadLevelState::Unk7F04116C() {}

void ALoadLevelState::Unk7F041E84()
{
    if (!m_pUnk30->Unk7F006D18())
        Unk7F040DF0(4);
}

void ALoadLevelState::Unk7F045AF8() {}
