# Builds the test laws from ODEBench (equations collected by other researchers from biology, chemistry, physics and more).
# Fixed rule, no choosing by hand: each right-hand side is one law; its state variables and constants are all inputs the engine may set.
# The downloaded file is read as text only and never executed. Every decision is written to laws_decisions.tsv.
import ast,collections,itertools
import sympy as sp
T=['var','1','2','3','pi','sqrt','sq','exp','sin','cos','neg','log','asin','+','-','*','/']; I={t:i for i,t in enumerate(T)}
class No(Exception): pass
F={'sqrt':sp.sqrt,'exp':sp.exp,'sin':sp.sin,'cos':sp.cos,'log':sp.log,'ln':sp.log,'asin':sp.asin,'arcsin':sp.asin,'tan':sp.tan,'cot':sp.cot,'tanh':sp.tanh,'sinh':sp.sinh,'cosh':sp.cosh,'Abs':sp.Abs,'abs':sp.Abs}
def read(n):
    if isinstance(n,ast.Expression): return read(n.body)
    if isinstance(n,ast.Name): return sp.pi if n.id=='pi' else sp.Symbol(n.id)
    if isinstance(n,ast.Constant) and type(n.value) in (int,float): return sp.nsimplify(str(n.value),rational=True)
    if isinstance(n,ast.UnaryOp): return -read(n.operand) if isinstance(n.op,ast.USub) else read(n.operand)
    if isinstance(n,ast.Call) and isinstance(n.func,ast.Name) and n.func.id in F and len(n.args)==1: return F[n.func.id](read(n.args[0]))
    if isinstance(n,ast.BinOp):
        a,b=read(n.left),read(n.right); o=type(n.op)
        if o is ast.Add: return a+b
        if o is ast.Sub: return a-b
        if o is ast.Mult: return a*b
        if o is ast.Div: return a/b
        if o is ast.Pow: return a**b
    raise No('unreadable part '+type(n).__name__)
def conv(e,ix):
    if e.is_Symbol: return [100+ix[e]]
    if e==sp.pi: return [I['pi']]
    if e.is_Integer:
        n=int(e)
        if n<0: return [I['neg']]+conv(sp.Integer(-n),ix)
        S={1:['1'],2:['2'],3:['3'],4:['sq','2'],5:['+','2','3'],6:['*','2','3'],8:['*','2','sq','2']}
        if n in S: return [I[x] for x in S[n]]
        raise No('a number outside the engine\'s set')
    if e.is_Rational: return [I['/']]+conv(sp.Integer(e.p),ix)+conv(sp.Integer(e.q),ix)
    if e.is_Pow:
        b,p=e.args
        if p==-1: return [I['/'],I['1']]+conv(b,ix)
        if p.is_number and p<0: return [I['/'],I['1']]+conv(sp.Pow(b,-p),ix)
        if p==sp.Rational(1,2): return [I['sqrt']]+conv(b,ix)
        if p==2: return [I['sq']]+conv(b,ix)
        if p==3: return [I['*']]+conv(b,ix)+[I['sq']]+conv(b,ix)
        if p==4: return [I['sq'],I['sq']]+conv(b,ix)
        raise No('a power the engine lacks')
    if e.is_Mul:
        n,d=e.as_numer_denom()
        if d!=1: return [I['/']]+conv(n,ix)+conv(d,ix)
    if e.is_Add or e.is_Mul:
        a=list(e.args); o=[]
        for x in a[:-1]: o+=[I['+'] if e.is_Add else I['*']]+conv(x,ix)
        return o+conv(a[-1],ix)
    for f,n in ((sp.exp,'exp'),(sp.sin,'sin'),(sp.cos,'cos'),(sp.log,'log'),(sp.asin,'asin')):
        if isinstance(e,f): return [I[n]]+conv(e.args[0],ix)
    raise No('a function the engine lacks')
def canon(e,v): # same form, whatever the inputs are called
    z=[sp.Symbol(f'z{i}',positive=True) for i in range(len(v))]
    return min(sp.srepr(sp.expand(sp.together(e.subs(dict(zip(v,p)),simultaneous=True)))) for p in itertools.permutations(z))
def back(t,v):
    def r(i):
        c=t[i]
        if c>=100: return v[c-100],i+1
        n=T[c]
        if n in '123': return sp.Integer(n),i+1
        if n=='pi': return sp.pi,i+1
        a,i=r(i+1)
        if c<13: return {'sqrt':sp.sqrt,'sq':lambda x:x**2,'exp':sp.exp,'sin':sp.sin,'cos':sp.cos,'neg':lambda x:-x,'log':sp.log,'asin':sp.asin}[n](a),i
        b,i=r(i); return (a+b if n=='+' else a-b if n=='-' else a*b if n=='*' else a/b),i
    return r(0)[0]
shapes={}
for l in open('../dev/sim.txt'):
    w=l.split(); n=int(w[1]); t=list(map(int,w[3+2*n:])) if False else list(map(int,w[2+2*n+1:])); v=[sp.Symbol(f'q{i}',positive=True) for i in range(n)]; shapes[canon(back(t,v),v)]='a practice law'
eqs=[]
for n in ast.walk(ast.parse(open('src/strogatz_equations.py').read())):
    if isinstance(n,ast.Dict):
        d={k.value:x.value for k,x in zip(n.keys,n.values) if isinstance(k,ast.Constant) and isinstance(x,ast.Constant)}
        if 'eq' in d and 'id' in d: eqs.append(d)
eqs.sort(key=lambda d:d['id']); why=collections.Counter(); laws=[]; log=[]
for d in eqs:
    for k,s in enumerate(d['eq'].split('|')):
        nm=f"ODE{d['id']}.{k+1}"
        try:
            e=read(ast.parse(s.strip().replace('^','**'),mode='eval')); v=sorted(e.free_symbols,key=str)
            if not 2<=len(v)<=4: raise No(f'{len(v)} inputs')
            pv=[sp.Symbol(f'p{i}',positive=True) for i in range(len(v))]; e=e.subs(dict(zip(v,pv)),simultaneous=True); t=conv(e,{x:i for i,x in enumerate(pv)})
            if len(t)>38: raise No('too long')
            c=canon(e,pv)
            if c in shapes: raise No('same form as '+shapes[c])
            shapes[c]='an earlier test law'; laws.append(f"{nm} {len(v)} "+' '.join(['1.0 5.0']*len(v))+f" {len(t)} "+' '.join(map(str,t))); r='kept'
        except No as x: r=str(x)
        why[r]+=1; log.append(f"{nm}\t{r}\t{s.strip()}\t{d.get('eq_description','')}")
open('laws.txt','w').write('\n'.join(laws)+'\n'); open('laws_decisions.tsv','w').write('\n'.join(log)+'\n')
print('equations',len(log)); [print(f'  {n:3d} {r}') for r,n in why.most_common()]; print('inputs among kept',dict(collections.Counter(l.split()[1] for l in laws)))
