#pragma once
#include <iostream>
#include "SpaceGraph.h"
using namespace std;
struct Route{string sectors[30];int count=0,totalCost=-1;};
class RouteFinder{
 const SpaceGraph&g;
public:RouteFinder(const SpaceGraph&graph):g(graph){}
 Route findFastestRoute(const string&src,const string&dst)const{Route out;int s=g.indexOf(src),d=g.indexOf(dst),n=g.getSectorCount();if(s<0||d<0)return out;int dist[30],parent[30];bool done[30]{};for(int i=0;i<n;i++)dist[i]=1000000,parent[i]=-1;dist[s]=0;for(int z=0;z<n;z++){int u=-1;for(int i=0;i<n;i++)if(!done[i]&&(u<0||dist[i]<dist[u]))u=i;if(u<0||dist[u]==1000000)break;done[u]=true;for(int v=0;v<n;v++)if(g.weight(u,v)&&dist[u]+g.weight(u,v)<dist[v])dist[v]=dist[u]+g.weight(u,v),parent[v]=u;}if(dist[d]==1000000)return out;int rev[30],k=0;for(int v=d;v!=-1;v=parent[v])rev[k++]=v;for(int i=k-1;i>=0;i--)out.sectors[out.count++]=g.sectorName(rev[i]);out.totalCost=dist[d];return out;}
 void printRoute(const Route&r)const{if(r.totalCost<0){cout<<"No route found.\n";return;}for(int i=0;i<r.count;i++)cout<<r.sectors[i]<<(i+1<r.count?" -> ":"");cout<<" | Total: "<<r.totalCost<<" seconds\n";}
};
