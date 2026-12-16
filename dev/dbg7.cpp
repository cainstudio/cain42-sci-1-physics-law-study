// Screen 7: the system builds new kinds of experiments by chaining steps onto tools it already has, and keeps those that crack a practice law it was stuck on.
// Derived from screen 6: the system chooses its own experiments, under a limit on measurements.
// 41 experiments are generated from basic operations. Each tests a guess about the law. Claude wrote the generator and the learning rule; the system learns which to try first.
#include <bits/stdc++.h>
using namespace std; const int M=16,K=6,S=17; // 0 var,1..4 constants,5..12 one input,13..16 two inputs
typedef vector<vector<double>> Tab; int ar(int s){return s<5?0:s<13?1:2;} int row(int s,int a){return 1+2*(s-5)+a;} const int R=1+2*12;
double u1(int s,double v){switch(s){case 5:return sqrt(v);case 6:return v*v;case 7:return exp(v);case 8:return sin(v);case 9:return cos(v);case 10:return -v;case 11:return log(v);default:return asin(v);}}
double u2(int s,double a,double b){return s==13?a+b:s==14?a-b:s==15?a*b:a/b;} const double CV[5]={0,1,2,3,M_PI};
int nv;vector<vector<double>> X;vector<double> Y;
double at(const vector<int>&s,const vector<double>&x){double st[40];int n=0;for(int i=s.size()-1;i>=0;i--){int c=s[i];if(c>=100)st[n++]=x[c-100];else if(c<5)st[n++]=CV[c];else if(c<13)st[n-1]=u1(c,st[n-1]);else{double a=st[--n];st[n-1]=u2(c,a,st[n-1]);}}return st[0];}
bool AFF=false;double YS=0;
bool fits(const vector<int>&s,bool scale,int m){if(AFF){double f0=at(s,X[0]);int j=1;double f1=0;for(;j<K;j++){f1=at(s,X[j]);if(!isfinite(f1)||!isfinite(f0))return false;if(fabs(f1-f0)>1e-9*(fabs(f0)+1e-300))break;}if(j==K)return false;double k=(Y[j]-Y[0])/(f1-f0),c=Y[0]-k*f0;for(int i=0;i<m;i++){double f=k*at(s,X[i])+c;if(!(fabs(f-Y[i])<=1e-7*fabs(Y[i])+1e-9*YS))return false;}return true;}double k=1;if(scale){double f=at(s,X[0]);if(!isfinite(f)||f==0)return false;k=Y[0]/f;}for(int i=0;i<m;i++){double f=k*at(s,X[i]);if(!(fabs(f-Y[i])<=1e-7*fabs(Y[i])+1e-12))return false;}return true;}
long ordered(const Tab&T,bool scale,long W,vector<int>&win){Tab C(R,vector<double>());for(int q=0;q<R;q++){for(int c=0;c<S;c++)C[q].push_back(-log(T[q][c])+(c==0?log(nv):0));}vector<double> mn(R,1e9);for(int it=0;it<40;it++)for(int q=0;q<R;q++)for(int c=0;c<S;c++){double k=C[q][c];for(int a=0;a<ar(c);a++)k+=mn[row(c,a)];mn[q]=min(mn[q],k);}
 vector<array<double,5>> pw;long n=0,res=0;bool go=true;vector<int> s,st;double lo=0,hi=1.5;function<void(double,double)> rec=[&](double u,double need){if(!go)return;if(st.empty()){if(u>=lo){if(++n>W){go=false;return;}if(fits(s,scale,K)&&fits(s,scale,M)){res=n;win=s;go=false;}}return;}if(s.size()>=28)return;int q=st.back();st.pop_back();double nd=need-mn[q];for(int c=0;c<S&&go;c++){double v=u+C[q][c],m=nd;for(int a=0;a<ar(c);a++)m+=mn[row(c,a)];if(v+m>=hi)continue;for(int a=ar(c)-1;a>=0;a--)st.push_back(row(c,a));for(int i=0;i<(c?1:nv)&&go;i++){s.push_back(c?c:100+i);rec(v,m);s.pop_back();}for(int a=0;a<ar(c);a++)st.pop_back();}st.push_back(q);};
 for(;go&&hi<80;lo=hi,hi+=1.5){st.assign(1,0);rec(0,mn[0]);}return res;}
