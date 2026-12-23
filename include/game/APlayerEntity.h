#ifndef GAME_APLAYERENTITY_H
#define GAME_APLAYERENTITY_H

#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "game/TUnk7F0CFlags.h"

struct TUnk7F116E94Params;
class TVector4;

class APlayerEntity : public TObject {
public:
    void Unk7F0FF9CC(TINT a_iState) __asm__("Unk7F0FF9CC__13APlayerEntity");
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0C23A4(TUnk7F116E94Params *a_pParams) __asm__("fn_7F0C23A4");
    void Unk7F0C3E38(void *a_pArg1, void *a_pArg2) __asm__("fn_7F0C3E38");
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");
    void Unk7F0FF3DC() __asm__("fn_7F0FF3DC");
    void Unk7F0FF464() __asm__("fn_7F0FF464");
    void Unk7F0FF594() __asm__("fn_7F0FF594");
    void Unk7F0FFA80() __asm__("fn_7F0FFA80");
    void Unk7F101138() __asm__("fn_7F101138");
    void Unk7F101590(TFLOAT a_fDelta) __asm__("fn_7F101590");
    void Unk7F1019BC() __asm__("fn_7F1019BC");
    void Unk7F104BF8() __asm__("fn_7F104BF8");
    TBOOL Unk7F106240() __asm__("fn_7F106240");
    void Unk7F108814(TINT a_iUnk) __asm__("fn_7F108814");
    TBOOL Unk7F1088E4() __asm__("fn_7F1088E4");
    void Unk7F109D0C() __asm__("fn_7F109D0C");
    void Unk7F109DA8() __asm__("fn_7F109DA8");
    TBOOL Unk7F109F9C() __asm__("fn_7F109F9C");
    TINT Unk7F10A0DC(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F10A0DC");
    TVector4 *Unk7F10B95C() __asm__("fn_7F10B95C");
    void Unk7F10BAA4(TINT a_iUnk) __asm__("fn_7F10BAA4");
    TVector4 Unk7F10BC6C() __asm__("fn_7F10BC6C");
    TFLOAT Unk7F10BCCC() __asm__("fn_7F10BCCC");
    static TClass ms_oClass;

    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12(const TVector4 &a_rcPosition);
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void *Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual TINT Unk80();
    virtual void Unk81();
    virtual TINT Unk82();

    const TVector4 &GetPosition() const { return m_oMatrix.GetTranslation(); }

    TUINT8 m_aUnk04[0xC];
    TMatrix44 m_oMatrix; // 0x10
    TUINT8 m_aUnk50[0x20];
    TUnk7F0CFlags *m_pUnk70; // 0x70
    TUINT8 m_aUnk74[0xAC];
    TINT m_iUnk120; // 0x120
};

#endif
