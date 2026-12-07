#pragma once
#include <iostream>
#include "Flight.h"

using namespace std;

struct QueueNode {
    Flight* flight;
    QueueNode* next;
};

class EmergencyLanding {
private:
    QueueNode* front = nullptr;
    QueueNode* rear = nullptr;
    Flight** heap;
    int heapSize = 0;
    int heapCapacity = 20;

    bool higher(Flight* a, Flight* b) {
        return a->priorityLevel != b->priorityLevel
                   ? a->priorityLevel < b->priorityLevel
                   : a->arrivalTick < b->arrivalTick;
    }

    void swapAt(int a, int b) {
        Flight* t = heap[a];
        heap[a] = heap[b];
        heap[b] = t;
    }

    void up(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (!higher(heap[i], heap[p])) {
                break;
            }
            swapAt(i, p);
            i = p;
        }
    }

    void down(int i) {
        while (true) {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int b = i;

            if (l < heapSize && higher(heap[l], heap[b])) {
                b = l;
            }
            if (r < heapSize && higher(heap[r], heap[b])) {
                b = r;
            }
            if (b == i) {
                break;
            }

            swapAt(i, b);
            i = b;
        }
    }

    void grow() {
        int cap = heapCapacity * 2;
        Flight** a = new Flight*[cap];
        for (int i = 0; i < heapSize; i++) {
            a[i] = heap[i];
        }
        delete[] heap;
        heap = a;
        heapCapacity = cap;
    }

    void print(Flight* f) {
        cout << f->callsign << " | priority " << f->priorityLevel
             << " | arrival " << f->arrivalTick << " | " << f->currentSector << '\n';
    }

public:
    EmergencyLanding() {
        heap = new Flight*[heapCapacity];
    }

    ~EmergencyLanding() {
        while (front) {
            QueueNode* t = front;
            front = front->next;
            delete t;
        }
        delete[] heap;
    }

    void enqueueNormal(Flight* f) {
        if (!f) {
            return;
        }
        auto* n = new QueueNode{f, nullptr};
        if (rear) {
            rear->next = n;
        } else {
            front = n;
        }
        rear = n;
    }

    Flight* dequeueNormal() {
        if (!front) {
            return nullptr;
        }
        auto* t = front;
        Flight* f = t->flight;
        front = front->next;
        if (!front) {
            rear = nullptr;
        }
        delete t;
        return f;
    }

    Flight* frontNormal() {
        return front ? front->flight : nullptr;
    }

    bool isEmptyNormal() {
        return !front;
    }

    void displayNormalQueue() {
        cout << "--- Normal Queue ---\n";
        for (auto* p = front; p; p = p->next) {
            print(p->flight);
        }
    }

    void insertEmergency(Flight* f) {
        if (!f) {
            return;
        }
        if (heapSize == heapCapacity) {
            grow();
        }
        heap[heapSize] = f;
        up(heapSize++);
    }

    Flight* extractMin() {
        if (!heapSize) {
            return nullptr;
        }
        Flight* f = heap[0];
        heap[0] = heap[--heapSize];
        if (heapSize) {
            down(0);
        }
        return f;
    }

    Flight* peekMin() {
        return heapSize ? heap[0] : nullptr;
    }

    bool isEmptyHeap() {
        return heapSize == 0;
    }

    void displayHeap() {
        cout << "--- Emergency Heap ---\n";
        for (int i = 0; i < heapSize; i++) {
            print(heap[i]);
        }
    }

    Flight* processNextLanding() {
        if (!isEmptyNormal()) {
            return dequeueNormal();
        }
        if (!isEmptyHeap()) {
            return extractMin();
        }
        cout << "No flights waiting.\n";
        return nullptr;
    }
};