// plain search by size with duplicates removed (the fair no-learning baseline)
long pool(bool scale,long W,size_t CAP,vector<int>*out=nullptr){typedef array<double,K> V;vector<V> v;vector<vector<int>> L(16);unordered_set<uint64_t> seen;long n=0,res=0;struct N{int op,a,b;};vector<N> e;function<void(int,vector<int>&)> str=[&](int i,vector<int>&o){o.push_back(e[i].op);if(e[i].op<100&&e[i].op>=5){str(e[i].a,o);if(e[i].op>=13)str(e[i].b,o);}};
 auto add=[&](int c,N q,const V&r){if(res||n>=W)return;n++;for(double z:r)if(!isfinite(z)||fabs(z)>1e12)return;uint64_t h=7;for(double z:r){float f=z==0?0:(float)z;uint32_t b;memcpy(&b,&f,4);h=(h^((b+8)>>4))*1099511628211ull;h^=h>>29;}if(!seen.insert(h).second)return;double k=scale?(r[0]?Y[0]/r[0]:NAN):1;bool ok=true;for(int i=0;i<K&&ok;i++)ok=fabs(k*r[i]-Y[i])<=1e-7*fabs(Y[i])+1e-12;if(ok||e.size()<CAP){e.push_back(q);if(ok){vector<int> s;str(e.size()-1,s);if(fits(s,scale,M)){res=n;if(out)*out=s;return;}}v.resize(e.size());v.back()=r;L[c].push_back(e.size()-1);}};
 for(int i=0;i<nv;i++){V r;for(int j=0;j<K;j++)r[j]=X[j][i];add(1,{100+i,0,0},r);}for(int c=1;c<5;c++){V r;r.fill(CV[c]);add(1,{c,0,0},r);}
 for(int c=2;c<16&&!res&&n<W;c++){for(int o=5;o<13;o++)for(size_t i=0;i<L[c-1].size()&&!res&&n<W;i++){int a=L[c-1][i];V r=v[a];for(auto&z:r)z=u1(o,z);add(c,{o,a,0},r);}for(int l=1;l<c-1;l++)for(size_t i=0;i<L[l].size();i++)for(size_t j=0;j<L[c-1-l].size()&&!res&&n<W;j++){int a=L[l][i],b=L[c-1-l][j];for(int o=13;o<17;o++){if((o==13||o==15)&&a>b)continue;V r;for(int q=0;q<K;q++)r[q]=u2(o,v[a][q],v[b][q]);add(c,{o,a,b},r);}}}return res;}

struct Law{string nm;int nv;vector<vector<double>> x;vector<double> y;};
void use(const Law&l){nv=l.nv;X=l.x;Y=l.y;}
void count(const vector<int>&s,Tab&C){vector<int> st{0};for(int c:s){if(c>=100)c=0;int q=st.back();st.pop_back();C[q][c]++;for(int a=ar(c)-1;a>=0;a--)st.push_back(row(c,a));}}
Tab norm(Tab C){for(auto&r:C){double s=0;for(double&x:r){x+=.3;s+=x;}for(double&x:r)x/=s;}return C;}


