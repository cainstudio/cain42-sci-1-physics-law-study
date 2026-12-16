# Planned analysis. Usage: python3 analyze.py RAW_1pct [other raw files for the secondary table]
import random,sys
A=['42 given, learned order','+ random new tools','+ own, 1 generation','+ own, 3 gens, no reuse','+ own, 3 gens, recursive','+ 8 tools by Claude','given + all invention work','42 given, random order']
def load(f):
    d={};p={}
    for l in open(f):
        w=l.rstrip('\n').split('\t')
        if w[0]=='T': d.setdefault(w[2],{})[int(w[1]),int(w[3])]=(w[4]=='1',int(w[5]))
        if w[0]=='PRACTICE': p[int(w[1])]=int(w[2])/int(w[3])
    return d,p
def score(d,arm,cap,seeds): # share of seeds in which each law was solved within the cap
    c=cap if callable(cap) else (lambda s:cap)
    return {n:sum(v[s,arm][0] and v[s,arm][1]<=c(s) for s in seeds)/len(seeds) for n,v in d.items()}
def test(x,g):
    n=len(x);m=sum(x)/n;b=sorted(sum(g.choices(x,k=n))/n for _ in range(10000));nz=[v for v in x if abs(v)>1e-12];B=100000;hit=sum(abs(sum(v if g.random()<.5 else -v for v in nz))>=abs(sum(nz))-1e-9 for _ in range(B)) if nz else B
    return 100*m,100*b[249],100*b[9749],(hit+1)/(B+1),sum(v>1e-9 for v in x),sum(v<-1e-9 for v in x)
d,p=load(sys.argv[1]);S=sorted(p);assert all(len(v)==8*len(S) for v in d.values()),'incomplete run'
free=lambda s:400+p[s]
P=[('T1 own tools (recursive) v given tools + all invention work, 3000',4,3000,6,3000),('T2 recursive v no reuse, 3000',4,3000,3,3000),('T3 learned v random order, 400',0,400,7,400),('T4 learned, 400 v random order, 400 + its share of practice measurements',0,400,7,free)]
g=random.Random(42);O=[]
for nm,a,ca,b,cb in P:
    u,v=score(d,a,ca,S),score(d,b,cb,S);O.append((nm,)+test([u[k]-v[k] for k in d],g))
order=sorted(range(len(O)),key=lambda i:O[i][4]);h={};m=0
for r,i in enumerate(order): m=max(m,min(1,(len(O)-r)*O[i][4]));h[i]=m
print(f'{len(d)} laws, {len(S)} seeds, mean practice share {sum(p.values())/len(p):.0f} measurements per test law')
for i,(nm,x,lo,hi,q,u,w) in enumerate(O): print(f"{nm}\n   {x:+.1f} points [{lo:+.1f}, {hi:+.1f}], laws {u} up {w} down, p {q:.5f}, Holm {h[i]:.5f}: {'SUPPORTED' if x>=3 and lo>0 and h[i]<.05 else 'NOT SUPPORTED'}")
for f in sys.argv[1:]:
    e,pp=load(f);SS=sorted(pp);print(f'\n{f}: % of laws solved within 200 / 400 / 800 / 3000 measurements')
    for a in range(8): print(f'  {A[a]:28s}'+''.join(f'{100*sum(score(e,a,c,SS).values())/len(e):7.1f}' for c in (200,400,800,3000)))
