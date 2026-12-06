#pragma once
#include <iostream>
#include <string>
using namespace std;
class SpaceGraph {
    struct Edge{int to,w;Edge*next;};string names[30];int matrix[30][30]{};Edge*adj[30]{};int n=0;
public:
    ~SpaceGraph(){for(int i=0;i<n;i++)while(adj[i]){Edge*p=adj[i];adj[i]=p->next;delete p;}}
    int addSector(const string&s){for(int i=0;i<n;i++)if(names[i]==s)return i;if(n==30)return -1;names[n]=s;return n++;}
    int indexOf(const string&s)const{for(int i=0;i<n;i++)if(names[i]==s)return i;return -1;}
    string sectorName(int i)const{return i>=0&&i<n?names[i]:"";}
    void addCorridor(const string&a,const string&b,int w){int x=addSector(a),y=addSector(b);if(x<0||y<0||w<=0)return;matrix[x][y]=matrix[y][x]=w;bool found=false;for(Edge*p=adj[x];p;p=p->next)if(p->to==y){p->w=w;found=true;}if(!found)adj[x]=new Edge{y,w,adj[x]};found=false;for(Edge*p=adj[y];p;p=p->next)if(p->to==x){p->w=w;found=true;}if(!found)adj[y]=new Edge{x,w,adj[y]};}
    int getWeight(const string&a,const string&b)const{int x=indexOf(a),y=indexOf(b);return x<0||y<0?0:matrix[x][y];}int getSectorCount()const{return n;}int weight(int a,int b)const{return matrix[a][b];}Edge*neighbors(int i)const{return i>=0&&i<n?adj[i]:nullptr;}
    void displayAdjacencyList()const{for(int i=0;i<n;i++){cout<<names[i]<<": ";for(Edge*p=adj[i];p;p=p->next)cout<<names[p->to]<<'('<<p->w<<") ";cout<<'\n';}}
    void displayAdjacencyMatrix()const{cout<<"     ";for(int i=0;i<n;i++)cout<<i<<' ';cout<<'\n';for(int i=0;i<n;i++){cout<<i<<" | ";for(int j=0;j<n;j++)cout<<matrix[i][j]<<' ';cout<<'\n';}}
};
