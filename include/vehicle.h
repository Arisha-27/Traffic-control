#pragma once
#include <string>

enum class VehicleType {
    NORMAL,
    AMBULANCE,
    FIRE_TRUCK,
    POLICE
};

enum class Direction {
    NORTH = 0,
    SOUTH = 1,
    EAST  = 2,
    WEST  = 3
};

std::string directionToString(Direction d);
std::string vehicleTypeToString(VehicleType t);

struct Vehicle {
    int         id;
    VehicleType type;
    int         arrival_time;   // simulation tick
    Direction   from;

    bool isEmergency() const {
        return type == VehicleType::AMBULANCE  ||
               type == VehicleType::FIRE_TRUCK ||
               type == VehicleType::POLICE;
    }
};