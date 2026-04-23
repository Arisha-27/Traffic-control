#include "priority_engine.h"
#include <queue>        // std::priority_queue
#include <iostream>

double PriorityEngine::computeScore(const LaneQueue& lane,
                                     int current_tick,
                                     int ticks_since_green) {
    if (lane.isEmpty()) return 0.0;

    double score = ALPHA * lane.size()
                 + BETA  * lane.frontWaitTime(current_tick)
                 + STARVATION_BONUS * ticks_since_green;

    if (lane.hasEmergency()) score += EMERGENCY_BOOST;

    return score;
}

Direction PriorityEngine::selectGreenLane(const std::vector<LaneQueue>& lanes,
                                           const int current_tick,
                                           const std::vector<int>& ticks_since_green) {
    // Max-heap of (score, direction)
    std::priority_queue<LanePriority> heap;

    std::cout << "\n  [Priority Engine] Scores:\n";
    for (int i = 0; i < static_cast<int>(lanes.size()); ++i) {
        double s = computeScore(lanes[i], current_tick, ticks_since_green[i]);
        bool   em = lanes[i].hasEmergency();
        std::cout << "    " << directionToString(lanes[i].direction())
                  << " => " << s
                  << (em ? " (EMERGENCY BOOST)" : "") << "\n";
        heap.push({lanes[i].direction(), s, em});
    }

    return heap.top().dir;
}

int PriorityEngine::adaptiveGreenDuration(const LaneQueue& lane, int base_duration) {
    // Scale green time with queue size: each 3 extra vehicles = 1 extra tick
    int extra = lane.size() / 3;
    return base_duration + extra;
}