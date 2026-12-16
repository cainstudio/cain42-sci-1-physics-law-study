import sys,re
R={}
for f in sys.argv[1:]:
    for l in open(f):
        m=re.match(r'^(I+\.\d+\.\w+)((?:\s+\d+){6})\s*$',l)
        if m: R[m[1]]=list(map(int,m[2].split()))
A=['plain','plain+scale','uniform','uniform+scale','learned','learned+scale']; B=[2000,20000,200000,2000000]
print('laws',len(R)); print('%-15s'%'tries',*['%8d'%b for b in B])
for i,a in enumerate(A): print('%-15s'%a,*['%8d'%sum(0<r[i]<=b for r in R.values()) for b in B])
x=[k for k,r in R.items() if r[5] and not r[1]]; y=[k for k,r in R.items() if r[1] and not r[5]]; print('learned+scale only',len(x),x); print('plain+scale only',len(y),y)
