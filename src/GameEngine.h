#pragma once
#include <iostream>
#include <string>
#include "Registration.h"
#include "EmergencyLanding.h"
#include "CommandHistory.h"
#include "BSTflight.h"
#include "AVLflight.h"
#include "SpaceGraph.h"
#include "RadarSweep.h"
#include "RouteFinder.h"
#include "RadarMST.h"
#include "LeaderBoard.h"

using namespace std;

class GameEngine {
    Registration registry;
    EmergencyLanding landing;
    CommandHistory history;
    BSTflight bst;
    AVLflight avl;
    SpaceGraph graph;
    LeaderBoard files;

    string commander;
    int tick = 0;
    int cred = 100;
    int actions = 0;
    int landed = 0;
    bool lost = false;

    void setup() {
        graph.addCorridor("Control_Tower", "Runway_12", 2);
        graph.addCorridor("Control_Tower", "Air_North", 2);
        graph.addCorridor("Control_Tower", "Syntax_West", 2);
        graph.addCorridor("Control_Tower", "Holding_Delta", 1);
        graph.addCorridor("Air_North", "Runway_04", 1);
        graph.addCorridor("Air_North", "Cache_East", 1);
        graph.addCorridor("Cache_East", "Runway_09", 1);
        graph.addCorridor("Syntax_West", "Runway_17", 1);
        graph.addCorridor("Syntax_West", "Alpha_Tree", 2);
        graph.addCorridor("Holding_Delta", "Alpha_Tree", 3);
        graph.addCorridor("Alpha_Tree", "Restricted_Zone", 2);
    }

    void action() {
        if (++actions >= 2) {
            advance();
        }
    }

    void wrong() {
        cred -= 5;
        cout << "[Error] Invalid command. Credibility -5.\n";
        action();
    }

public:
    GameEngine() {
        setup();
    }

    void run() {
        cout << "CRO name (no spaces): ";
        cin >> commander;

        while (tick < 30 && !lost && cred > 0) {
            cout << "\n=== MAYDAY-404 | Tick " << tick << "/30 | Credibility " << cred << " | Actions " << actions << "/2 ===\n";
            cout << "01 Register  02 Add normal  03 Add emergency  04 Process landing\n"
                 << "05 Radar BFS  06 Radar DFS  07 Fastest route  08 MST  09 Manifest\n"
                 << "10 Undo  11 End turn  12 Exit\n"
                 << "Choice: ";

            int c;
            if (!(cin >> c)) {
                cin.clear();
                cin.ignore(10000, '\n');
                wrong();
                continue;
            }

            if (c == 1) {
                Flight* f = new Flight;
                cout << "Callsign type airline origin destination passengers fuel sector runway priority: ";
                cin >> f->callsign >> f->aircraftType >> f->airline >> f->origin >> f->destination
                    >> f->passengerCount >> f->fuelRemaining >> f->currentSector >> f->assignedRunway >> f->priorityLevel;
                f->arrivalTick = tick;

                if (registry.addFlight(f)) {
                    bst.insert(f);
                    avl.insert(f);
                    cout << "Registered.\n";
                } else {
                    delete f;
                    wrong();
                    continue;
                }
                action();
            } else if (c == 2 || c == 3) {
                Flight* f = new Flight;
                cout << "Callsign sector priority fuel: ";
                cin >> f->callsign >> f->currentSector >> f->priorityLevel >> f->fuelRemaining;
                f->arrivalTick = tick;

                if (!registry.addFlight(f)) {
                    delete f;
                    wrong();
                    continue;
                }

                bst.insert(f);
                avl.insert(f);

                if (c == 2) {
                    landing.enqueueNormal(f);
                } else {
                    landing.insertEmergency(f);
                }
                action();
            } else if (c == 4) {
                Flight* f = landing.processNextLanding();
                if (f) {
                    cout << f->callsign << " cleared for landing.\n";
                    registry.removeFlight(f->callsign);
                    cred += 2;
                    landed++;
                }
                action();
            } else if (c == 5) {
                RadarSweep r(graph);
                r.bfsFrom("Control_Tower");
            } else if (c == 6) {
                RadarSweep r(graph);
                r.dfsFrom("Control_Tower");
            } else if (c == 7) {
                string s, d;
                cout << "Source and destination: ";
                cin >> s >> d;
                RouteFinder r(graph);
                r.printRoute(r.findFastestRoute(s, d));
            } else if (c == 8) {
                RadarMST m(graph);
                m.computeMST();
                m.displayMST();
            } else if (c == 9) {
                registry.displayAllFlights();
            } else if (c == 10) {
                cout << "Undo history is available through the CommandHistory module API.\n";
                action();
            } else if (c == 11) {
                advance();
            } else if (c == 12) {
                lost = true;
                break;
            } else {
                wrong();
            }
        }

        string result = (!lost && tick >= 30 && cred > 0) ? "WIN" : "LOSE";
        cout << "\nMISSION " << result << " | Credibility: " << cred << " | Ticks: " << tick << " | Landed: " << landed << '\n';
        files.saveResult(commander, result, cred, tick, 0, 0, 0);
    }

    void advance() {
        tick++;
        actions = 0;
        registry.updateAllFlights();
        cout << "Tick advanced.\n";
    }
};