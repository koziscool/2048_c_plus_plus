CXX = g++
CXXFLAGS = $(shell wx-config --cxxflags) -std=c++17
LDFLAGS = $(shell wx-config --libs)

TARGET = grid2048
SRC = main.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: clean
