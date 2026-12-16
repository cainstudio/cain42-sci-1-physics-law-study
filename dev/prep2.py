# formulas -> token trees in the search grammar (variables made anonymous), for leave-one-out lessons
import ast,csv,collections
T=['var','1','2','3','pi','sqrt','sq','exp','sin','cos','neg','log','asin','+','-','*','/']; I={t:i for i,t in enumerate(T)}
def conv(n):
    if isinstance(n,ast.Name): return ['pi'] if n.id=='pi' else ['var']
    if isinstance(n,ast.Constant): return {1:['1'],2:['2'],3:['3'],4:['sq','2'],5:['+','2','3'],6:['*','2','3'],8:['*','2','sq','2']}[int(n.value)]
    if isinstance(n,ast.UnaryOp): return ['neg']+conv(n.operand)
    if isinstance(n,ast.Call): return [{'ln':'log','arcsin':'asin'}.get(n.func.id,n.func.id)]+conv(n.args[0])
    a=conv(n.left)
    if isinstance(n.op,ast.Pow):
        p=int(n.right.value); return {2:['sq']+a,3:['*']+a+['sq']+a,4:['sq','sq']+a,5:['*']+a+['sq','sq']+a}[p]
    return [{ast.Add:'+',ast.Sub:'-',ast.Mult:'*',ast.Div:'/'}[type(n.op)]]+a+conv(n.right)
names={l.split()[0] for l in open('dev/tasks.txt') if len(l.split())==2 and not l[0].isdigit() and l.split()[0][0] in 'I'}
f=open('dev/trees.txt','w');k=0;sk=collections.Counter()
for r in csv.DictReader(open('eq_WassimTenachi.csv',encoding='utf-8-sig')):
    nm=r['Filename'].strip()
    if not nm: continue
    t=conv(ast.parse(r['Formula'],mode='eval').body)
    if any(x not in I for x in t): print('not expressible:',nm); continue
    f.write(nm+' '+' '.join(str(I[x]) for x in t)+'\n'); k+=1; sk[tuple(t)]+=1
print('trees',k,'distinct shapes',len(sk),'tasks',len(names))
