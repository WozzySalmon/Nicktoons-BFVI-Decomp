import re
def w(s): return 'TS16_LITERAL("'+''.join('\\000'+c for c in s)+'\\000")'
G='&lbl_80135224->m_pUnk58->'
def title(t,style='34'): return f'    m_oUnk2C.Unk7F06BA6C({t}, {G}m_aUnk{style});\n'
def item(t,pre=''): return f'    {pre}m_oUnk2C.Unk7F06B9DC({t}, {G}m_aUnk374, {G}m_aUnk10C);\n'
def finish(sel=0): return (f'    m_oUnk2C.Unk7F06C580({G}m_aUnk374, {G}m_aUnk3EC, {G}m_aUnk580);\n'
  f'    m_oUnk2C.Unk7F06BD38({sel});\n    ABaseMenuState::OnInsertion();\n')
def loc(n): return f'lbl_80135774->Unk7F18ECE0({n:#x})'
def ins(cls,body): return f'\nvoid {cls}::OnInsertion()\n{{\n{body}}}\n'
def reg(c):
    return f'''TClass *{c}::GetClass() const {{ return &ms_oClass; }}
TObject *{c}::CreateTObject() {{ return (TObject *)new {c}(); }}
TObject *{c}::CreateTObjectInPlace(void *a_pPtr) {{ return (TObject *)new (a_pPtr) {c}(); }}
void {c}::InitialiseClass() {{}}
void {c}::DeinitialiseClass() {{}}
TClass {c}::ms_oClass("{c}", &ABaseMenuState::ms_oClass, {c}::CreateTObject, {c}::CreateTObjectInPlace,
                       {c}::InitialiseClass, {c}::DeinitialiseClass, 0x10000,
                       sizeof({c}), 4);
'''
