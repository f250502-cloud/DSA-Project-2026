#pragma once
#include <string>
using namespace std;

struct Flight {
    string callsign, aircraftType, airline, origin, destination;
    int passengerCount = 0, fuelRemaining = 0;
    string currentSector, assignedRunway, status = "Waiting";
    int arrivalTick = 0, priorityLevel = 9;
};

struct Crew {
    string employeeID, name, role, assignedCallsign;
};
