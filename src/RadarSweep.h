#pragma once
#include <iostream>
#include "SpaceGraph.h"
using namespace std;
class RadarSweep {
    const SpaceGraph&g;
public:RadarSweep(const SpaceGraph&graph):g(graph){}
    int bfsFrom(const string&s)const{int start=g.indexOf(s),n=g.getSectorCount();if(start<0)return 0;bool seen[30]{};int q[30],front=0,rear=0,count=0,levelEnd=1;q[rear++]=start;seen[start]=true;while(front<rear){int v=q[front++];cout<<g.sectorName(v)<<' ';count++;for(int j=0;j<n;j++)if(g.weight(v,j)&&!seen[j]){seen[j]=true;q[rear++]=j;}if(front==levelEnd){cout<<" | ";levelEnd=rear;}}cout<<'\n';return count;}
    void dfsFrom(const string&s)const{int start=g.indexOf(s),n=g.getSectorCount();if(start<0)return;bool seen[30]{};int st[30],top=0;st[top++]=start;while(top){int v=st[--top];if(seen[v])continue;seen[v]=true;cout<<g.sectorName(v)<<' ';for(int j=n-1;j>=0;j--)if(g.weight(v,j)&&!seen[j])st[top++]=j;}cout<<'\n';}
    bool isReachable(const string&a,const string&b)const{int x=g.indexOf(a),y=g.indexOf(b);if(x<0||y<0)return false;bool seen[30]{};int q[30],f=0,r=0;q[r++]=x;seen[x]=true;while(f<r){int v=q[f++];if(v==y)return true;for(int j=0;j<g.getSectorCount();j++)if(g.weight(v,j)&&!seen[j])seen[j]=true,q[r++]=j;}return false;}
    bool searchMissingFlight(const string&s)const{return isReachable("Control Tower",s);}
};
