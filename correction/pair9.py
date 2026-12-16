# paired comparison of the corrected reruns, law by law
import random,math,sys
A=['given','random tools','one-gen','no-reuse','recursive','claude','given+all work','random order']
def load(f,cap):
    d={}
    for l in open(f):
        if l.startswith('T\t'):
            _,s,n,a,ok,q=l.split('\t'); d.setdefault(n,{}).setdefault(int(a),[]).append(int(ok) and int(q)<=cap)
    return {n:[sum(v[a])/len(v[a]) for a in range(8)] for n,v in d.items()}
for f in sys.argv[1:]:
    for cap,ps in ((3000,[('recursive','given'),('recursive','given+all work'),('recursive','no-reuse'),('recursive','claude'),('one-gen','given')]),(400,[('given','random order')]),(200,[('given','random order')])):
        R=load(f,cap); g=random.Random(1)
        for a,b in ps:
            x=[r[A.index(a)]-r[A.index(b)] for r in R.values()]; n=len(x); bs=sorted(sum(g.choices(x,k=n))/n for _ in range(5000)); u=sum(v>1e-9 for v in x); d=sum(v<-1e-9 for v in x); k=u+d
            print(f'{f} within {cap}: {a} - {b}: {100*sum(x)/n:+.1f} [{100*bs[124]:+.1f},{100*bs[4874]:+.1f}] laws {u} up {d} down p {min(1,2*sum(math.comb(k,i) for i in range(max(u,d),k+1))/2**k) if k else 1:.3g}')
