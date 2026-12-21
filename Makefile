CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

TARGET = email_graphs
SRCS = src/main.cpp src/Graph.cpp

all: $(TARGET)

$(TARGET): $(SRCS) src/Graph.hpp
	mkdir -p results
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)
