#pragma once
#include <iostream>
#include "SpaceGraph.h"
using namespace std;
class RadarMST{
 const SpaceGraph&g;int a[30],b[30],w[900],used=0,total=0;
 int root(int x,int*p){while(p[x]!=x){p[x]=p[p[x]];x=p[x];}return x;}
public:RadarMST(const SpaceGraph&graph):g(graph){}
 void computeMST(){used=total=0;int n=g.getSectorCount(),p[30];for(int i=0;i<n;i++)p[i]=i;int x[900],y[900],z[900],m=0;for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(g.weight(i,j)){x[m]=i;y[m]=j;z[m++]=g.weight(i,j);}for(int i=0;i<m;i++)for(int j=i+1;j<m;j++)if(z[j]<z[i]){int t=z[i];z[i]=z[j];z[j]=t;t=x[i];x[i]=x[j];x[j]=t;t=y[i];y[i]=y[j];y[j]=t;}for(int i=0;i<m&&used<n-1;i++){int u=root(x[i],p),v=root(y[i],p);if(u!=v){p[u]=v;a[used]=x[i];b[used]=y[i];w[used++]=z[i];total+=z[i];}}}
 void displayMST()const{if(!used){cout<<"Run computeMST first.\n";return;}for(int i=0;i<used;i++)cout<<g.sectorName(a[i])<<" -- "<<g.sectorName(b[i])<<" : "<<w[i]<<'\n';cout<<"Total cost: "<<total<<'\n';}
 bool verifyConnectivity()const{return used==g.getSectorCount()-1;}
};
