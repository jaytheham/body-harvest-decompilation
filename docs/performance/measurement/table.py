import json,sys,statistics as st
def load(p):
    d=json.load(open(p)); rows=d['rows']
    def s(idx,filt=None):
        v=[r[idx]/46875.0 for r in rows if r[idx]>0 and (filt is None or r[1] in filt)]
        return dict(n=len(v),min=min(v),median=st.median(v),max=max(v),mean=st.mean(v),p95=sorted(v)[int(len(v)*.95)])
    return dict(d=d,cpu=s(4),gfx=s(5),cpun=s(4,{1}),gfxn=s(5,{1}),frames=max(r[3] for r in rows),vis=d['endVI']-d['startVI'])
def tbl(a,b,ka,title):
    out=[f"| {title} | Before | After | Change |","|---|---:|---:|---:|"]
    for k in ['min','median','max','mean','p95']:
        x=a[ka][k];y=b[ka][k]
        out.append(f"| {k} | {x:.3f} | {y:.3f} | {y-x:+.3f} |")
    return "\n".join(out)
if __name__=='__main__':
    a=load(sys.argv[1]); b=load(sys.argv[2])
    if len(sys.argv)>3 and sys.argv[3]=='imp':
        print(f"{a['cpu']['mean']-b['cpu']['mean']:.2f}"); sys.exit()
    print("### Whole demo sequence (all frames from demo start to level end, including the level-start cutscene)\n")
    print(tbl(a,b,'cpu','CPU frame preparation (ms)')); print()
    print(tbl(a,b,'gfx','Graphics task latency (ms)')); print()
    print("### Normal gameplay frames only (gameplayMode = NORMAL)\n")
    print(tbl(a,b,'cpun','CPU frame preparation (ms)')); print()
    print(tbl(a,b,'gfxn','Graphics task latency (ms)')); print()
    print("| Run | Before | After |\n|---|---:|---:|")
    print(f"| Game frames simulated | {a['frames']} | {b['frames']} |")
    print(f"| CPU samples (frames timed) | {a['cpu']['n']} | {b['cpu']['n']} |")
    print(f"| Demo length (video fields) | {a['vis']} | {b['vis']} |")
    print(f"| Demo length (s, 59.83 Hz NTSC) | {a['vis']/59.826:.2f} | {b['vis']/59.826:.2f} |")
