CXX = g++
CXXFLAGS = -std=c++17 -Wall
SRC_DIR = src
OBJ_DIR = $(SRC_DIR)
TARGET = main

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(SRCS:.cpp=.o)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	cd src && ..\\$(TARGET).exe

clean:
	del /Q $(SRC_DIR)\*.o 2>nul
	del /Q $(TARGET).exe 2>nul