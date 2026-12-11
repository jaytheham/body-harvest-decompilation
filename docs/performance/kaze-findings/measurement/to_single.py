# Convert double-precision usage in game C to single precision.
# usage: to_single.py file.c...   (edits in place, prints counts)
import re,sys
LIT=re.compile(r'(?<![\w.])((?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)(?![\w.])')
tok=re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|/\*.*?\*/|//[^\n]*', re.S)
tot=[0,0,0]
for p in sys.argv[1:]:
    s=open(p,encoding='utf-8').read(); out=[]; pos=0; c=[0,0,0]
    def code(t):
        lines=t.split('\n'); res=[]
        for ln in lines:
            if 'va_arg' in ln: res.append(ln); continue
            ln,n=LIT.subn(lambda m:m.group(1)+'f',ln); c[0]+=n
            ln,n=re.subn(r'\(\s*(?:f64|double)\s*\)','(f32)',ln); c[1]+=n
            if True:
                ln,n=re.subn(r'\b(?:f64|double)\b(?=\s+[A-Za-z_])','f32',ln); c[2]+=n
            res.append(ln)
        return '\n'.join(res)
    for m in tok.finditer(s):
        out.append(code(s[pos:m.start()])); out.append(m.group(0)); pos=m.end()
    out.append(code(s[pos:]))
    n=''.join(out)
    if n!=s: open(p,'w',encoding='utf-8').write(n)
    tot=[a+b for a,b in zip(tot,c)]
print('literals suffixed %d, casts %d, declarations %d'%tuple(tot))