typedef vector<double> Vd;typedef function<double(const Vd&)> Fn;struct Sim{string nm;int n;Vd lo,hi;vector<int> t;};
double rnd(mt19937_64&g,double a,double b){return a+(b-a)*((g()>>11)*0x1p-53);}
struct Piece{Fn f;int n;Vd lo,hi,base;};
struct Step{int ty,a,p,rel;};struct Move{int kind,t,op,p,q;string nm;vector<Step> st;}; // kind 0 split into a sum after transform t, 1 split into a product, 2 join two inputs: p(u) op q(v)
vector<Move> MV;double phi(int k,double x){return k==0?x:k==1?x*x:sqrt(x);}double inv(int k,double y){return k==0?y:k==1?sqrt(y):y<0?NAN:y*y;}
double comb(int o,double a,double b){return o==0?a+b:o==1?a-b:o==2?a*b:a/b;}double undo(int o,double a,double w){return o==0?w-a:o==1?a-w:o==2?w/a:a/w;} // b with a op b = w
double tf(int t,double y){return t==5?log(y):t==0?y:t==1?y*y:t==2?1/y:t==3?exp(y):sin(y);}double ti(int t,double z){return t==5?exp(z):t==0?z:t==1?sqrt(z):t==2?1/z:t==3?log(z):asin(z);}
void makeMoves(){const char*T[5]={"id","sq","inv","exp","sin"},*P[3]={"","^2","^.5"};for(int t=0;t<5;t++)MV.push_back({0,t,0,0,0,string("sum after ")+T[t]});MV.push_back({1,0,0,0,0,"product"});for(int o=0;o<4;o++)for(int p=0;p<3;p++)for(int q=0;q<3;q++)MV.push_back({2,0,o,p,q,string("only u")+P[p]+"+-*/"[o]+"v"+P[q]});}
double fw(const vector<Step>&S,double y,double a,double b){for(auto&s:S)y=s.ty==0?tf(s.a,y):s.ty==1?comb(s.a,y,phi(s.p,s.rel?b:a)):y+s.a;return y;}
double bw(const vector<Step>&S,double y,double a,double b){for(int i=S.size()-1;i>=0;i--){auto&s=S[i];double u=phi(s.p,s.rel?b:a);y=s.ty==0?ti(s.a,y):s.ty==2?y-s.a:s.a==0?y-u:s.a==1?y+u:s.a==2?y/u:y*u;}return y;}
string sname(const Step&s){const char*T[6]={"","y^2","1/y","exp y","sin y","log y"};return s.ty==0?T[s.a]:s.ty==2?(s.a>0?"y+1":"y-1"):string("y")+"+-*/"[s.a]+(s.rel?"v":"u")+(s.p?"^2":"");}
Step rstep(mt19937_64&g){int k=g()%23;if(k<5)return{0,k+1,0,0};if(k<21){k-=5;return{1,k%4,(k/4)%2,k/8};}return{2,k==21?1:-1,0,0};}
Move chain(Step s,Move m){m.st.insert(m.st.begin(),s);m.nm=sname(s)+", then "+m.nm;return m;}
struct Out{};long MEAS,MCAP,TRIES,LIM;const Tab*TT;vector<double> held,used,cost;const vector<int>*ORD;
double ask(const Piece&p,const Vd&x){return p.f(x);}
Vd pt(const Piece&p,mt19937_64&g){Vd x(p.n);for(int i=0;i<p.n;i++)x[i]=rnd(g,p.lo[i],p.hi[i]);return x;}
bool near_(double a,double b,double s){return fabs(a-b)<=1e-8*s;}
bool leaf(const Piece&p,long lim,mt19937_64&g,Fn&o,vector<Vd>&cx,Vd&cy){if(cx.empty())for(int t=0;t<200&&(int)cx.size()<M;t++){Vd x=pt(p,g);double y=ask(p,x);if(isfinite(y)){cx.push_back(x);cy.push_back(y);}}if((int)cx.size()<M)return false;
 nv=p.n;X=cx;Y=cy;AFF=false;bool konst=true;for(double y:Y)konst&=near_(y,Y[0],fabs(Y[0])+1e-300);if(konst){double c=Y[0];o=[c](const Vd&){return c;};return true;}lim=min(lim,LIM-TRIES);if(lim<=0)return false;vector<int> w;long r=ordered(*TT,true,lim,w);if(!r){TRIES+=lim;return false;}TRIES+=r;double k=Y[0]/at(w,X[0]);o=[w,k](const Vd&x){return k*at(w,x);};return true;}
bool solve(const Piece&p,mt19937_64&g,Fn&out);vector<Piece> STUCK;bool COLLECT=false;
// does the piece split? returns groups of inputs
vector<vector<int>> groups(const Piece&p,int t,bool mul,mt19937_64&g){int n=p.n;vector<int> c(n);iota(c.begin(),c.end(),0);for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){if(c[i]==c[j])continue;bool no=false;int ok=0;for(int r=0;r<6&&ok<2&&!no;r++){Vd a=pt(p,g),b=a,d=a,e=a;b[i]=e[i]=rnd(g,p.lo[i],p.hi[i]);d[j]=e[j]=rnd(g,p.lo[j],p.hi[j]);double A=ask(p,a),B=ask(p,b),D=ask(p,d),Z=ask(p,e);if(!mul){A=tf(t,A);B=tf(t,B);D=tf(t,D);Z=tf(t,Z);}if(!isfinite(A+B+D+Z))continue;ok++;if(mul?!near_(A*Z,B*D,fabs(A*Z)+fabs(B*D)):!near_(A+Z,B+D,fabs(A)+fabs(B)+fabs(D)+fabs(Z)))no=true;}if(no||ok<2){int x=c[i],y=c[j];for(int&k:c)if(k==y)k=x;if(all_of(c.begin(),c.end(),[&](int k){return k==c[0];}))return {{}};}}
 map<int,vector<int>> G;for(int i=0;i<n;i++)G[c[i]].push_back(i);vector<vector<int>> o;for(auto&z:G)o.push_back(z.second);return o;}
