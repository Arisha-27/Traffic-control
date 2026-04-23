#pragma once
#include "lane_queue.h"
#include "priority_engine.h"
#include "traffic_graph.h"
#include <array>
#include <vector>

class SignalController {
public:
    SignalController();

    // Add a vehicle to the correct lane queue
    void arriveVehicle(const Vehicle& v);

    // Run one simulation tick:
    //   - updates green timer
    //   - if timer expired → recompute priority → switch green lane
    //   - during green: dequeue vehicles that pass (VEHICLES_PER_GREEN_TICK per tick)
    void tick();

    // Attach external road graph (optional, used for advanced features)
    void attachGraph(TrafficGraph* g) { graph_ = g; }

    void printState() const;
    int  currentTick() const { return tick_; }

    // Statistics
    int  totalVehiclesCleared() const { return total_cleared_; }
    int  totalWaitTicks()       const { return total_wait_ticks_; }

private:
    static constexpr int VEHICLES_PER_GREEN_TICK = 2;  // throughput per tick
    static constexpr int BASE_GREEN_DURATION     = 3;  // ticks

    std::vector<LaneQueue> lanes_;          // index == Direction enum value
    std::vector<int>       ticks_since_green_; // starvation counter per lane

    Direction current_green_;
    int       green_ticks_remaining_;
    int       tick_;

    int       total_cleared_;
    int       total_wait_ticks_;

    TrafficGraph* graph_ = nullptr;

    void switchSignal();
    void processGreenLane();
};