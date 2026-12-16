import random,math
A=['given','random','one-gen','no-reuse','recursive','claude','all-work']
R={l.split('\t')[1]:list(map(float,l.split('\t')[2:])) for l in open('dev/s8.log') if l.startswith('R\t')}
N=list(R); g=random.Random(1)
def cmp(a,b):
    x=[R[k][A.index(a)]-R[k][A.index(b)] for k in N]; n=len(x); bs=sorted(sum(g.choices(x,k=n))/n for _ in range(5000)); u=sum(v>1e-9 for v in x); d=sum(v<-1e-9 for v in x); k=u+d
    print(f'{a} - {b}: {100*sum(x)/n:+.1f} [{100*bs[124]:+.1f},{100*bs[4874]:+.1f}] points, laws {u} up {d} down, p {min(1,2*sum(math.comb(k,i) for i in range(max(u,d),k+1))/2**k) if k else 1:.3g}')
print('within 3000 measurements',len(N),'laws')
for b in ('given','random','one-gen','no-reuse','claude','all-work'): cmp('recursive',b)
cmp('no-reuse','given'); cmp('no-reuse','random'); cmp('claude','given')
print('differing laws',A)
for k in N:
    if len(set(R[k]))>1: print(' ',k,R[k])
