all: build run

build: console/test

console/test: console/test.o
	gcc console/test.o -o console/test

console/test.o: console/test.c
	gcc -c console/test.c -o console/test.o

run: console/test
	./console/test

clean:
	rm -f console/test console/test.o