#include "traffic_graph.h"
#include <iostream>
#include <queue>
#include <algorithm>

TrafficGraph::TrafficGraph() {}

void TrafficGraph::addIntersection(int id, const std::string& name) {
    int idx = static_cast<int>(intersections_.size());
    idToIndex_[id] = idx;
    intersections_.push_back({id, name});
    adj_.push_back({});
}

void TrafficGraph::addRoad(int from, int to, int base_weight) {
    int fi = idToIndex_.at(from);
    adj_[fi].push_back({from, to, base_weight, 0});
}

void TrafficGraph::updateCongestion(int from, int to, int extra) {
    int fi = idToIndex_.at(from);
    for (auto& road : adj_[fi]) {
        if (road.to == to) {
            road.congestion_extra = extra;
            return;
        }
    }
}

// ── Dijkstra ────────────────────────────────────────────────────────────────
std::vector<int> TrafficGraph::shortestPath(int src, int dst) const {
    int n = numNodes();
    const int INF = std::numeric_limits<int>::max();

    std::vector<int> dist(n, INF);
    std::vector<int> prev(n, -1);

    // min-heap: (cost, node_index)
    using P = std::pair<int,int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

    int si = idToIndex_.at(src);
    dist[si] = 0;
    pq.push({0, si});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;

        for (const auto& road : adj_[u]) {
            int vi = idToIndex_.at(road.to);
            int nd = dist[u] + road.weight();
            if (nd < dist[vi]) {
                dist[vi] = nd;
                prev[vi] = u;
                pq.push({nd, vi});
            }
        }
    }

    // Reconstruct path (node indices → ids)
    std::vector<int> path;
    int cur = idToIndex_.at(dst);
    if (dist[cur] == INF) return {};   // no path

    while (cur != -1) {
        path.push_back(intersections_[cur].id);
        cur = prev[cur];
    }
    std::reverse(path.begin(), path.end());
    return path;
}

// ── BFS: incoming traffic prediction ────────────────────────────────────────
std::vector<int> TrafficGraph::predictIncoming(int src, int max_hops) const {
    int si = idToIndex_.at(src);
    std::vector<bool> visited(numNodes(), false);
    std::vector<int>  result;

    std::queue<std::pair<int,int>> bfsQ;  // (node_idx, hops)
    bfsQ.push({si, 0});
    visited[si] = true;

    while (!bfsQ.empty()) {
        auto [u, hops] = bfsQ.front(); bfsQ.pop();
        if (hops > 0) result.push_back(intersections_[u].id);
        if (hops == max_hops) continue;

        for (const auto& road : adj_[u]) {
            int vi = idToIndex_.at(road.to);
            if (!visited[vi]) {
                visited[vi] = true;
                bfsQ.push({vi, hops + 1});
            }
        }
    }
    return result;
}

void TrafficGraph::printGraph() const {
    std::cout << "\n=== Road Network Graph ===\n";
    for (int i = 0; i < numNodes(); ++i) {
        std::cout << "  [" << intersections_[i].name << "]\n";
        for (const auto& r : adj_[i]) {
            int ti = idToIndex_.at(r.to);
            std::cout << "    --> " << intersections_[ti].name
                      << "  (travel time: " << r.weight() << "s)\n";
        }
    }
}