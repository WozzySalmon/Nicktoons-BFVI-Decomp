// Unit 0x7F03CEA8-0x7F03CF5C: a state that only runs the box collision tests.
#include <new>
#include "toshi/TObject.h"
#include "game/AGameState.h"

class AOBBTests {
public:
    AOBBTests();
    ~AOBBTests();
    void Unk7F086204();

    TUINT8 m_aUnk00[0x4];
};

class TUnk7F03CEA8 : public AGameState {
public:
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    virtual ~TUnk7F03CEA8();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
};

TFLOAT TUnk7F03CEA8::UnkStripped() { return -1.0f; }

TUnk7F03CEA8::~TUnk7F03CEA8() {}

TBOOL TUnk7F03CEA8::OnUpdate(TFLOAT a_fDeltaTime)
{
    AOBBTests oTests;
    oTests.Unk7F086204();
    return TTRUE;
}

void TUnk7F03CEA8::OnInsertion() {}

void TUnk7F03CEA8::OnRemoval() {}

void TUnk7F03CEA8::OnActivate()
{
    AGameState::OnActivate();
}

void TUnk7F03CEA8::OnDeactivate()
{
    AGameState::OnDeactivate();
}
