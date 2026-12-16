#include <bits/stdc++.h>
using namespace std; const int M=192,D=128; // first D settings may be measured, the rest are hidden
struct E{int8_t op;int a,b,c;}; typedef array<float,M> Row;
int main(int ac,char**av){double sig=atof(av[1]);size_t CAP=atoi(av[2]);int REP=atoi(av[3]);ifstream in("dev/tasks.txt");string nm;int nv;const int NS=24;const char*AN[4]={"random","spread","disagree","oracle"};
 double tot[4][NS+1]={};int ne=0,inpool=0;vector<string> miss;
 while(in>>nm>>nv){vector<vector<double>> x(M,vector<double>(nv));Row T;for(int i=0;i<M;i++){for(auto&v:x[i])in>>v;double y;in>>y;T[i]=y;}ne++;
  vector<E> e;vector<Row> R;vector<vector<int>> lev(14);unordered_set<uint64_t> seen;
  auto hk=[&](const Row&r){uint64_t h=7;for(int i=0;i<M;i+=3){char b[24];double v=r[i];int ex;double m=frexp(v,&ex);long q=lround(m*20000);if(q==20000||q==-20000){q/=2;ex++;}h=(h^(uint64_t)(q*4099+ex))*1099511628211ull;h^=h>>31;}return h;};
  auto add=[&](int c,E q,const Row&r){if(e.size()>=CAP)return;for(float v:r)if(!isfinite(v)||fabs(v)>1e8)return;if(!seen.insert(hk(r)).second)return;lev[c].push_back(e.size());e.push_back(q);R.push_back(r);};
  for(int v=0;v<nv;v++){Row r;for(int i=0;i<M;i++)r[i]=x[i][v];add(1,{0,v,0,1},r);}for(double k:{1.,2.,3.,M_PI}){Row r;r.fill(k);add(1,{1,(int)k,0,1},r);}
  int done=0;for(int c=2;c<14&&e.size()<CAP;c++){for(int u=0;u<6;u++)for(int a:vector<int>(lev[c-1])){Row r=R[a];for(auto&v:r)v=u==0?sqrt(v):u==1?v*v:u==2?exp(v):u==3?sin(v):u==4?cos(v):-v;add(c,{(int8_t)(2+u),a,0,c},r);}
   for(int l=1;l<c-1;l++)for(int a:lev[l])for(int b:lev[c-1-l]){if(e.size()>=CAP)break;for(int o=0;o<4;o++){if(o<3&&o!=1&&a>b)continue;Row r;for(int i=0;i<M;i++){double p=R[a][i],q=R[b][i];r[i]=o==0?p+q:o==1?p-q:o==2?p*q:p/q;}add(c,{(int8_t)(8+o),a,b,c},r);}}if(e.size()<CAP)done=c;}
  double mu=0,sd=0;for(float v:T)mu+=v/M;for(float v:T)sd+=(v-mu)*(v-mu)/M;sd=sqrt(sd);int t=-1;for(size_t h=0;h<e.size()&&t<0;h++){bool ok=true;for(int i=0;i<M&&ok;i++)ok=fabs(R[h][i]-T[i])<=1e-3*(fabs(T[i])+1e-3*sd);if(ok)t=h;}
  if(t<0){miss.push_back(nm);continue;}inpool++;double s=sig*sd;size_t N=e.size();vector<double> pr(N);for(size_t h=0;h<N;h++)pr[h]=-2.3*e[h].c;
  vector<double> lo(nv,1e300),hi(nv,-1e300);for(auto&p:x)for(int v=0;v<nv;v++)lo[v]=min(lo[v],p[v]),hi[v]=max(hi[v],(double)p[v]);
  int at[4]={};for(int rep=0;rep<REP;rep++)for(int arm=0;arm<4;arm++){mt19937_64 g(rep*1000+ne);normal_distribution<double> z;vector<double> L=pr;vector<double> md(D,1e300);int nx=g()%D;
   for(int n=1;n<=NS;n++){double y=T[nx]+s*z(g);for(size_t h=0;h<N;h++){double d=(R[h][nx]-y)/s;L[h]-=.5*min(d*d,1e6);}
    for(int j=0;j<D;j++){double d=0;for(int v=0;v<nv;v++){double q=(x[j][v]-x[nx][v])/(hi[v]-lo[v]);d+=q*q;}md[j]=min(md[j],d);}
    size_t b=max_element(L.begin(),L.end())-L.begin();bool ok=b==(size_t)t;tot[arm][n]+=ok/(double)REP;if(n==8)at[arm]+=ok;
    if(arm==0)nx=g()%D;else if(arm==1)nx=max_element(md.begin(),md.end())-md.begin();else{vector<pair<double,int>> q;for(size_t h=0;h<N;h++)if(L[h]>L[b]-12)q.push_back({L[h],(int)h});if(q.size()>300){partial_sort(q.begin(),q.begin()+300,q.end(),greater<>());q.resize(300);}double bv=-1;int bj=g()%D;if(q.size()>1||arm==3)for(int j=0;j<D;j++){double W=0,A=0,B=0;for(auto&p:q){double w=exp(p.first-L[b]),f=(double)R[p.second][j];if(arm==3){double d=min(fabs(f-T[j])/s,10.);A+=w*d*d;}else{f=min(max(f,-1e6),1e6);W+=w;A+=w*f;B+=w*f*f;}}double v=arm==3?A:B/W-A*A/W/W;if(v>bv+1e-15){bv=v;bj=j;}}if(bv<=0)bj=g()%D;nx=bj;}
   }}
  printf("%-10s vars %d pool %zu complete to size %d truth size %d | solved at 8: random %d spread %d disagree %d oracle %d of %d\n",nm.c_str(),nv,N,done,e[t].c,at[0],at[1],at[2],at[3],REP);fflush(stdout);}
 printf("equations %d, law is in the pool for %d, noise %.2f of the spread\n",ne,inpool,sig);printf("%% solved after n measurements\n   n");for(auto a:AN)printf(" %9s",a);puts("");for(int n:{1,2,3,4,6,8,12,16,24}){printf("%4d",n);for(int a=0;a<4;a++)printf(" %9.1f",100*tot[a][n]/inpool);puts("");}printf("not in pool:");for(auto&m:miss)printf(" %s",m.c_str());puts("");}
