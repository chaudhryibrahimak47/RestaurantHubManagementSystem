# Makefile for RestaurantHub CLI

CXX = g++
CXXFLAGS = -std=c++14 -Wall -I. -IDataStructures -IModels -IManagers -ICLI
TARGET = RestaurantHub
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET) $(TARGET).exe

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run

