#include "signal_controller.h"
#include <iostream>
#include <iomanip>

SignalController::SignalController()
    : current_green_(Direction::NORTH),
      green_ticks_remaining_(BASE_GREEN_DURATION),
      tick_(0),
      total_cleared_(0),
      total_wait_ticks_(0)
{
    // Build one lane queue per direction (order matches Direction enum)
    lanes_.emplace_back(Direction::NORTH);
    lanes_.emplace_back(Direction::SOUTH);
    lanes_.emplace_back(Direction::EAST);
    lanes_.emplace_back(Direction::WEST);
    ticks_since_green_.assign(4, 0);
}

void SignalController::arriveVehicle(const Vehicle& v) {
    int idx = static_cast<int>(v.from);
    lanes_[idx].enqueue(v);
}

// ── tick ────────────────────────────────────────────────────────────────────
void SignalController::tick() {
    ++tick_;

    // Update starvation counters
    for (int i = 0; i < 4; ++i) {
        if (static_cast<Direction>(i) != current_green_)
            ++ticks_since_green_[i];
    }

    // If green timer expired → recompute
    if (green_ticks_remaining_ <= 0) {
        switchSignal();
    }

    processGreenLane();
    --green_ticks_remaining_;
}

void SignalController::switchSignal() {
    // Check for any-lane emergency first (hard override)
    bool emergencyOverride = false;
    for (auto& lane : lanes_) {
        if (lane.hasEmergency()) { emergencyOverride = true; break; }
    }

    Direction chosen;
    if (emergencyOverride) {
        // Still use PriorityEngine — emergency boost will win naturally
        chosen = PriorityEngine::selectGreenLane(lanes_, tick_, ticks_since_green_);
        std::cout << "  !! EMERGENCY OVERRIDE ACTIVE !!\n";
    } else {
        chosen = PriorityEngine::selectGreenLane(lanes_, tick_, ticks_since_green_);
    }

    // If all lanes empty, stay on current
    bool anyVehicle = false;
    for (auto& l : lanes_) if (!l.isEmpty()) { anyVehicle = true; break; }
    if (!anyVehicle) {
        std::cout << "  [Signal] All lanes empty. Holding.\n";
        green_ticks_remaining_ = BASE_GREEN_DURATION;
        return;
    }

    current_green_ = chosen;
    int idx = static_cast<int>(chosen);
    ticks_since_green_[idx] = 0;  // reset starvation counter

    // Adaptive green duration
    green_ticks_remaining_ = PriorityEngine::adaptiveGreenDuration(lanes_[idx], BASE_GREEN_DURATION);

    std::cout << "  [Signal] GREEN --> " << directionToString(current_green_)
              << "  (for " << green_ticks_remaining_ << " ticks)\n";
}

void SignalController::processGreenLane() {
    int idx = static_cast<int>(current_green_);
    LaneQueue& lane = lanes_[idx];

    int cleared = 0;
    while (cleared < VEHICLES_PER_GREEN_TICK && !lane.isEmpty()) {
        Vehicle v = lane.dequeue();
        int wait = tick_ - v.arrival_time;
        total_wait_ticks_ += wait;
        ++total_cleared_;
        ++cleared;
        std::cout << "    >> Cleared: " << vehicleTypeToString(v.type)
                  << " #" << v.id
                  << " from " << directionToString(v.from)
                  << "  (waited " << wait << " ticks)\n";
    }
}

// ── display ─────────────────────────────────────────────────────────────────
void SignalController::printState() const {
    std::cout << "\n╔══════════════════════════════════════════╗\n";
    std::cout << "║  TICK " << std::setw(3) << tick_
              << "   GREEN: " << std::setw(6) << directionToString(current_green_)
              << "  (rem: " << green_ticks_remaining_ << ")  ║\n";
    std::cout << "╚══════════════════════════════════════════╝\n";
    for (const auto& lane : lanes_) lane.print(tick_);
    std::cout << "  Cleared so far: " << total_cleared_ << "\n";
}