all: build

build: console/pr01

console/pr01: console/pr01.o console/memory.o console/registers.o console/accumulator_icounter.o console/commands.o console/output.o
  gcc console/pr01.o console/memory.o console/registers.o console/accumulator_icounter.o console/commands.o console/output.o -o console/pr01

console/pr01.o: console/pr01.c
  gcc -c console/pr01.c -o console/pr01.o

console/memory.o: console/memory.c
  gcc -c console/memory.c -o console/memory.o

console/registers.o: console/registers.c
  gcc -c console/registers.c -o console/registers.o

console/accumulator_icounter.o: console/accumulator_icounter.c
  gcc -c console/accumulator_icounter.c -o console/accumulator_icounter.o

console/commands.o: console/commands.c
  gcc -c console/commands.c -o console/commands.o

console/output.o: console/output.c
  gcc -c console/output.c -o console/output.o

run: console/pr01
  ./console/pr01

clean:
  rm -f console/pr01 console/pr01.o console/memory.o console/registers.o console/accumulator_icounter.o console/commands.o console/output.o
