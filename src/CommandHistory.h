#pragma once
#include <iostream>
#include <string>
#include "Flight.h"
using namespace std;

// Module 3: CommandHistory
// - Every command is logged in a doubly linked list.
// - Before a command changes a flight, its old state is pushed on the undo stack.
// - undo() restores the old state, redo() brings the change back.

struct CommandNode {
    string action;
    string callsign;
    CommandNode* prev;
    CommandNode* next;
};

// One saved flight state 
struct Snapshot {
    string callsign;
    string runway;
    int priority;
    string sector;
    string status;
    Snapshot* below;    
};

class CommandHistory {
private:
    CommandNode* head;      // oldest command
    CommandNode* tail;      // newest command
    Snapshot* undoTop;      // top of the undo stack
    Snapshot* redoTop;      // top of the redo stack

    // Copy the current state of a flight into a new node
    Snapshot* makeSnapshot(Flight* f) {
        Snapshot* s = new Snapshot;
        s->callsign = f->callsign;
        s->runway = f->assignedRunway;
        s->priority = f->priorityLevel;
        s->sector = f->currentSector;
        s->status = f->status;
        s->below = nullptr;
        return s;
    }

    // Copy the values back into a flight
    void restoreFlight(Flight* f, Snapshot* s) {
        f->assignedRunway = s->runway;
        f->priorityLevel = s->priority;
        f->currentSector = s->sector;
        f->status = s->status;
    }

    void push(Snapshot*& top, Snapshot* s) {
        s->below = top;
        top = s;
    }

    Snapshot* pop(Snapshot*& top) {
        if (top == nullptr) {
            return nullptr;
        }
        Snapshot* s = top;
        top = top->below;
        s->below = nullptr;
        return s;
    }

    // Delete 
    void clearStack(Snapshot*& top) {
        while (top != nullptr) {
            Snapshot* temp = top;
            top = top->below;
            delete temp;
        }
    }

public:
    CommandHistory() {
        head = nullptr;
        tail = nullptr;
        undoTop = nullptr;
        redoTop = nullptr;
    }

    ~CommandHistory() {
        while (head != nullptr) {
            CommandNode* temp = head;
            head = head->next;
            delete temp;
        }
        clearStack(undoTop);
        clearStack(redoTop);
    }

    // Add a command at the end of the list
    void logCommand(string action, string callsign) {
        CommandNode* node = new CommandNode;
        node->action = action;
        node->callsign = callsign;
        node->next = nullptr;
        node->prev = tail;

        if (tail == nullptr) {      
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
    }

    // saves the flight's current (old) state for undo.
    void pushSnapshot(Flight* f) {
        if (f == nullptr) {
            cout << "[ATC Error] Cannot save state of a null flight." << endl;
            return;
        }
        push(undoTop, makeSnapshot(f));
        clearStack(redoTop);       
    }

    string peekUndoCallsign() {
        if (undoTop == nullptr) {
            return "";
        }
        return undoTop->callsign;
    }

    string peekRedoCallsign() {
        if (redoTop == nullptr) {
            return "";
        }
        return redoTop->callsign;
    }

    // Undo the last change. Returns false if there is nothing to undo.
    bool undo(Flight* f) {
        if (undoTop == nullptr) {
            cout << "[ATC Error] Nothing to undo." << endl;
            return false;
        }
        if (f == nullptr || f->callsign != undoTop->callsign) {
            cout << "[ATC Error] Wrong flight given for undo." << endl;
            return false;
        }
        push(redoTop, makeSnapshot(f));     // remember the current state for redo
        Snapshot* old = pop(undoTop);
        restoreFlight(f, old);
        delete old;
        logCommand("UNDO", f->callsign);
        return true;
    }

    // Redo the change that was undone. 
    bool redo(Flight* f) {
        if (redoTop == nullptr) {
            cout << "[ATC Error] Nothing to redo." << endl;
            return false;
        }
        if (f == nullptr || f->callsign != redoTop->callsign) {
            cout << "[ATC Error] Wrong flight given for redo." << endl;
            return false;
        }
        push(undoTop, makeSnapshot(f));     // remember the current state for undo
        Snapshot* next = pop(redoTop);
        restoreFlight(f, next);
        delete next;
        logCommand("REDO", f->callsign);
        return true;
    }

    void displayHistory(int count) {
        cout << "--- Last " << count << " Commands (newest first) ---" << endl;
        if (tail == nullptr) {
            cout << "(no commands yet)" << endl;
            return;
        }
        CommandNode* current = tail;
        int printed = 0;
        while (current != nullptr && printed < count) {
            cout << current->action << " -> " << current->callsign << endl;
            current = current->prev;    // go beackwards
            printed++;
        }
    }

    // Print only the newest command
    void displayLastCommand() {
        if (tail == nullptr) {
            cout << "(no commands yet)" << endl;
            return;
        }
        cout << "Last command: " << tail->action << " -> " << tail->callsign << endl;
    }
};