all: build run

build:
	gcc -c console/test.c -o console/test.o
	gcc console/test.o -o console/test	

run:
	./console/test

clean:
	rm -f console/test console/test.o