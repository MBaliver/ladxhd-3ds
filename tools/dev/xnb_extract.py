import sys, struct, json, os
from PIL import Image
def r7(b,p):
    v=s=0
    while True:
        c=b[p];p+=1;v|=(c&0x7f)<<s;s+=7
        if c<0x80: return v,p
def rstr(b,p):
    n,p=r7(b,p); return b[p:p+n].decode(),p+n
def tex(b,p):
    fmt,w,h,mips=struct.unpack_from('<iiii',b,p);p+=16
    sz,=struct.unpack_from('<i',b,p);p+=4
    assert fmt==0,fmt
    im=Image.frombytes('RGBA',(w,h),bytes(b[p:p+sz]));p+=sz
    for _ in range(mips-1):
        s2,=struct.unpack_from('<i',b,p);p+=4+s2
    return im,p
def head(path):
    b=open(path,'rb').read(); assert b[:3]==b'XNB' and not b[5]&0x80
    p=10; n,p=r7(b,p); rd=[]
    for _ in range(n):
        s,p=rstr(b,p); p+=4; rd.append(s)
    _,p=r7(b,p); _,p=r7(b,p); return b,p,rd
def rects(b,p):
    _,p=r7(b,p); n,=struct.unpack_from('<i',b,p);p+=4
    return [list(struct.unpack_from('<iiii',b,p+16*i)) for i in range(n)],p+16*n
src,out=sys.argv[1],sys.argv[2]
for f in sys.argv[3:]:
    b,p,rd=head(f); name=os.path.splitext(os.path.basename(f))[0]
    if 'SpriteFont' in rd[0]:
        _,p=r7(b,p); im,p=tex(b,p)
        g,p=rects(b,p); c,p=rects(b,p)
        _,p=r7(b,p); n,=struct.unpack_from('<i',b,p);p+=4; chars=[]
        for _ in range(n):
            # BinaryReader.ReadChar: UTF-8
            l=1 if b[p]<0x80 else 2 if b[p]<0xe0 else 3 if b[p]<0xf0 else 4
            chars.append(ord(b[p:p+l].decode()));p+=l
        ls,sp=struct.unpack_from('<if',b,p);p+=8
        _,p=r7(b,p); n,=struct.unpack_from('<i',b,p);p+=4
        k=[list(struct.unpack_from('<fff',b,p+12*i)) for i in range(n)]
        im.save(f'{out}/{name}.png')
        json.dump(dict(spacing=sp,lineSpacing=ls,glyphs=[dict(c=ch,g=g[i],crop=c[i],k=k[i]) for i,ch in enumerate(chars)]),open(f'{out}/{name}.json','w'))
    else:
        im,p=tex(b,p); im.save(f'{out}/{name}.png')
    print(name,rd[0][:60])
