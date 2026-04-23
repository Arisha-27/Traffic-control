#include <iostream>
#include <vector>
#include <iomanip>
#include "signal_controller.h"
#include "traffic_graph.h"

// ── Helpers ──────────────────────────────────────────────────────────────────
static int nextId() {
    static int id = 1;
    return id++;
}

Vehicle makeVehicle(VehicleType type, Direction from, int tick) {
    return {nextId(), type, tick, from};
}

// ── Build city graph ─────────────────────────────────────────────────────────
TrafficGraph buildCityGraph() {
    TrafficGraph g;
    // 5 intersections: 0=Centre, 1=North, 2=South, 3=East, 4=West
    g.addIntersection(0, "Centre");
    g.addIntersection(1, "North Gate");
    g.addIntersection(2, "South Gate");
    g.addIntersection(3, "East Gate");
    g.addIntersection(4, "West Gate");

    g.addRoad(1, 0, 5);   // North → Centre
    g.addRoad(2, 0, 5);   // South → Centre
    g.addRoad(3, 0, 4);   // East  → Centre
    g.addRoad(4, 0, 4);   // West  → Centre
    g.addRoad(0, 1, 5);   // Centre → North
    g.addRoad(0, 2, 5);   // Centre → South
    g.addRoad(0, 3, 4);   // Centre → East
    g.addRoad(0, 4, 4);   // Centre → West
    g.addRoad(1, 3, 8);   // North Gate → East Gate (bypass)
    g.addRoad(2, 4, 8);   // South Gate → West Gate (bypass)
    return g;
}

// ── Print final statistics ────────────────────────────────────────────────────
void printStats(const SignalController& ctrl, int total_ticks) {
    std::cout << "\n╔════════════════════════════════════╗\n";
    std::cout << "║        SIMULATION STATISTICS       ║\n";
    std::cout << "╚════════════════════════════════════╝\n";
    std::cout << "  Total ticks simulated : " << total_ticks << "\n";
    std::cout << "  Total vehicles cleared: " << ctrl.totalVehiclesCleared() << "\n";
    double avg = ctrl.totalVehiclesCleared() > 0
                 ? (double)ctrl.totalWaitTicks() / ctrl.totalVehiclesCleared()
                 : 0.0;
    std::cout << "  Avg wait per vehicle  : " << std::fixed << std::setprecision(2)
              << avg << " ticks\n";
}

// ── Main ─────────────────────────────────────────────────────────────────────
int main() {
    std::cout << "==============================================\n";
    std::cout << "   SMART TRAFFIC SIGNAL OPTIMIZATION SYSTEM  \n";
    std::cout << "==============================================\n";

    // --- Graph ---
    TrafficGraph graph = buildCityGraph();
    graph.printGraph();

    // --- Dijkstra demo ---
    std::cout << "\n[Dijkstra] Shortest path North Gate → East Gate: ";
    auto path = graph.shortestPath(1, 3);
    for (int node : path) std::cout << node << " ";
    std::cout << "\n";

    // --- BFS prediction demo ---
    std::cout << "[BFS] Intersections reachable from North Gate in 2 hops: ";
    auto reachable = graph.predictIncoming(1, 2);
    for (int node : reachable) std::cout << node << " ";
    std::cout << "\n";

    // --- Controller ---
    SignalController ctrl;
    ctrl.attachGraph(&graph);

    // ── Scenario ──────────────────────────────────────────────────────────
    // Tick 0: heavy North traffic
    ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::NORTH, 0));
    ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::NORTH, 0));
    ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::NORTH, 0));
    ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::NORTH, 0));
    ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::NORTH, 0));

    // Tick 0: light East traffic
    ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::EAST, 0));

    // Tick 0: South traffic
    ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::SOUTH, 0));
    ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::SOUTH, 0));

    const int TOTAL_TICKS = 20;

    for (int t = 1; t <= TOTAL_TICKS; ++t) {

        // --- Dynamic arrivals during simulation ---
        if (t == 3) {
            // Ambulance arrives from West — should immediately gain priority
            std::cout << "\n  *** AMBULANCE INCOMING FROM WEST ***\n";
            ctrl.arriveVehicle(makeVehicle(VehicleType::AMBULANCE, Direction::WEST, t));
        }
        if (t == 6) {
            // More North vehicles
            ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::NORTH, t));
            ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::NORTH, t));
        }
        if (t == 10) {
            // Fire truck from South
            std::cout << "\n  *** FIRE TRUCK INCOMING FROM SOUTH ***\n";
            ctrl.arriveVehicle(makeVehicle(VehicleType::FIRE_TRUCK, Direction::SOUTH, t));
            ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL,     Direction::EAST,  t));
            ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL,     Direction::EAST,  t));
            ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL,     Direction::EAST,  t));
        }
        if (t == 15) {
            // Late burst from all directions
            ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::NORTH, t));
            ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::SOUTH, t));
            ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::EAST,  t));
            ctrl.arriveVehicle(makeVehicle(VehicleType::NORMAL, Direction::WEST,  t));
        }

        ctrl.printState();
        ctrl.tick();
    }

    printStats(ctrl, TOTAL_TICKS);
    return 0;
}