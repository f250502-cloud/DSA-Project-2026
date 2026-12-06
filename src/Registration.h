#pragma once
#include <iostream>
#include <string>
#include "Flight.h"
using namespace std;

class Registration {
    struct FlightNode { Flight* data; FlightNode* next; };
    struct CrewNode { Crew data; CrewNode* next; };
    struct HashEntry { string key; Flight* value; int state; };
    FlightNode* head = nullptr; FlightNode* tail = nullptr;
    CrewNode* crewHead = nullptr; CrewNode* crewTail = nullptr;
    HashEntry table[101]{};
    int hashKey(const string& s) const { unsigned long h=0; for(char c:s) h=(h*31+(unsigned char)c)%101; return (int)h; }
public:
    ~Registration(){ while(head){auto*p=head;head=head->next;delete p->data;delete p;} while(crewHead){auto*p=crewHead;crewHead=crewHead->next;delete p;} }
    bool addFlight(Flight* f){ if(!f||find(f->callsign)) return false; auto*n=new FlightNode{f,nullptr}; if(tail)tail->next=n;else head=n;tail=n; int i=hashKey(f->callsign); for(int k=0;k<101;k++,i=(i+1)%101) if(table[i].state!=1){table[i]={f->callsign,f,1};return true;} return false; }
    Flight* find(const string& key) const {int i=hashKey(key);for(int k=0;k<101;k++,i=(i+1)%101){if(table[i].state==0)return nullptr;if(table[i].state==1&&table[i].key==key)return table[i].value;}return nullptr;}
    bool removeFlight(const string& key){FlightNode*p=head,*prev=nullptr;while(p&&p->data->callsign!=key){prev=p;p=p->next;}if(!p)return false;if(prev)prev->next=p->next;else head=p->next;if(tail==p)tail=prev;int i=hashKey(key);for(int k=0;k<101;k++,i=(i+1)%101){if(table[i].state==0)break;if(table[i].state==1&&table[i].key==key){table[i].state=2;table[i].value=nullptr;break;}}delete p->data;delete p;return true;}
    void addCrew(const Crew& c){auto*n=new CrewNode{c,nullptr};if(crewTail)crewTail->next=n;else crewHead=n;crewTail=n;}
    void updateAllFlights(){for(auto*p=head;p;p=p->next)if(p->data->fuelRemaining>0)--p->data->fuelRemaining;}
    void displayAllFlights()const{for(auto*p=head;p;p=p->next){auto*f=p->data;cout<<f->callsign<<" | "<<f->aircraftType<<" | fuel "<<f->fuelRemaining<<" | "<<f->currentSector<<" | P"<<f->priorityLevel<<'\n';}}
    void displayAllCrew()const{for(auto*p=crewHead;p;p=p->next)cout<<p->data.employeeID<<" | "<<p->data.name<<" | "<<p->data.role<<" | "<<p->data.assignedCallsign<<'\n';}
    int flightCount()const{int n=0;for(auto*p=head;p;p=p->next)++n;return n;}
    Flight* at(int index)const{auto*p=head;while(p&&index--)p=p->next;return p?p->data:nullptr;}
    void displayStats()const{int used=0,collisions=0;for(int i=0;i<101;i++)if(table[i].state==1)++used;cout<<"Hash load factor: "<<(used/101.0)<<" ("<<used<<"/101)\n";}
};