bool apply0(const Move&v,const Piece&p,mt19937_64&g,bool&holds,Fn&out,int A,int B){holds=false;
 if(v.kind<2){bool mul=v.kind==1;auto G=groups(p,v.t,mul,g);if(G.size()<2)return false;double y0=ask(p,p.base);if(!isfinite(y0)||(mul&&y0==0))return false;if(!mul&&v.t==1&&y0<0)return false;holds=true;int t=mul?0:v.t;double z0=tf(t,y0);vector<Fn> part;for(auto&s:G){Piece q;q.n=s.size();for(int i:s){q.lo.push_back(p.lo[i]);q.hi.push_back(p.hi[i]);q.base.push_back(p.base[i]);}Fn f=p.f;Vd b=p.base;q.f=[f,b,s,t](const Vd&x){Vd z=b;for(size_t i=0;i<s.size();i++)z[s[i]]=x[i];return tf(t,f(z));};Fn o;if(!solve(q,g,o))return false;part.push_back(o);}
  out=[part,G,z0,mul,t](const Vd&x){double r=mul?1:0;for(size_t k=0;k<G.size();k++){Vd y;for(int i:G[k])y.push_back(x[i]);double h=part[k](y);r=mul?r*h:r+h;}int e=(int)G.size()-1;return ti(t,mul?r/pow(z0,e):r-e*z0);};return true;}
 for(int a=0;a<p.n;a++)for(int b=0;b<p.n;b++){if(a==b||(A<0&&v.p==v.q&&b<a)||(A>=0&&(a!=A||b!=B)))continue;bool no=false;int ok=0;for(int r=0;r<10&&ok<3&&!no;r++){Vd x=pt(p,g),y=x;y[a]=rnd(g,p.lo[a],p.hi[a]);y[b]=inv(v.q,undo(v.op,phi(v.p,y[a]),comb(v.op,phi(v.p,x[a]),phi(v.q,x[b]))));if(!(y[b]>=p.lo[b]&&y[b]<=p.hi[b]))continue;double A=ask(p,x),B=ask(p,y);if(!isfinite(A+B))continue;ok++;no=!near_(A,B,fabs(A)+fabs(B));}if(no||ok<3)continue;
  holds=true;Piece q;q.n=p.n-1;double ua=phi(v.p,p.base[a]),w0=comb(v.op,ua,phi(v.q,p.lo[b])),w1=comb(v.op,ua,phi(v.q,p.hi[b]));vector<int> rest;for(int i=0;i<p.n;i++)if(i!=a&&i!=b)rest.push_back(i);q.lo={min(w0,w1)};q.hi={max(w0,w1)};q.base={comb(v.op,ua,phi(v.q,p.base[b]))};for(int i:rest){q.lo.push_back(p.lo[i]);q.hi.push_back(p.hi[i]);q.base.push_back(p.base[i]);}Fn f=p.f;Vd bs=p.base;Move mv=v;q.f=[f,bs,rest,mv,ua,a,b](const Vd&x){Vd z=bs;z[b]=inv(mv.q,undo(mv.op,ua,x[0]));for(size_t i=0;i<rest.size();i++)z[rest[i]]=x[i+1];return f(z);};Fn o;if(!solve(q,g,o))return false;out=[o,rest,mv,a,b](const Vd&x){Vd y{comb(mv.op,phi(mv.p,x[a]),phi(mv.q,x[b]))};for(int i:rest)y.push_back(x[i]);return o(y);};return true;}
 return false;}
bool apply(const Move&v,const Piece&p,mt19937_64&g,bool&holds,Fn&out,const vector<Vd>&cx,const Vd&cy){if(v.st.empty())return v.kind<3&&p.n>1?apply0(v,p,g,holds,out,-1,-1):(holds=false);holds=false;
 bool two=v.kind==2;for(auto&s:v.st)two|=s.ty==1&&s.rel;bool one=false;for(auto&s:v.st)one|=s.ty==1;if((two||v.kind<3)&&p.n<2)return false;
 for(int a=0;a<(one||two?p.n:1);a++)for(int b=0;b<(two?p.n:1);b++){if(two&&a==b)continue;Fn o;bool h=false,ok=false;auto S=v.st;Fn f=p.f;
  if(v.kind==3){if((int)cx.size()<M)return false;Vd y;bool fin=true;for(int i=0;i<M;i++){y.push_back(fw(S,cy[i],cx[i][a],cx[i][b]));fin&=isfinite(y.back());}if(!fin)continue;Piece q=p;vector<Vd> x=cx;ok=h=leaf(q,1000,g,o,x,y);}
  else{Piece q=p;q.f=[f,S,a,b](const Vd&x){return fw(S,f(x),x[a],x[b]);};ok=apply0(v,q,g,h,o,v.kind==2?a:-1,v.kind==2?b:-1);}
  if(h){holds=true;if(!ok)return false;out=[o,S,a,b](const Vd&x){return bw(S,o(x),x[a],x[b]);};return true;}}
 return false;}
