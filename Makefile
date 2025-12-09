# Compiler settings
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -g
LDFLAGS  := -lsfml-graphics -lsfml-window -lsfml-system

# Project files
# Finds all .cpp files inside the src folder automatically
SRC      := $(wildcard src/*.cpp)
OBJ      := $(SRC:.cpp=.o)
TARGET   := gameoflife

# Default rule (runs when you type 'make')
all: $(TARGET)

# Link step: Connects object files to create the executable
$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

# Compile step: Turns .cpp files into .o files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Cleanup: Deletes the build files (type 'make clean')
clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean