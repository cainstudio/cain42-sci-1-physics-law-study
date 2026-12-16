import random,math
A=['none','split','list','random','hand','once','six','random+practice']
R={l.split('\t')[1]:list(map(float,l.split('\t')[2:])) for l in open('dev/s6.log') if l.startswith('R\t')}
N=list(R); g=random.Random(1)
def cmp(a,b,ks=N):
    x=[R[k][A.index(a)]-R[k][A.index(b)] for k in ks]; n=len(x); bs=sorted(sum(g.choices(x,k=n))/n for _ in range(5000)); u=sum(v>1e-9 for v in x); d=sum(v<-1e-9 for v in x); k=u+d
    print(f'{a} - {b}: {100*sum(x)/n:+.1f} [{100*bs[124]:+.1f},{100*bs[4874]:+.1f}] points, laws {u} up {d} down, p {min(1,2*sum(math.comb(k,i) for i in range(max(u,d),k+1))/2**k) if k else 1:.3g}')
print('within 200 measurements'); [cmp('six',b) for b in ('random','list','hand','split','once','none','random+practice')]
print('unsolved by learned order in every seed:',[k for k in N if R[k][6]==0]); print('solved by learned, never by split only:',[k for k in N if R[k][6]>0 and R[k][1]==0])
