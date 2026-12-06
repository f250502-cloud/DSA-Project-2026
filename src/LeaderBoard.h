#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "Flight.h"
#include "Registration.h"
#include "SpaceGraph.h"
using namespace std;
class LeaderBoard{
public:
 bool loadFlights(const string&file,Registration&r){ifstream in(file);if(!in)return false;string cs,type,air,org,dest,sector,runway;int pax,fuel,arr,pri;while(in>>cs>>type>>air>>org>>dest>>pax>>fuel>>sector>>runway>>arr>>pri){Flight*f=new Flight;f->callsign=cs;f->aircraftType=type;f->airline=air;f->origin=org;f->destination=dest;f->passengerCount=pax;f->fuelRemaining=fuel;f->currentSector=sector;f->assignedRunway=runway;f->arrivalTick=arr;f->priorityLevel=pri;if(!r.addFlight(f))delete f;}return true;}
 bool loadCrew(const string&file,Registration&r){ifstream in(file);if(!in)return false;Crew c;while(in>>c.employeeID>>c.name>>c.role>>c.assignedCallsign)r.addCrew(c);return true;}
 bool loadAirspace(const string&file,SpaceGraph&g){ifstream in(file);if(!in)return false;string a,b;int w;while(in>>a>>b>>w)g.addCorridor(a,b,w);return true;}
 bool loadScenario(const string&file){ifstream in(file);return (bool)in;}
 void saveResult(const string&name,const string&result,int cred,int ticks,int crashes,int hijacks,int breaches){ofstream out("data/leaderboard.txt",ios::app);out<<"#|"<<name<<'|'<<result<<'|'<<cred<<'|'<<ticks<<'|'<<crashes<<'|'<<hijacks<<'|'<<breaches<<"|2026-12-06\n";}
 void displayLeaderboard(){ifstream in("data/leaderboard.txt");string line;if(!in){cout<<"No leaderboard records yet.\n";return;}while(getline(in,line))cout<<line<<'\n';}
};
