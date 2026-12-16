// Screen 5: controlled experiments. Change one or two inputs at a time, test whether the law splits into a product or a sum, then solve the pieces.
// Splitting by separability is a known method (AI Feynman, Udrescu and Tegmark). It is not new, and Claude wrote it.
// Can the learner teach itself? Practice laws give measurements only, never formulas. Test laws come from other volumes.
// Is the law reached within W tries? Tries = complete candidate laws evaluated. No noise (headroom only).
#include <bits/stdc++.h>
using namespace std; const int M=192,K=6,S=17; // 0 var,1..4 constants,5..12 one input,13..16 two inputs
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

typedef vector<double> Vd;struct Sim{string nm;int n;Vd lo,hi;vector<int> t;};
long MEAS;double ask(const Sim&m,const Vd&x){MEAS++;return at(m.t,x);}
// one piece of the law: a function of the inputs in S, the others held at base; value = sum over signed products is avoided by asking the simulator directly
struct Piece{const Sim*m;vector<int> S;Vd base;};
double rnd(mt19937_64&g,double a,double b){return a+(b-a)*((g()>>11)*0x1p-53);}
long TRIES,LIM;const Tab*TT;
bool leaf(const Piece&p,bool affine,mt19937_64&g){nv=p.S.size();X.clear();Y.clear();YS=0;for(int t=0;t<20000&&(int)X.size()<M;t++){Vd q=p.base,x;for(int i:p.S){q[i]=rnd(g,p.m->lo[i],p.m->hi[i]);x.push_back(q[i]);}double y=ask(*p.m,q);if(isfinite(y)){X.push_back(x);Y.push_back(y);YS=max(YS,fabs(y));}}if((int)X.size()<M||TRIES>=LIM)return false;
 AFF=affine;vector<int> w;long r=ordered(*TT,!affine,LIM-TRIES,w);AFF=false;if(!r){TRIES=LIM;return false;}TRIES+=r;return true;}
// groups of inputs that do not interact: additively (mul=false) or multiplicatively
vector<vector<int>> split(const Piece&p,bool mul,mt19937_64&g){int n=p.S.size();vector<int> c(n);iota(c.begin(),c.end(),0);for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){if(c[i]==c[j])continue;bool inter=false;int good=0;for(int t=0;t<40&&good<3&&!inter;t++){Vd a=p.base;for(int k:p.S)a[k]=rnd(g,p.m->lo[k],p.m->hi[k]);Vd b=a,d=a,e=a;int u=p.S[i],v=p.S[j];b[u]=rnd(g,p.m->lo[u],p.m->hi[u]);d[v]=rnd(g,p.m->lo[v],p.m->hi[v]);e[u]=b[u];e[v]=d[v];double A=ask(*p.m,a),B=ask(*p.m,b),D=ask(*p.m,d),Z=ask(*p.m,e);if(!isfinite(A+B+D+Z))continue;good++;double q=mul?A*Z-B*D:A+Z-B-D,s=mul?fabs(A*Z)+fabs(B*D):fabs(A)+fabs(B)+fabs(D)+fabs(Z);if(fabs(q)>1e-9*s)inter=true;}
  if(inter||good<3){int x=c[i],y=c[j];for(int&k:c)if(k==y)k=x;}}map<int,vector<int>> G;for(int i=0;i<n;i++)G[c[i]].push_back(p.S[i]);vector<vector<int>> o;for(auto&z:G)o.push_back(z.second);return o;}
bool solve(const Piece&p,bool affine,mt19937_64&g){if(p.S.size()>1)for(int mul=1;mul>=0;mul--){if(mul&&affine)continue;auto G=split(p,mul,g);if(G.size()>1){for(auto&s:G){Piece q=p;q.S=s;if(!solve(q,affine||!mul,g))return false;}return true;}}return leaf(p,affine,g);}
int main(int ac,char**av){const int RD=8;long b=atol(av[1]),TB=atol(av[2]);vector<Sim> L;{ifstream in("dev/sim.txt");Sim m;while(in>>m.nm>>m.n){m.lo.assign(m.n,0);m.hi=m.lo;for(int i=0;i<m.n;i++)in>>m.lo[i]>>m.hi[i];int k;in>>k;m.t.assign(k,0);for(int&x:m.t)in>>x;L.push_back(m);}}
 auto whole=[&](const Sim&m,mt19937_64&g){Piece p;p.m=&m;p.S.resize(m.n);iota(p.S.begin(),p.S.end(),0);for(int t=0;t<1000;t++){p.base.clear();for(int i=0;i<m.n;i++)p.base.push_back(rnd(g,m.lo[i],m.hi[i]));double y=at(m.t,p.base);if(isfinite(y)&&y!=0)break;}return p;};
 const int A=6;const char*AN[A]={"hand, no splitting","hand, no splitting, offset fit","hand, splitting","self-taught, no splitting","self-taught, splitting","plain grammar, splitting"};
 double h[S]={10,1,2,1,1, 1.5,2,.7,.7,.7,.5,.2,.2, 1.5,1.5,6,4};double z=0;for(double x:h)z+=x;Tab U(R,vector<double>(S,1.0/S)),H=U,Z0(R,vector<double>(S,0));for(auto&q:H)for(int c=0;c<S;c++)q[c]=h[c]/z;for(int c=0;c<S;c++)H[0][c]=c<5?.2/z:h[c]/z;
 int tot[A][3]={};int n=0;double mm[A]={};for(int dir=0;dir<2;dir++){map<int,vector<int>> F;Tab t=U;vector<int> P,Q;for(int i=0;i<(int)L.size();i++)((L[i].nm.rfind("I.",0)==0)==(dir==0)?P:Q).push_back(i);
  for(int k=0;k<RD;k++){for(int i:P)if(!F.count(i)){mt19937_64 g(i+1);Piece p=whole(L[i],g);TRIES=0;LIM=0;leaf(p,false,g);vector<int> w;if(ordered(t,1,b,w))F[i]=w;}Tab C=Z0;for(auto&f:F)count(f.second,C);t=norm(C);}
  for(int i:Q){n++;printf("R\t%s",L[i].nm.c_str());for(int a=0;a<A;a++){mt19937_64 g(1000+i);Piece p=whole(L[i],g);TT=a<3?&H:a<5?&t:&U;TRIES=0;LIM=TB;MEAS=0;bool ok=a==0||a==3?leaf(p,false,g):a==1?leaf(p,true,g):solve(p,false,g);mm[a]+=MEAS;printf("\t%ld",ok?TRIES:0);if(ok){tot[a][0]+=TRIES<=TB/100;tot[a][1]+=TRIES<=TB/10;tot[a][2]++;}}puts("");fflush(stdout);}}
 printf("solved of %d within tries: %ld %ld %ld | measurements used\n",n,TB/100,TB/10,TB);for(int a=0;a<A;a++)printf("  %-32s %4d %4d %4d | %.0f\n",AN[a],tot[a][0],tot[a][1],tot[a][2],mm[a]/n);puts("END");}
