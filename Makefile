CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LDFLAGS  = -lsfml-graphics -lsfml-window -lsfml-system

SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:src/%.cpp=build/%.o)

jeu: $(OBJ)
	$(CXX) $(OBJ) -o jeu $(LDFLAGS)

build/%.o: src/%.cpp $(wildcard include/*.hpp)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build jeu

.PHONY: clean