#ifndef TOSHI_TSHADER_H
#define TOSHI_TSHADER_H

#include "toshi/TObject.h"

class TShader : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    class TShaderList {
    public:
        TShaderList();
        void AddShader(TShader *a_pShader);
        void RemoveShader(TShader *a_pShader);

        TShader *m_pRoot;
    };

    TShader();
    virtual ~TShader();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush() = 0;
    virtual void EndFlush() = 0;
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual const TCHAR *GetShaderPrefix() = 0;
    virtual void Render(void *a_pRenderPacket) = 0;

    static TShaderList sm_oShaderList __asm__("lbl_80136394");

    TUINT32 m_State;
    TShader *m_pNextShader;
};

#endif
