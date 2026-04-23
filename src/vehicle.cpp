#include "vehicle.h"

std::string directionToString(Direction d)
{
  switch (d)
  {
  case Direction::NORTH:
    return "NORTH";
  case Direction::SOUTH:
    return "SOUTH";
  case Direction::EAST:
    return "EAST";
  case Direction::WEST:
    return "WEST";
  }
  return "UNKNOWN";
}

std::string vehicleTypeToString(VehicleType t)
{
  switch (t)
  {
  case VehicleType::NORMAL:
    return "Car";
  case VehicleType::AMBULANCE:
    return "Ambulance";
  case VehicleType::FIRE_TRUCK:
    return "Fire Truck";
  case VehicleType::POLICE:
    return "Police";
  }
  return "Unknown";
}