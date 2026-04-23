#pragma once
#include <vector>
#include <string>
#include <limits>
#include <unordered_map>

// Represents an intersection node
struct Intersection {
    int         id;
    std::string name;
};

// Weighted directed edge (road segment)
struct Road {
    int from;
    int to;
    int base_weight;      // base travel time (seconds)
    int congestion_extra; // added dynamically based on queue sizes
    int weight() const { return base_weight + congestion_extra; }
};

class TrafficGraph {
public:
    TrafficGraph();

    void addIntersection(int id, const std::string& name);
    void addRoad(int from, int to, int base_weight);

    // Update congestion weight on an edge
    void updateCongestion(int from, int to, int extra);

    // Dijkstra: returns shortest travel-time path from src to dst
    std::vector<int> shortestPath(int src, int dst) const;

    // BFS: predict which intersections will be reached within `max_hops`
    std::vector<int> predictIncoming(int src, int max_hops) const;

    void printGraph() const;

    int numNodes() const { return static_cast<int>(intersections_.size()); }

private:
    std::vector<Intersection>        intersections_;
    std::vector<std::vector<Road>>   adj_;  // adjacency list
    std::unordered_map<int,int>      idToIndex_;
};