# units2.py <map> <out>: core, outside, greece: obj_index start end obj sym ; symbols split units
import re,sys,bisect
objs,syms=[],[]
for l in open(sys.argv[1],errors='replace'):
    l=l.rstrip('\r\n')
    m=re.match(r'\s*\.text\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)',l)
    if m:
        s,n,p=int(m[1],16),int(m[2],16),re.sub(r'^build(\.eu)?/','',m[3]).replace('asm.eu/','asm/')
        if not n or s<0x80000000: continue
        if 'overlay_' in p and not ('/overlay_gameplay/outside/' in p or '/overlay_level/greece/' in p): continue
        p=re.sub(r'.*libultra_rom.a:?\(?([a-z]+\.o)\)?',r'lib/libultra_rom.a:\1',p) if 'libultra_rom' in p else p
        objs.append((s&0xffffffff,n,p)); continue
    m=re.match(r'\s+0x([0-9a-f]{8,16})\s+([A-Za-z_][\w.$]*)\s*$',l)
    if m: syms.append((int(m[1],16)&0xffffffff,m[2]))
objs.sort(); syms.sort(); A=[a for a,_ in syms]
o=open(sys.argv[2],'w')
for s,n,p in objs:
    i=bisect.bisect_left(A,s); pts=[(s,'^')]
    while i<len(syms) and syms[i][0]<s+n:
        if syms[i][0]!=pts[-1][0]: pts.append(syms[i])
        elif pts[-1][1]=='^': pts[-1]=(syms[i][0],'^')
        i+=1
    for k,(a,nm) in enumerate(pts):
        b=pts[k+1][0] if k+1<len(pts) else s+n
        o.write(f"{a:x} {b:x} {p} {nm}\n")
print(len(objs))
