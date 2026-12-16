import csv,math,random,sys,re
# one block per equation: name, variables, 192 random settings inside the published ranges, true value at each
f=open('dev/tasks.txt','w'); n=0
for r in csv.DictReader(open('eq_WassimTenachi.csv',encoding='utf-8-sig')):
    if not r['Filename'].strip(): continue
    V=[(r[f'v{i}_name'],float(r[f'v{i}_low']),float(r[f'v{i}_high'])) for i in range(1,11) if (r.get(f'v{i}_name') or '').strip()]
    if len(V)>4: continue
    code=compile(re.sub(r'(?<![\w.])(\d+)(?![\w.])',r'\1.0',r['Formula']),'f','eval'); rng=random.Random('sci1dev'+r['Filename']); env={k:getattr(math,k) for k in('exp','sqrt','sin','cos','tanh','pi')}; env.update(ln=math.log,arcsin=math.asin)
    P=[];t=0
    while len(P)<192 and t<20000:
        t+=1; x=[rng.uniform(a,b) for _,a,b in V]
        try: y=eval(code,env,dict(zip([v[0] for v in V],x)))
        except (ValueError,ZeroDivisionError,OverflowError): continue
        if isinstance(y,float) and math.isfinite(y): P.append(x+[y])
    if len(P)<192: continue
    f.write(f"{r['Filename'].strip()} {len(V)}\n"+''.join(' '.join(map(repr,p))+'\n' for p in P)); n+=1
print('equations with at most 4 variables',n)
