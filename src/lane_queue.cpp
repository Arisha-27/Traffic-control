#include "lane_queue.h"
#include <iostream>
#include <stdexcept>

LaneQueue::LaneQueue(Direction dir) : dir_(dir) {}

void LaneQueue::enqueue(const Vehicle& v) {
    q_.push(v);
}

Vehicle LaneQueue::dequeue() {
    if (q_.empty()) throw std::runtime_error("Dequeue on empty lane!");
    Vehicle v = q_.front();
    q_.pop();
    return v;
}

bool LaneQueue::isEmpty() const { return q_.empty(); }
int  LaneQueue::size()    const { return static_cast<int>(q_.size()); }

bool LaneQueue::hasEmergency() const {
    // We need to scan; queue doesn't support iteration directly.
    // Use a copy trick — acceptable for small N.
    std::queue<Vehicle> tmp = q_;
    while (!tmp.empty()) {
        if (tmp.front().isEmergency()) return true;
        tmp.pop();
    }
    return false;
}

int LaneQueue::frontWaitTime(int current_tick) const {
    if (q_.empty()) return 0;
    return current_tick - q_.front().arrival_time;
}

void LaneQueue::print(int current_tick) const {
    std::cout << "  [" << directionToString(dir_) << "] "
              << "Vehicles: " << size()
              << "  Front wait: " << frontWaitTime(current_tick) << " ticks";
    if (hasEmergency()) std::cout << "  *** EMERGENCY ***";
    std::cout << "\n";
}