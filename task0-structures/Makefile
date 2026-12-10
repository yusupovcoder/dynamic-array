CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TARGET = structures
SOURCES = main.cpp func.cpp figures.cpp

all: $(TARGET)

$(TARGET): $(SOURCES) func.h figures.h structs.h
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all clean

