import struct,sys
d=open('orig/GU6E78/main_vm.dol','rb').read()
o=struct.unpack('>18I',d[:72]);a=struct.unpack('>18I',d[72:144]);s=struct.unpack('>18I',d[144:216])
def rd(x,n):
    for i in range(18):
        if a[i]<=x<a[i]+s[i]: return d[o[i]+x-a[i]:][:n]
if __name__=='__main__':
    for r in sys.argv[1:]:
        lo,hi=[int(v,16) for v in r.split('-')]; print('--',r)
        for x in range(lo,hi,16):
            b=rd(x,min(16,hi-x)); print('%08x'%x,b.hex(' ',4).ljust(36),''.join(chr(c) if 32<=c<127 else '.' for c in b))
