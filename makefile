CXX := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -O2
TARGET := scheduler
SRC := main.cpp

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	del /Q $(TARGET).exe 2>nul || rm -f $(TARGET)
