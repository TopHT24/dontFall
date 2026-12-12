

CXX := g++
CXXFLAGS := -g -std=c++17 -Wall -Wextra -Iinclude

SRC := $(wildcard src/*.cpp)
OBJ := $(SRC:src/%.cpp=build/%.o)

# Raylib and the system libraries it needs on each platform
ifeq ($(OS),Windows_NT)
    TARGET := game.exe
    LIBS := -lraylib -lwinmm -lgdi32
else ifeq ($(shell uname -s),Darwin)
    TARGET := game
    BREW := $(shell brew --prefix)
    CXXFLAGS += -I$(BREW)/include
    LIBS := -L$(BREW)/lib -lraylib
else
    TARGET := game
    LIBS := -lraylib -lm -lpthread -ldl
endif

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

# Compile each .cpp into a .o
build/%.o: src/%.cpp $(wildcard include/*.h)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build $(TARGET)



.PHONY: all clean
