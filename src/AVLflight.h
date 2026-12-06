#pragma once
#include <iostream>
#include <string>
#include "Flight.h"
using namespace std;
class AVLflight {
    struct Node{Flight*f;Node*l,*r;int ht;Node(Flight*x):f(x),l(nullptr),r(nullptr),ht(1){}};Node*root=nullptr;
    int h(Node*n)const{return n?n->ht:0;}int bal(Node*n){return n?h(n->l)-h(n->r):0;}void fix(Node*n){n->ht=1+max(h(n->l),h(n->r));}
    Node*rr(Node*y){Node*x=y->l,*t=x->r;x->r=y;y->l=t;fix(y);fix(x);return x;}Node*rl(Node*x){Node*y=x->r,*t=y->l;y->l=x;x->r=t;fix(x);fix(y);return y;}
    Node*put(Node*n,Flight*f){if(!n)return new Node(f);if(f->callsign<n->f->callsign)n->l=put(n->l,f);else if(f->callsign>n->f->callsign)n->r=put(n->r,f);else return n;fix(n);int b=bal(n);if(b>1&&f->callsign<n->l->f->callsign)return rr(n);if(b< -1&&f->callsign>n->r->f->callsign)return rl(n);if(b>1){n->l=rl(n->l);return rr(n);}if(b< -1){n->r=rr(n->r);return rl(n);}return n;}
    Flight*get(Node*n,const string&k)const{if(!n)return nullptr;if(k==n->f->callsign)return n->f;return get(k<n->f->callsign?n->l:n->r,k);}void walk(Node*n)const{if(n){walk(n->l);cout<<n->f->callsign<<' ';walk(n->r);}}void clear(Node*n){if(n){clear(n->l);clear(n->r);delete n;}}
public:~AVLflight(){destroyTree();}void insert(Flight*f){if(f)root=put(root,f);}Flight*search(const string&k)const{return get(root,k);}int height()const{return h(root);}void inorderTraversal()const{walk(root);cout<<'\n';}void destroyTree(){clear(root);root=nullptr;}
};
