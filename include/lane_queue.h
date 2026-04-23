#pragma once
#include "vehicle.h"
#include <queue>
#include <vector>

// FIFO queue for vehicles in one lane
class LaneQueue {
public:
    explicit LaneQueue(Direction dir);

    void        enqueue(const Vehicle& v);
    Vehicle     dequeue();          // removes front vehicle (it passed the signal)
    bool        isEmpty()   const;
    int         size()      const;
    bool        hasEmergency() const;
    int         frontWaitTime(int current_tick) const;  // how long front vehicle waited
    Direction   direction() const { return dir_; }

    // For display / debug
    void        print(int current_tick) const;

private:
    Direction            dir_;
    std::queue<Vehicle>  q_;
};