int DEPTH=0;
bool solve(const Piece&p,mt19937_64&g,Fn&out){vector<Vd> cx;Vd cy;if(leaf(p,2000,g,out,cx,cy))return true;if(DEPTH<8)for(int m:*ORD){bool h=false;used[m]++;long before=MEAS;DEPTH++;bool ok=false;try{ok=apply(MV[m],p,g,h,out,cx,cy);}catch(Out&){DEPTH--;throw;}DEPTH--;if(h)held[m]++;else cost[m]+=MEAS-before;if(h)return ok;}
 if(leaf(p,LIM,g,out,cx,cy))return true;if(COLLECT)STUCK.push_back(p);return false;}
vector<Sim> L;
bool law(int i,const vector<int>&ord,long mcap,long lim,uint64_t seed,long&meas){const Sim&m=L[i];mt19937_64 g(seed*1000+i);Piece p;p.n=m.n;p.lo=m.lo;p.hi=m.hi;MEAS=0;MCAP=mcap;TRIES=0;LIM=lim;ORD=&ord;p.f=[&m](const Vd&x){if(++MEAS>MCAP)throw Out();return at(m.t,x);};for(int t=0;t<1000;t++){p.base=pt(p,g);double y=at(m.t,p.base);if(isfinite(y)&&y!=0)break;}Fn o;bool ok=false;try{ok=solve(p,g,o);}catch(Out&){ok=false;MEAS=MCAP;}meas=MEAS;if(!ok)return false;
 int good=0;for(int t=0;t<400&&good<100;t++){Vd x=pt(p,g);double y=at(m.t,x);if(!isfinite(y))continue;if(!(fabs(o(x)-y)<=1e-6*fabs(y)+1e-12))return false;good++;}return good==100;} // whole law checked on 100 fresh points the system never saw

int main(int ac,char**av){makeMoves();MV.push_back({3,0,0,0,0,"search",{}});const int NB=42,SEARCH=42,SEEDS=atoi(av[1]),NC=atoi(av[2]),GEN=3;const long TC=3000,LT=20000;{ifstream in("dev/sim.txt");Sim m;while(in>>m.nm>>m.n){m.lo.assign(m.n,0);m.hi=m.lo;for(int i=0;i<m.n;i++)in>>m.lo[i]>>m.hi[i];int k;in>>k;m.t.assign(k,0);for(int&x:m.t)in>>x;L.push_back(m);}}
 double h[S]={10,1,2,1,1, 1.5,2,.7,.7,.7,.5,.2,.2, 1.5,1.5,6,4};double z=0;for(double x:h)z+=x;Tab H(R,vector<double>(S));for(auto&q:H)for(int c=0;c<S;c++)q[c]=h[c]/z;for(int c=0;c<S;c++)H[0][c]=c<5?.2/z:h[c]/z;TT=&H;
 auto J=[&](int o,int p,int q){return MV[6+o*9+p*3+q];};Move t1=chain(Step{1,3,0,0},J(3,0,0)),t2=chain(Step{1,3,1,1},J(3,0,0));MV.push_back(t1);MV.push_back(t2);int n=MV.size();held.assign(n,0);used=cost=held;vector<int> o{5,0,n-2,n-1};printf("%s | %s\n",t1.nm.c_str(),t2.nm.c_str());
 for(long lt:{20000L,50000L,200000L,1000000L})for(const char*w:{"I.10.7","I.15.1","I.48.2","II.13.34","III.4.33"})for(int i=0;i<(int)L.size();i++)if(L[i].nm==w){held.assign(n,0);used=held;long q;bool ok=law(i,o,3000,lt,1,q);printf("limit %ld %s solved %d measurements %ld tries %ld held:",lt,w,ok,q,TRIES);for(int m:o)printf(" %g/%g",held[m],used[m]);puts("");}}
