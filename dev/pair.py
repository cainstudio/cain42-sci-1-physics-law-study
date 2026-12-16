import sys,math
A=['no lessons','plain','nofb-taught','plain-taught','frozen','feedback','true','direct','hand','counts-only'][:int(sys.argv[2])]
R=[list(map(int,l.split('\t')[2:])) for l in open(sys.argv[1]) if l.startswith('R\t')]; print(len(R),{a:sum(r[i]>0 for r in R) for i,a in enumerate(A)})
f=A.index('feedback')
for i,a in enumerate(A):
    if i==f: continue
    u=sum(r[f]>0 and r[i]==0 for r in R); d=sum(r[i]>0 and r[f]==0 for r in R); k=u+d; print('feedback v %-12s +%d -%d p %.3g'%(a,u,d,min(1,2*sum(math.comb(k,j) for j in range(max(u,d),k+1))/2**k) if k else 1))
