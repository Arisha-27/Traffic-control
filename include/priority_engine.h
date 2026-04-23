#pragma once
#include "lane_queue.h"
#include <vector>

// Weights for priority formula:
//   priority = ALPHA * queue_size + BETA * waiting_time + STARVATION_BONUS * ticks_since_green
// Emergency vehicles add EMERGENCY_BOOST on top.
constexpr double ALPHA            = 1.0;
constexpr double BETA             = 2.0;
constexpr double STARVATION_BONUS = 0.5;   // fairness: avoids starvation
constexpr double EMERGENCY_BOOST  = 1000.0;

struct LanePriority {
    Direction dir;
    double    score;
    bool      emergency;

    // Max-heap: higher score = higher priority
    bool operator<(const LanePriority& o) const { return score < o.score; }
};

class PriorityEngine {
public:
    // Compute score for a single lane
    static double computeScore(const LaneQueue& lane,
                               int current_tick,
                               int ticks_since_green);

    // Return direction with highest priority; fills heap for inspection
    static Direction selectGreenLane(const std::vector<LaneQueue>& lanes,
                                     const int current_tick,
                                     const std::vector<int>& ticks_since_green);

    // How many ticks of green to give proportional to queue size
    static int adaptiveGreenDuration(const LaneQueue& lane, int base_duration = 3);
};