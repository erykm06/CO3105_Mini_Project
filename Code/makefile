# The following just specifies some variables for "flexibility".

# Specify the C++ compiler
CXX     = g++

# Specify options to pass to the compiler. Here it sets the optimisation
# level, outputs debugging info for gdb, and C++ version to use.
CXXFLAGS = -Wall -O0 -g -std=c++17

All: all
all: main GameTesterMain Game

# The two executables (now three as I add the game for part 2)
main: main.cpp GameEntities.o
	$(CXX) $(CXXFLAGS) main.cpp GameEntities.o -o main

Game: Game.cpp GameEntities.o
	$(CXX) $(CXXFLAGS) Game.cpp GameEntities.o -o Game

GameTesterMain: GameTesterMain.cpp GameEntities.o GameTester.o
	$(CXX) $(CXXFLAGS) GameTesterMain.cpp GameEntities.o GameTester.o -o GameTesterMain

# The -c command produces the object file
GameEntities.o: GameEntities.cpp GameEntities.h
	$(CXX) $(CXXFLAGS) -c GameEntities.cpp -o GameEntities.o

GameTester.o: GameTester.cpp GameTester.h GameEntities.h
	$(CXX) $(CXXFLAGS) -c GameTester.cpp -o GameTester.o

# Some cleanup functions, invoked by typing "make clean" or "make deepclean"
deepclean:
	rm -f *~ *.o GameTesterMain main Game *.stackdump

clean:
	rm -f *.o GameTesterMain main Game

