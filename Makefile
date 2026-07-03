CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic

SRC = main.cpp input.cpp renderer.cpp
OBJ = $(SRC:.cpp=.o)

brickbreaker: $(OBJ)
	$(CXX) $(OBJ) -o brickbreaker

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o brickbreaker
