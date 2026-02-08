#ifndef EVENT_H
#define EVENT_H

enum class EventType { ARRIVAL, CPU_COMPLETE, IO_COMPLETE, QUANTUM_EXPIRED };

struct Event {
    int time;
    EventType type;
    int processID;

   
    bool operator>(const Event& other) const {
        return time > other.time;
    }
};

#endif