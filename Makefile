
# Variables
COMPILER = g++
LIBS = -lm -lGL -lGLU -lglut
OPTIONS = -Wall
PROGRAM = cg03

all: $(PROGRAM)

run: $(PROGRAM)
	./$(PROGRAM)

$(PROGRAM): main.cpp cube.hpp entity.hpp object.hpp vec3.hpp
	$(COMPILER) $(OPTIONS) main.cpp -o $(PROGRAM) $(LIBS)

clean:
	rm -f ./cg03