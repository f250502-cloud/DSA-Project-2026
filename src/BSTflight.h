#pragma once
#include <iostream>
#include <string>
#include "Flight.h"
using namespace std;
class BSTflight {
    struct Node{Flight* f;Node*l,*r;Node(Flight*x):f(x),l(nullptr),r(nullptr){}}; Node*root=nullptr;
    Node* add(Node*n,Flight*f){if(!n)return new Node(f);if(f->callsign<n->f->callsign)n->l=add(n->l,f);else if(f->callsign>n->f->callsign)n->r=add(n->r,f);return n;}
    Flight* get(Node*n,const string&k)const{if(!n)return nullptr;if(k==n->f->callsign)return n->f;return get(k<n->f->callsign?n->l:n->r,k);}
    int h(Node*n)const{return n?1+max(h(n->l),h(n->r)):0;}
    void walk(Node*n)const{if(n){walk(n->l);cout<<n->f->callsign<<' ';walk(n->r);}}
    void clear(Node*n){if(n){clear(n->l);clear(n->r);delete n;}}
public:~BSTflight(){destroyTree();}void insert(Flight*f){if(f)root=add(root,f);}Flight*search(const string&k)const{return get(root,k);}int height()const{return h(root);}void inorderTraversal()const{walk(root);cout<<'\n';}void destroyTree(){clear(root);root=nullptr;}
};
