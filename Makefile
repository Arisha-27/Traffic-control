CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I include
SRC      = src/vehicle.cpp src/lane_queue.cpp src/priority_engine.cpp \
           src/traffic_graph.cpp src/signal_controller.cpp src/main.cpp
TARGET   = traffic_sim

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

run: all
	./$(TARGET)